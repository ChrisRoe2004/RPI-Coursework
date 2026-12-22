-module(smoke_test).
-export([run/0, run_distributed/0]).

-define(N, 4).
-define(R, 2).

run() ->
    {module, main} = code:ensure_loaded(main),
    {module, util} = code:ensure_loaded(util),
    {ok, Root} = file:get_cwd(),
    Input = filename:join(Root, "input"),
    Temp = filename:join(Root, ".smoke-" ++ integer_to_list(erlang:system_time(nanosecond))),
    ok = file:make_dir(Temp),
    try
        ok = file:set_cwd(Temp),
        ok = file:make_dir("input"),
        Names = ["a.txt", "b.txt", "e.txt", "g.txt", "foo.txt", "bar.txt"],
        lists:foreach(fun(Name) ->
            {ok, _} = file:copy(filename:join(Input, Name), filename:join("input", Name))
        end, Names),
        true = main:start_dir_service(?N, ?R),
        exercise(Names),
        wait_for(fun() -> whereis(dir) =:= undefined andalso
            lists:all(fun(I) -> whereis(server(I)) =:= undefined end, lists:seq(0, ?N-1)) end),
        true = main:start_dir_service(1, 1),
        main:create("a.txt"),
        wait_for(fun() -> filelib:is_regular("servers/fs0/a.txt") end),
        ok = main:get("a.txt"),
        {ok, Data} = file:read_file("input/a.txt"),
        {ok, Data} = file:read_file("downloads/a.txt"),
        ok = main:get("not-present.txt"),
        {ok, <<>>} = file:read_file("downloads/not-present.txt.err"),
        main:quit(),
        wait_for(fun() -> whereis(dir) =:= undefined andalso whereis(fs0) =:= undefined end),
        io:format("Single-server test passed.~n")
    after
        ok = file:set_cwd(Root),
        ok = file:del_dir_r(Temp)
    end.

% Start fs0 through fs3 and ds in separate Erlang VMs before calling this.
% Use a fresh copy of the project for this test.
run_distributed() ->
    exercise(["a.txt", "b.txt", "e.txt", "g.txt", "foo.txt", "bar.txt"]),
    wait_for(fun() ->
        rpc:call(ds@localhost, erlang, whereis, [dir]) =:= undefined andalso
        lists:all(fun(I) ->
            rpc:call(server_node(I), erlang, whereis, [server(I)]) =:= undefined
        end, lists:seq(0, ?N-1))
    end),
    io:format("Distributed shutdown passed.~n").

exercise(Names) ->
    lists:foreach(fun(Name) ->
        {ok, Expected} = file:read_file(filename:join("input", Name)),
        Primary = util:hashFileName(Name, ?N),
        Secondary = (Primary + 1) rem ?N,
        main:create(Name),
        wait_for(fun() ->
            file:read_file(path(Primary, Name)) =:= {ok, Expected} andalso
            file:read_file(path(Secondary, Name)) =:= {ok, Expected}
        end),
        2 = length(filelib:wildcard(filename:join(["servers", "*", Name]))),
        ok = main:get(Name),
        {ok, Expected} = file:read_file(filename:join("downloads", Name))
    end, Names),
    io:format("Replication and retrieval passed for ~B files.~n", [length(Names)]),

    main:create("not-present.txt"),
    ok = main:get("not-present.txt"),
    {ok, <<>>} = file:read_file("downloads/not-present.txt.err"),
    io:format("Missing-file handling passed.~n"),

    Name = hd(Names),
    {ok, Expected} = file:read_file(filename:join("input", Name)),
    Primary = util:hashFileName(Name, ?N),
    Secondary = (Primary + 1) rem ?N,
    ok = file:write_file(path(Primary, Name), <<"stale primary">>),
    main:deactivate(server(Primary)),
    ok = main:get(Name),
    {ok, Expected} = file:read_file(filename:join("downloads", Name)),
    io:format("Replica fallback passed.~n"),

    main:deactivate(server(Secondary)),
    % A synchronous check directed at the second server ensures its deactivation
    % has arrived before the lookup is forwarded from the first server.
    wait_for_deactivation(Secondary),
    ok = main:get(Name),
    {ok, <<>>} = file:read_file(filename:join("downloads", Name ++ ".err")),
    io:format("Unavailable-replica handling passed.~n"),
    main:quit().

% Find a stored file whose primary is the server being deactivated. A read
% of that file traverses the same directory-to-server message ordering.
wait_for_deactivation(I) ->
    File = "probe-" ++ integer_to_list(I) ++ ".txt",
    Candidate = find_primary(File, I),
    ok = main:get(Candidate).

find_primary(Name, I) ->
    case util:hashFileName(Name, ?N) of
        I -> Name;
        _ -> find_primary("a" ++ Name, I)
    end.

server(I) -> list_to_atom("fs" ++ integer_to_list(I)).
server_node(I) -> list_to_atom(atom_to_list(server(I)) ++ "@localhost").
path(I, Name) -> filename:join(["servers", atom_to_list(server(I)), Name]).

wait_for(Fun) -> wait_for(Fun, 300).
wait_for(_, 0) -> error(timeout);
wait_for(Fun, N) ->
    case Fun() of
        true -> ok;
        false -> timer:sleep(20), wait_for(Fun, N - 1)
    end.
