#include <bits/stdc++.h>
#include "testlib.h"

using namespace std;

const int MAX_N = 500000 + 5;

int subtask, n_limit, p_limit;
int N, p[MAX_N], deg[MAX_N], fath[MAX_N];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}
void init_subtask_limit() {
    subtask = 0;
    n_limit = 5e5;
    p_limit = 1e9;
    
    string g = validator.group();
    if (g.substr(0, 7) == "subtask") {
        subtask = atoi(g.c_str() + 7);
    }

    if (g == "subtask1") p_limit = 1;
    if (g == "subtask2") n_limit = 11;
    if (g == "subtask3") n_limit = 100;
    if (g == "subtask4") n_limit = 100, p_limit = 1;
    if (g == "subtask5") n_limit = 100;
    if (g == "subtask6") n_limit = 3000;
    if (g == "subtask7") p_limit = 1;
    if (g == "subtask8") ;
    if (g == "subtask9") ;
    if (g == "subtask10") ;
}
int main(int argc, char* argv[]) {
    registerValidation(argc, argv);
    init_subtask_limit();

    N = inf.readInt(1, n_limit, "n");
    inf.readEoln();
    int min_p = 1e9;
    for (int i = 1; i <= N; i ++) {
        p[i] = inf.readInt(0, p_limit, "p[" + to_string(i) + "]");
        min_p = min(min_p, p[i]);
        if (i < N) inf.readSpace();
    }
    if (subtask == 1) {
        ensuref(min_p == 1, "subtask1 all p[i] should =1");
    }
    inf.readEoln();
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    for (int i = 1; i < N; i ++) {
        int x = inf.readInt(1, N, "a[i]");
        inf.readSpace();
        int y = inf.readInt(1, N, "b[i]");
        inf.readEoln();
        deg[x] ++, deg[y] ++;
        int fx = get_fath(x), fy = get_fath(y);
        ensuref(fx != fy, "edge (%d,%d) create circle", x, y);
        fath[fx] = fy;
    }
    if (subtask == 3) {
        for (int i = 1; i <= N; i ++) {
            ensuref(deg[i] <= 10, "subtask3 deg[i] should <= 10");
        }
    } else if (subtask == 8) {
        for (int i = 2; i <= N; i ++) {
            ensuref(deg[i] <= 2, "subtask8 deg[2..N] should <= 2");
        }
    } else if (subtask == 9) {
        for (int i = 1; i <= N; i ++) {
            ensuref(deg[i] & 1, "subtask9 deg[i] should be odd");
        }
    }
    inf.readEof();
    return 0;
}