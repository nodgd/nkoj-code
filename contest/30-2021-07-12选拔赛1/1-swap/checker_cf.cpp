#include <bits/stdc++.h>
#include "testlib.h"

using namespace std;

const int MAX_N = 1000000 + 5;

int N, a[MAX_N], p[MAX_N], b[MAX_N];

int main(int argc, char *argv[]) {
    registerTestlibCmd(argc, argv);

    N = inf.readInt(1, 500000, "n");
    for (int i = 1; i <= N << 1; i ++) {
        a[i] = inf.readInt(-N, N, "a[" + to_string(i) + "]");
        if (a[i] == 0) {
            inf.quitf(_wa, "a[%d]==0", i);
        }
        p[a[i] + N] = i;
    }
    inf.readEoln();
    inf.readEof();

    ouf.readWord("Yes");
    ouf.readEoln();
    for (int i = 1; i <= N << 1; i ++) {
        b[i] = ouf.readInt(-N, N, "b[" + to_string(i) + "]");
        if (b[i] == 0) {
            quitf(_wa, "b[%d]==0", i);
        }
    }
    for (int i = 1; i <= N << 1; i ++) {
        if (a[i] != b[i]) {
            int j = p[b[i] + N];
            if (a[j] != b[i] || a[i] != b[j]) {
                quitf(_wa, "invalid swap option");
            }
        }
    }
    for (int i = 1; i <= N << 1; i += 2) {
        if (b[i] + b[i + 1] != 0) {
            quitf(_wa, "invalid final array");
        }
    }

    quitf(_ok, "ok");
    return 0;
}