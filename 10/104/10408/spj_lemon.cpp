#include "testlib.h"

using namespace std;

typedef long long i64;
typedef double f64;

int main(int argc, char* argv[]) {
    registerLemonChecker(argc, argv);

    int N = inf.readInt();
    double S = 0;
    for (int i = 1; i <= N; i ++) {
        int x1, y1, x2, y2;
        x1 = inf.readInt();
        y1 = inf.readInt();
        x2 = inf.readInt();
        y2 = inf.readInt();
        S += sqrt(1.0 * (x1 - x2) * (x1 - x2) + 1.0 * (y1 - y2) * (y1 - y2));
    }
    S = max(S, 1.0) * 1e-10;
    int Q = inf.readInt();

    for (int i = 1; i <= Q; i ++) {
        double a = ouf.readDouble();
        double b = ans.readDouble();
        if (abs(a - b) > S) {
            quitf(_wa, "line %d , expected %.15lf , found %.15lf .", i, b, a);
        }
    }
    quitf(_ok, "ok, %d line(s).", Q);
    return 0;
}