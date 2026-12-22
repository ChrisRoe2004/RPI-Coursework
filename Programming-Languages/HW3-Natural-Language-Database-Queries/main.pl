:- [facts].
:- [helper].

dcg(["command", X, Y]) -->
        ['Get'],
        table_column_info(X),
        command_operation(Y).

table_column_info(X) -->
        table_column_detail(A),
        ['and'],
        table_column_info(Y),
        { append([A],Y,X) }.
table_column_info([X]) -->
        table_column_detail(X).

table_column_detail(["all",Y]) -->
        ['all'],['from'],
        [Y].
table_column_detail([X,Y]) -->
        columns(X),
        ['from'],
        [Y].

command_operation(X) -->
        join_operation(X).
command_operation(X) -->
        match_operation(X).
command_operation(X) -->
        where_operation(X).
command_operation([]) --> [].

join_operation(["join",X,Y]) -->
        ['linking'],
        [X],
        ['by'],
        ['their'],
        [Y].
join_operation(["join",X,Y]) -->
        ['connecting'],
        [X],
        ['by'],
        ['their'],
        [Y].

match_operation(X) -->
        ['such'],['that'],
        match_condition(X).

match_condition(["matches",X]) -->
        ['its'],['values'],['are'],['either'],
        valuesS(X).
match_condition(["matches",X,["command",[[Y,Z]],A]]) -->
        [X],
        ['matches'],['values'],['within'],['the'],
        [Y],
        ['in'],
        [Z],
        where_operation(A).

where_operation(["where",X]) -->
        ['where'],
        and_check(X).
where_operation(["where",X]) -->
        ['where'],
        or_condition(X).

and_check(["and",X,Y]) -->
        or_condition(X),
        ['and'],
        and_check(Y).
and_check(["and",X,Y]) -->
        or_condition(X),
        ['and'],
        or_condition(Y).

or_condition(["or",X,Y]) --> ['either'],condition(X),['or'],condition(Y).
or_condition(X) --> condition(X).

condition(["condition",X,Y,Z]) -->
        [X],
        equality(Y),
        [Z].

equality("<") --> ['is'],['less'],['than'].
equality(">") --> ['is'],['greater'],['than'].
equality("=") --> ['equals'].

columns(X) --> [A],[','],columns(B), { append([A],B,X) }.
columns(X) --> [A],['and'],columns(B), { append([A],B,X) }.
columns([X]) --> [X].

valuesS(X) --> [A],[','],valuesS(B), { append([A],B,X) }.
valuesS(X) --> [A],['or'],valuesS(B), { append([A],B,X) }.
valuesS([X]) --> [X].

% Parse a complete command, allowing a final period.
nlp_parse(LineSplit, Query) :-
    phrase(dcg(Query), LineSplit, Rest),
    memberchk(Rest, [[], ['.']]), !.

evaluate_logical([_, T, F],FilteredTable):-
    table_loop(T, F, FilteredTable).

get_jobs([J | Js], Cs, JL, FiltJobs) :-
    fill_jobs(Cs, JL, J, FoundJobs),
    length(Js, Len),
    (Len > 0 ->
        get_jobs(Js, Cs, JL, NextJobs),
        append([FoundJobs], NextJobs, FiltJobs)
    ;
        FiltJobs = [FoundJobs]
    ).

fill_jobs([C | Cs], Js, As, FoundJobs):-
    length(Cs, Len),
    (Len > 0 ->
        fill_jobs(Cs, Js, As, NextFound),
        check_mem(Js,C,As,NextFound,FoundJobs)
    ;
        check_mem(Js,C,As,[],FoundJobs)
    ).

check_mem([C | Cs],J,[A|As],NextFound,FoundJobs):-
    length(Cs, Len),
    (Len > 0 ->
        (C == J ->
            append([A], NextFound, FoundJobs)
        ;
            check_mem(Cs,J,As,NextFound,FoundJobs)
        )
    ;
        (C == J ->
            append([A], NextFound, FoundJobs)
        ;
            FoundJobs = NextFound
        )
    ).

table_loop([["all", TN] | Rest], Filts, FilteredTable) :-
    table(TN, Cs),
    TName = TN,
    Cols = Cs,
    findall(A, row(TN, A), AllJobs), %Filter this before sending to get_jobs
    length(Filts, FilLen),
    (FilLen > 0 ->
        filter_jobs(Filts, Cs, AllJobs, FilteredJobs)
    ;
        FilteredJobs = AllJobs
    ),
    length(FilteredJobs, FJLen),
    (FJLen > 0 ->
        order_sort(AllJobs, FilteredJobs, SortedFilt),
        Rows = SortedFilt
    ;
        Rows = []
    ),
    length(Rest, Len),
    (Len > 0 ->
        table_loop(Rest, Filts, NextTable),
        append([[TName,Cols,Rows]], NextTable, FilteredTable)
    ;
        FilteredTable = [[TName,Cols,Rows]]
    ).
table_loop([[Cs, TN] | Rest], Filts, FilteredTable) :-
    TName = TN,
    Cols = Cs,
    table(TN, Jobs),
    findall(A, row(TN, A), AllJobs), %Filter this before sending to get_jobs
    length(Filts, FilLen),
    (FilLen > 0 ->
        filter_jobs(Filts, Jobs, AllJobs, FilteredJobs)
    ;
        FilteredJobs = AllJobs
    ),
    length(FilteredJobs, FJLen),
    (FJLen > 0 ->
        order_sort(AllJobs, FilteredJobs, SortedFilt),
        get_jobs(SortedFilt, Cs, Jobs, FiltJobs)
    ;
        FiltJobs = []
    ),

    Rows = FiltJobs,
    length(Rest, Len),

    (Len > 0 ->
        table_loop(Rest, Filts, NextTable),
        append([[TName,Cols,Rows]], NextTable, FilteredTable)
    ;
        FilteredTable = [[TName,Cols,Rows]]
    ).

indexOf([Element|_], Element, 0):- !.
indexOf([_|Tail], Element, Index):-
  indexOf(Tail, Element, Index1),
  !,
  Index is Index1+1.




/*
[]
[]
[join,customer,CustomerID]
[matches,[MariaAnders,Fuller,Suyama]]
[matches,CustomerID,[command,[[CustomerID,customer]],[where,[condition,Country,=,UK]]]]
[where,[condition,BirthDate,<,12-16-1965]]
[where,[and,[condition,Price,>,25],[condition,CategoryID,>,4]]]
[where,[and,[condition,Price,>,25],[or,[condition,CategoryID,>,4],[condition,SupplierID,<,3]]]]
[where,[or,[condition,OrderDate,>,11-22-1996],[condition,ShipperID,=,2]]]
[where,[and,[or,[condition,CategoryID,>,4],[condition,SupplierID,<,3]],[and,[or,[condition,CategoryID,>,4],[condition,SupplierID,<,3]],[condition,Price,>,10]]]]
*/


filter_jobs([Type | Parts], JobTypes, AllJobs, FJobs):-
    (Type == "join" ->
        FJobs = []
    ;(Type == "matches" ->
        FJobs = []
    ;(Type == "where" ->
        where_jobs(Parts, JobTypes, AllJobs, FJobs)
    ))).

where_jobs([[Type | R]], Jobs, AllJobs, FJobs):-
    (Type == "condition" ->
        check_con(R, Jobs, AllJobs, FJobs)
    ;(Type == "and" ->
        and_jobs(R, Jobs, AllJobs, FJobs)
    ;(Type == "or" ->
        or_jobs(R, Jobs, AllJobs, FJobs)
    ))).

and_jobs([[Type1 | R1], [Type2 | R2]], Jobs, AllJobs, RetJobs):-
    (Type1 == "condition" ->
        check_con(R1, Jobs, AllJobs, Ret1)
    ;(Type1 == "and" ->
        and_jobs(R1, Jobs, AllJobs, Ret1)
    ;(Type1 == "or" ->
        or_jobs(R1, Jobs, AllJobs, Ret1)
    ))),
    (Type2 == "condition" ->
        check_con(R2, Jobs, AllJobs, Ret2)
    ;(Type2 == "and" ->
        and_jobs(R2, Jobs, AllJobs, Ret2)
    ;(Type2 == "or" ->
        or_jobs(R2, Jobs, AllJobs, Ret2)
    ))),
    and_loop_start(Ret1, Ret2, RetJobs).

and_loop_start([], _, []).
and_loop_start([J1 | RJ], J2, RetList):-
    length(RJ, RLen),
    (RLen > 0 ->
        and_loop_start(RJ, J2, NextRet),
        and_loop_con(J1, J2, Retted),
        append(Retted, NextRet, RetList)
    ;
        and_loop_con(J1, J2, Retted),
        RetList = Retted
    ).

and_loop_con(_, [], []).
and_loop_con(J1, [J2 | RJ], RetList):-
    length(RJ, RLen),
    (RLen > 0 ->
        (J1 == J2 ->
            RetList = [J1]
        ;
            and_loop_con(J1, RJ, RetList)
        )
    ;
        (J1 == J2 ->
            RetList = [J1]
        ;
            RetList = []
        )
    ).

or_jobs([[Type1 | R1], [Type2 | R2]], Jobs, AllJobs, RetJobs):-

    (Type1 == "condition" ->
        check_con(R1, Jobs, AllJobs, Ret1)
    ;(Type1 == "and" ->
        and_jobs(R1, Jobs, AllJobs, Ret1)
    ;(Type1 == "or" ->
        or_jobs(R1, Jobs, AllJobs, Ret1)
    ))),
    (Type2 == "condition" ->
        check_con(R2, Jobs, AllJobs, Ret2)
    ;(Type2 == "and" ->
        and_jobs(R2, Jobs, AllJobs, Ret2)
    ;(Type2 == "or" ->
        or_jobs(R2, Jobs, AllJobs, Ret2)
    ))),
    or_loop_start(Ret1, Ret2, Added),
    append(Ret1, Added, RetJobs).

or_loop_start(_, [], []).
or_loop_start(J1, [J2 | RJ], RetList):-
    length(RJ, RLen),
    (RLen > 0 ->
        or_loop_start(J1, RJ, NextRet),
        or_loop_con(J1, J2, Retted),
        append(Retted, NextRet, RetList)
    ;
        or_loop_con(J1, J2, Retted),
        RetList = Retted
    ).

or_loop_con([], J2, [J2]).
or_loop_con([J1 | RJ], J2, RetList):-
    length(RJ, RLen),
    (RLen > 0 ->
        (J1 == J2 ->
            RetList = []
        ;
            or_loop_con(RJ, J2, RetList)
        )
    ;
        (J1 == J2 ->
            RetList = []
        ;
            RetList = [J2]
        )
    ).

check_con([JType, Sign, Val], Jobs, AllJobs, RetJobs) :-
    ( indexOf(Jobs, JType, Ind) ->
        con_loop(AllJobs, Ind, Sign, Val, RetJobs)
    ; RetJobs = []
    ).

con_loop([], _, _, _, []).
con_loop([J | RJ], Ind, Sign, Value, RetList) :-
    nth0(Ind, J, Checked),
    con_loop(RJ, Ind, Sign, Value, NextRet),
    ( compare_value(Checked, Value, Relation),
      atom_string(Relation, Sign) ->
        RetList = [J | NextRet]
    ; RetList = NextRet
    ).

% Compare numeric fields numerically, dates chronologically, and text as atoms.
compare_value(Checked, Value, Relation) :-
    ( number(Checked) ->
        catch(atom_number(Value, Number), _, fail),
        ( Checked < Number -> Relation = (<)
        ; Checked > Number -> Relation = (>)
        ; Relation = (=)
        )
    ; atom_string(Checked, CheckedString),
      atom_string(Value, ValueString),
      ( is_date(CheckedString, Date) ->
          is_date(ValueString, OtherDate),
          compare(Relation, Date, OtherDate)
      ; compare(Relation, Checked, Value)
      )
    ).

order_sort([], _, []).
order_sort([A|As], FA, Res):-
    length(As, ALen),
    (ALen > 0 ->
        order_sort(As, FA, NextRes),
        order_sort_helper(FA, A, Retted),
        append(Retted, NextRes, Res)
    ;
        order_sort_helper(FA, A, Retted),
        Res = Retted
    ).

order_sort_helper([], _, []).
order_sort_helper([F|Fs], A, Res):-
    length(Fs, FLen),
    (FLen > 0 ->
        (F == A ->
            Res = [A]
        ;
            order_sort_helper(Fs, A, Res)
        )
    ;
        (F == A ->
            Res = [A]
        ;
            Res = []
        )
    ).

% Parse individual commands and evaluate
parse_and_evaluate(_,[], []).
parse_and_evaluate(part1,[[_,LineSplit]|T], [Query|ResultTail]):-
                nlp_parse(LineSplit,Query),
                write(Query),nl,
                parse_and_evaluate(part1,T,ResultTail).

parse_and_evaluate(part2,[[Line,LineSplit]|T], [FilteredTable|ResultTail]):-
                write(Line),nl,
                nlp_parse(LineSplit,Query),
                evaluate_logical(Query,FilteredTable),
                %write("\t"),write(FilteredTable),nl,
                print_tables(FilteredTable),
                parse_and_evaluate(part2,T,ResultTail).
% Main
main :-
    current_prolog_flag(argv, [DataFile, PrintOption|_]),
    open(DataFile, read, Stream, [encoding(utf8)]),
    read_file(Stream,Lines), %Lines contain individual line within the file split by spaces and special character like (,) and (.) .
    close(Stream),
	parse_and_evaluate(PrintOption,Lines,_).
