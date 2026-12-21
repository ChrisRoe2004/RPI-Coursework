-module(main).

% main functions
-export([start_dir_service/2, get/1, create/1, deactivate/1, quit/0, dir_start/4, file_serv_start/1, file_dis_start/1]).

% starts a directory service and file servers N and parameter R
start_dir_service(N, R) when is_integer(N), N > 0, is_integer(R), R > 0 ->
	ok = filelib:ensure_dir(input_path("placeholder")),
	ok = filelib:ensure_dir(down_path("placeholder")),
	register(base_proc, self()),
	% Register the directory before starting any file servers.
	Pid = spawn(fun() ->
		receive start -> dir_start(N, R, 0, []) end
	end),
	register(dir, Pid),
	Pid ! start,
	receive
		all_folders_made ->
			file_folders_made
	end,
	unregister(base_proc);
start_dir_service(_, _) ->
	{error, invalid_parameters}.


dir_start(N, R, Files_made, FS_list) ->
	Dis = util:isDistributed(),
	if
		Files_made == N ->
			base_proc ! all_folders_made,
			dir_interface(N, R, FS_list);
		true ->
			ok = filelib:ensure_dir(filename:join(f_dir_name(Files_made), "placeholder")),
			if
				Dis == false ->
					register(f_name(Files_made), spawn(main, file_serv_start, [Files_made])),
					if
						Files_made == N - 1 ->
							f_name(Files_made) ! {n_serv, 0};
						true ->
							f_name(Files_made) ! {n_serv, Files_made + 1}
					end;
				true ->
					spawn(node_name(Files_made), main, file_dis_start, [Files_made]),
					receive
						ready ->
							node_ready
					end,
					if
						Files_made == N - 1 ->
							{f_name(Files_made), node_name(Files_made)} ! {n_serv, 0};
						true ->
							{f_name(Files_made), node_name(Files_made)} ! {n_serv, Files_made + 1}
					end
			end,
			L1 = lists:append(FS_list, [Files_made]),
			dir_start(N, R, Files_made + 1, L1)
	end.

dir_interface(N, R, FS_list) ->
	Dis = util:isDistributed(),
	receive
		{create, F_name} ->
			Spot = util:hashFileName(F_name, N),
			case file:read_file(input_path(F_name)) of
				{ok, Content} ->
					if
						Dis == false ->
							f_name(Spot) ! {create, {R, {F_name, Content}}};
						true ->
							{f_name(Spot), node_name(Spot)} ! {create, {R, {F_name, Content}}}
					end;
				{error, Reason} ->
					io:format("Cannot create ~s: ~p~n", [F_name, Reason])
			end,
			dir_interface(N, R, FS_list);

		{get, {Cli, F_name}} ->
			Spot = util:hashFileName(F_name, N),
			if
				Dis == false ->
					f_name(Spot) ! {get, {R, {Cli, F_name}}};
				true ->
					{f_name(Spot), node_name(Spot)} ! {get, {R, {Cli, F_name}}}
			end,
			dir_interface(N, R, FS_list);

		{inact, F_ID} ->
			if
				Dis == false ->
					F_ID ! inact;
				true ->
					{F_ID, node_from_id(F_ID)} ! inact
			end,
			dir_interface(N, R, FS_list);

		quit ->
			if
				N > 0 ->
					if
						Dis == false ->
							f_name(0) ! {quit, N};
						true ->
							{f_name(0), node_name(0)} ! {quit, N}
					end;
				true ->
					no_servers_to_close
			end,
			unregister(dir)
	end.

file_dis_start(FS_num) ->
	register(f_name(FS_num), spawn(main, file_serv_start, [FS_num])),
	{dir, ds@localhost} ! ready.

file_serv_start(FS_num) ->
	receive
		{n_serv, Next_serv} ->
			file_serv(1, FS_num, Next_serv)
	end.

file_serv(Active, FS_num, Next_serv) ->
	Dis = util:isDistributed(),
	if
		Dis == false ->
			Next_Dest = f_name(Next_serv);
		true ->
			Next_Dest = {f_name(Next_serv), node_name(Next_serv)}
	end,
	receive
		{create, {Rr, {F_name, F_content}}} ->
			if
				Active == 1 ->
					util:saveFile(file_path(FS_num, F_name), F_content);
				true ->
					done
			end,
			if
				Rr > 1, Next_serv /= -1 ->
					Next_Dest ! {create, {Rr - 1, {F_name, F_content}}};
				true ->
					done
			end,
			file_serv(Active, FS_num, Next_serv);

		{get, {Rr, {Cli, F_name}}} ->
			if
				Rr =< 0 ->
					Cli ! {gotten, {F_name ++ ".err", []}};
				true ->

					case {Active, file:read_file(file_path(FS_num, F_name))} of
						{1, {ok, Content}} ->
							Cli ! {gotten, {F_name, Content}};
						_ when FS_num == Next_serv; Rr == 1 ->
							Cli ! {gotten, {F_name ++ ".err", []}};
						_ ->
							Next_Dest ! {get, {Rr - 1, {Cli, F_name}}}
					end
			end,
			file_serv(Active, FS_num, Next_serv);

		inact ->
			file_serv(0, FS_num, Next_serv);

		{quit, Rr} ->
			if
				Rr > 1, Next_serv /= -1 ->
					Next_Dest ! {quit, Rr - 1};
				true ->
					done
			end,
			unregister(f_name(FS_num))
	end.

% requests file information from the Directory Service on File
% then requests the file from the location retrieved from Directory Service
get(File) ->
	Dis = util:isDistributed(),
	if
		Dis == false ->
			Dest = dir;
		true ->
			Dest = {dir, ds@localhost}
	end,
	if
		is_atom(File) == true ->
			Dest ! {get, {self(), atom_to_list(File)}};
		true ->
			Dest ! {get, {self(), File}}
	end,
	receive
		{gotten, {F_name, F_content}} ->
			util:saveFile(down_path(F_name), [F_content])
	end.

% gives Directory Service the name of File to create
create(File) ->
	Dis = util:isDistributed(),
	if
		Dis == false ->
			Dest = dir;
		true ->
			Dest = {dir, ds@localhost}
	end,
	if
		is_atom(File) == true ->
			Dest ! {create, atom_to_list(File)};
		true ->
			Dest ! {create, File}
	end.

% deactivates a server, argument is a non qualified node id
deactivate(FsID) ->
	Dis = util:isDistributed(),
	if
		Dis == false ->
			dir ! {inact, FsID};
		true ->
			{dir, ds@localhost} ! {inact, FsID}
	end.

% sends shutdown message to ds@localhost
quit() ->
	Dis = util:isDistributed(),
	if
		Dis == false ->
			dir ! quit;
		true ->
			{dir, ds@localhost} ! quit
	end.

%returns an atom that is 'fs' + N
f_name(N) ->
	list_to_atom(lists:flatten(io_lib:format("fs~w", [N]))).

f_dir_name(N) ->
	filename:absname(lists:flatten(io_lib:format("servers/fs~w", [N]))).

down_path(S) ->
	filename:absname(lists:flatten(io_lib:format("downloads/~s", [S]))).

input_path(S) ->
	filename:absname(lists:flatten(io_lib:format("input/~s", [S]))).

file_path(N, S) ->
	filename:absname(lists:flatten(io_lib:format("servers/fs~w/~s", [N, S]))).

node_name(N) ->
	list_to_atom(lists:flatten(io_lib:format("fs~w@localhost", [N]))).

node_from_id(N) ->
	list_to_atom(lists:flatten(io_lib:format("~w@localhost", [N]))).
