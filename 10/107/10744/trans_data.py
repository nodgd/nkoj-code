import os

Subtask = [
    ["0-01", "0-02"],
    ["1-01", "1-02", "1-03", "two_rows_empty-01", "two_rows_empty-02", "two_rows_empty-03", "two_rows_empty-04", "two_rows_empty-05"],
    ["2-01", "two_rows_empty-01", "two_rows_empty-02", "two_rows_empty-03", "two_rows_empty-04", "two_rows_empty-05", "two_rows_random-01", "two_rows_random-02", "two_rows_random-03", "two_rows_random-04", "two_rows_random-05", "two_rows_random-06", "two_rows_random-07", "two_rows_random-08", "two_rows_random-09", "two_rows_two_dir-01", "two_rows_two_dir-02", "two_rows_two_dir-03", "two_rows_two_dir-04", "two_rows_two_dir-05", "two_rows_two_dir-06", "two_rows_two_dir-07", "two_rows_two_dir-08", "two_rows_two_dir-09"],
    ["3-01", "random_tree-01", "random_tree-02", "random_tree-03", "random_tree-04", "random_tree-05", "random_tree-06", "random_tree-07", "random_tree-08", "random_tree-09", "random_tree-10", "random_tree-11"],
    ["1-01", "1-02", "1-03", "4-01", "4-02", "4-03", "two_dir_random-01", "two_dir_random-02", "two_dir_random-03", "two_dir_random-04", "two_dir_random-05", "two_dir_random-06", "two_dir_random-07", "two_dir_random-08", "two_dir_random-09", "two_dir_random-10", "two_dir_random-11", "two_dir_unique-01", "two_dir_unique-02", "two_dir_unique-03", "two_dir_unique-04", "two_dir_unique-05", "two_dir_unique-06", "two_dir_unique-07", "two_dir_unique-08", "two_dir_unique-09", "two_dir_unique-10", "two_rows_empty-01", "two_rows_empty-02", "two_rows_empty-03", "two_rows_empty-04", "two_rows_empty-05", "two_rows_two_dir-01", "two_rows_two_dir-02", "two_rows_two_dir-03", "two_rows_two_dir-04", "two_rows_two_dir-05", "two_rows_two_dir-06", "two_rows_two_dir-07", "two_rows_two_dir-08", "two_rows_two_dir-09"],
    ["5-01", "5-02", "5-03", "full_random-01", "full_random-02", "full_random-03", "full_random-04", "full_random-05", "full_random-06", "full_random-07", "full_random-08", "full_random-09", "full_random-10", "partial_scoring-01", "partial_scoring-02", "partial_scoring-03", "partial_scoring-04", "partial_scoring-05", "partial_scoring-06", "partial_scoring-07", "partial_scoring-08", "partial_scoring-09", "partial_scoring-10", "partial_scoring-11", "partial_scoring-12", "partial_scoring-13", "partial_scoring-14", "partial_scoring-15", "partial_scoring-16", "partial_scoring-17", "partial_scoring-18", "partial_scoring-19", "partial_scoring-20", "partial_scoring-21", "partial_scoring-22", "partial_scoring-23", "partial_scoring-24", "partial_scoring-25", "partial_scoring-26", "partial_scoring-27", "partial_scoring-28", "partial_scoring-29", "partial_scoring-30", "partial_scoring-31", "partial_scoring-32", "partial_scoring-33", "partial_scoring-34", "partial_scoring-35", "partial_scoring-36", "partial_scoring-37", "partial_scoring-38", "partial_scoring-39", "partial_scoring-40", "partial_scoring-41", "partial_scoring-42", "partial_scoring-43", "partial_scoring-44", "partial_scoring-45", "partial_scoring-46", "partial_scoring-47", "partial_scoring-48", "partial_scoring-49", "partial_scoring-50", "partial_scoring-51", "partial_scoring-52", "partial_scoring-53", "partial_scoring-54", "partial_scoring-55", "partial_scoring-56", "partial_scoring-57", "partial_scoring-58", "partial_scoring-59", "partial_scoring-60", "partial_scoring-61", "unique_shortest-01", "unique_shortest-02", "unique_shortest-03", "unique_shortest-04", "unique_shortest-05", "unique_shortest-06", "unique_shortest-07", "unique_shortest-08", "unique_shortest-09", "unique_shortest-10"],
]

code = ""
for sid in range(len(Subtask)):
    for fn in Subtask[sid]:
        data = open('data/' + fn + '.in').read().replace('\n', '    ')
        code += 'testdata[' + str(sid) + '].push_back("' + data + '");\n'
    code += "\n"

open('trans_data.out', 'w').write(code)
