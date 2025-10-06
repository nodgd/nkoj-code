#include "testlib.h"
#include <bits/stdc++.h>

using namespace std;

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);

    int N = inf.readInt();
    inf.readEoln();
    for (int i = 1; i <= N; i ++) {
        string a = inf.readToken();
        int k = inf.readInt(), c = 0;
        string b = ouf.readToken();
        ouf.readEoln();
        if (a.size() != b.size()) {
            quitf(_wa, "wrong answer [1]");
        }
        for (int i = 0; i < a.size(); i ++) {
            if (b[i] < 'A' || b[i] > 'z') {
                quitf(_wa, "wrong answer [2]");
            }
            if (b[i] == a[i] + 32 || b[i] == a[i] - 32) {
                c ++;
            } else if (b[i] != a[i]) {
                quitf(_wa, "wrong answer [3]");
            }
        }
        if (c != k) {
            quitf(_wa, "wrong answer [4]");
        }
    }
    ouf.readEof();
    quitf(_ok, "ok");
    return 0;
}