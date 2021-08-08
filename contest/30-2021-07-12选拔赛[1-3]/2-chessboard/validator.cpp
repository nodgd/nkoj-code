#include <bits/stdc++.h>
#include "testlib.h"

using namespace std;

int main(int argc, char* argv[]) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 3000, "n");
    inf.readSpace();
    int m = inf.readInt(1, 3000, "m");
    inf.readEoln();

    if (validator.group() == "subtask2") ensure_ext(max(n, m) <= 10);
    if (validator.group() == "subtask3") ensure_ext(max(n, m) <= 50);
    if (validator.group() == "subtask4") ensure_ext(max(n, m) <= 300);
    if (validator.group() == "subtask5") ensure_ext(max(n, m) <= 1000);
    if (validator.group() == "subtask6") ensure_ext(max(n, m) <= 1000);

    int cnt = 0;
    for (int i = 1; i <= n; i ++) {
        string line = inf.readString("[.#]{1,3000}", "line" + to_string(i));
        ensure_ext(line.length() == m);
        for (int j = 0; j < m; j ++) cnt += line[j] == '#';
        if (validator.group() == "subtask1") ensuref(cnt <= 0, "too many '#'");
        if (validator.group() == "subtask5") ensuref(cnt <= 60, "too many '#'");
    }
    
    inf.readEof();
    
    return 0;
}