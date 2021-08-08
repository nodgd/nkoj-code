#include <bits/stdc++.h>
#include "testlib.h"

using namespace std;

const int MAX_N = 1000000 + 5;

int N, a[MAX_N], p[MAX_N];

int main(int argc, char *argv[]) {
    registerValidation(argc, argv);

    N = inf.readInt(1, 500000, "n");

    if (validator.group() == "subtask1") ensure_ext(N <= 2);
    if (validator.group() == "subtask2") ensure_ext(N <= 10);
    if (validator.group() == "subtask3") ensure_ext(N <= 100);
    if (validator.group() == "subtask4") ensure_ext(N <= 5000);

    inf.readEoln();
    for (int i = 1; i <= N << 1; i ++) {
        a[i] = inf.readInt(-N, N, "a[" + to_string(i) + "]");
        ensure(a[i] != 0);
        ensuref(!p[a[i] + N], "number %d more than once", a[i]);
        p[a[i] + N] = 1;
        if (i < N << 1) inf.readSpace();
    }
    inf.readEoln();
    inf.readEof();

    if (validator.group() == "subtask5") {
        for (int i = 1; i <= N << 1; i += 2) {
            ensuref(a[i] > 0, "a[%d] should > 0", i);
        }
    } else if (validator.group() == "subtask6") {
        for (int i = 1; i <= N; i ++) {
            ensuref(a[i] > 0, "a[%d] should > 0", i);
        }
    }

    return 0;
}