:- ['../main'].

% Run these checks from the project directory.
run_smoke_tests :-
    setup_call_cleanup(open('example.txt', read, Stream, [encoding(utf8)]),
                       read_file(Stream, Lines),
                       close(Stream)),
    check_output('tests/expectedoutput_part1.txt',
                 parse_and_evaluate(part1, Lines, _)),
    check_output('tests/expectedoutput_part2.txt',
                 parse_and_evaluate(part2, Lines, _)),
    check_output('tests/expectedoutput_part2_FilteredTable.txt',
                 print_filtered(Lines)),
    check_query("Get ProductName from product where either CategoryID is greater than 4 or SupplierID is less than 3 and Price is greater than 25.",
                [[product, ['ProductName'], [['UncleBobOrganicDriedPears'], ['MishiKobeKiku'], ['Ikura'], ['AliceMutton'], ['FooBar']]]]),
    check_query("Get ProductName from product where Price is greater than 1000 and CategoryID is greater than 4.",
                [[product, ['ProductName'], []]]),
    check_query("Get ProductName from product where either Price is greater than 1000 or ProductID equals 1.",
                [[product, ['ProductName'], [['Chais']]]]),
    check_query("Get ProductName from product where either ProductID equals 1 or Price is greater than 1000.",
                [[product, ['ProductName'], [['Chais']]]]),
    check_query("Get ProductName from product where Price equals 21.35.",
                [[product, ['ProductName'], [['ChefAntonsGumboMix']]]]),
    check_query("Get CustomerID from customer where Country equals UK.",
                [[customer, ['CustomerID'], [[4], [11]]]]),
    check_query("Get EmployeeID from employee where BirthDate equals 2-19-1952.",
                [[employee, ['EmployeeID'], [[2]]]]),
    check_query("Get EmployeeID from employee where BirthDate is less than 1-1-1900.",
                [[employee, ['EmployeeID'], []]]),
    require(is_date("2-29-2000", date(2000, 2, 29)), 'leap day'),
    require(\+ is_date("2-29-1900", _), 'invalid date'),
    require(\+ is_date("2-30-2000", _), 'invalid day'),
    require(\+ parse_sentence("Get all from employee unexpected.", _), 'reject trailing tokens'),
    writeln('All output comparisons and regression checks passed.').

check_output(Path, Goal) :-
    read_file_to_string(Path, Expected, [encoding(utf8)]),
    with_output_to(string(Actual), Goal),
    require(Actual == Expected, Path).

print_filtered([]).
print_filtered([[Line, Tokens] | Rest]) :-
    nlp_parse(Tokens, Query),
    evaluate_logical(Query, Table),
    format('~w~n\t~w~n', [Line, Table]),
    print_filtered(Rest).

parse_sentence(Sentence, Query) :-
    split_with_two_separators(Sentence, Parts),
    convert_strings_to_atoms(Parts, Tokens),
    nlp_parse(Tokens, Query).

check_query(Sentence, Expected) :-
    require((parse_sentence(Sentence, Query),
             evaluate_logical(Query, Actual),
             Actual == Expected), Sentence).

require(Goal, Label) :-
    ( once(Goal) -> format('PASS: ~w~n', [Label])
    ; format(user_error, 'FAIL: ~w~n', [Label]),
      halt(1)
    ).
