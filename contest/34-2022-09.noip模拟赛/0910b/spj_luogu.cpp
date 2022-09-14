#include "testlib.h"

using namespace std;

const int MAX_N = 100000 + 5;

int N, M, S, M_, S_;
int state[MAX_N], last_pos[MAX_N], from_rot[MAX_N], rot;

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);

    N = inf.readInt(), M_ = inf.readInt(), S_ = inf.readInt();
    for (int i = 0, x; i < N; i ++) {
        x = inf.readInt();
        last_pos[x] = i, state[x] = 0;
    }

    M = ouf.readInt(0, M_, "m");
    ouf.readEoln();
    for (int i = 1; i <= M; i ++) {
        int op = ouf.readInt(1, 3, "op");
        if (op == 1) {
            int k = ouf.readInt(1, N, "k");
            if ((S += k) > S_) {
                quitf(_wa, "s out of limits");
            }
            for (int j = 1; j <= k; j ++) {
                int x = ouf.readInt(0, N - 1, "x");
                if (state[x]) {
                    quitf(_wa, "op=1, state of x error");
                }
                state[x] = 1;
                from_rot[x] = rot;
            }
        } else if (op == 2) {
            int k = ouf.readInt(1, N, "k");
            if ((S += k) > S_) {
                quitf(_wa, "s out of limits");
            }
            for (int j = 1; j <= k; j ++) {
                int x = ouf.readInt(0, N - 1, "x");
                if (!state[x]) {
                    quitf(_wa, "op=22, state of x error");
                }
                state[x] = 0;
                last_pos[x] = (last_pos[x] + rot - from_rot[x]) % N;
            }
        } else {
            int t = ouf.readInt(1, N - 1, "t");
            rot += t;
        }
        ouf.readEoln();
    }
    ouf.readEof();
    for (int x = 0; x < N; x ++) {
        if (state[x] || last_pos[x] != x) {
            quitf(_wa, "chess x=%d in wrong place", x);
        }
    }
    quitf(_ok, "ok");
    return 0;
}