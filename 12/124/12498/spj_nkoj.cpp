#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

typedef long long i64;
const int N = 19;
const int B = 60;
const i64 b[60][8] = {
{63,1090785345,},
{95,2000,34087043,50597953,},
{159,1992,17567809,34087106,},
{207,972,532675,798785,},
{222,984,34087105,34345025,},
{287,1988,17051713,34091138,},
{335,970,536707,790721,},
{399,966,274625,536770,},
{455,12483,},
{461,718,536643,794817,},
{462,536769,},
{476,34091073,},
{543,1986,17043649,34349186,},
{591,969,790595,794755,},
{655,965,274499,794818,},
{783,963,266435,798850,},
{839,907,274563,790722,},
{903,274626,},
{1055,1985,17043523,50864258,},
{1551,1923,17043650,17571970,},
{1799,17051778,},
{4175,61960,1065223,1839169,},
{4295,16775,28865,29060,},
{4302,29448,1065347,1585217,},
{4423,24839,28739,28996,},
{4547,8583,25028,28866,},
{4549,20932,24711,28803,},
{4550,12740,24771,24963,},
{4556,13192,1073283,1581249,},
{5057,33736,532615,1843330,},
{5058,17352,532867,1585282,},
{5060,9160,548995,1581250,},
{5064,1581187,},
{8335,61700,290881,1065412,},
{8391,12737,16838,29058,},
{8398,29444,553025,1065410,},
{8643,8646,12738,25026,},
{8645,12675,20930,24774,},
{8652,13188,549057,1073346,},
{9091,49604,290946,532932,},
{9153,33732,532678,811138,},
{9154,17348,532930,553090,},
{9156,549058,},
{12359,16711,28934,28993,},
{12423,16837,20929,28806,},
{12430,28940,1065409,1077313,},
{12486,12678,16835,25025,},
{12684,1073345,},
{13186,16844,532929,1077378,},
{16655,61570,266689,1077508,},
{17159,57538,266690,553220,},
{17283,49602,274818,536964,},
{17345,33730,536710,795010,},
{17346,536962,},
{33295,61505,266311,1851652,},
{33543,57537,266438,811268,},
{33667,49601,274566,795012,},
{33729,794758,},
{49415,57475,266692,291076,},
{49539,274820,},
};

int T, f[B + 5];
char mp[N + 5][N + 5];

void dfs(int x, int y, char c, vector<int> &v) {
    if (x < 1 || x > N) return;
    if (y < 1 || y > N) return;
    if (mp[x][y] != c) return;
    mp[x][y] = '.';
    v.push_back(x * 32 + y);
    dfs(x + 1, y, c, v);
    dfs(x - 1, y, c, v);
    dfs(x, y + 1, c, v);
    dfs(x, y - 1, c, v);
}

int run_test() {
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= N; y ++) {
            if (x == 10 && y == 10) {
                if (mp[x][y] != '.') {
                    quitf(0, "final: wrong answer, expect '.'");
                }
            } else {
                if (mp[x][y] < '0' || mp[x][y] > '9') {
                    quitf(0, "final: wrong answer, expect '0'-'9'");
                }
            }
        }
    }
    for (int i = 0; i < B; i ++) f[i] = 0;
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= N; y ++) {
            if (mp[x][y] == '.') continue;
            vector<int> v;
            dfs(x, y, mp[x][y], v);
            if (v.size() != 6) return f[0] = -1;
            int xl = x, yl = y;
            for (int p: v) {
                int xp = p / 32;
                int yp = p % 32;
                xl = xl > xp ? xp : xl;
                yl = yl > yp ? yp : yl;
            }
            i64 s = 0;
            for (int p: v) {
                int xp = p / 32 - xl;
                int yp = p % 32 - yl;
                s |= 1ll << (xp * 6 + yp);
            }
            for (int i = 0; i < B; i ++) {
                for (int j = 0; j < 8; j ++) {
                    if (s == b[i][j]) f[i] ++;
                }
            }
        }
    }
    sort(f, f + B);
    return 0;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1, t; tid <= T; tid ++) {
        for (int i = 1; i <= N; i ++) {
            fscanf(fin, "%s", mp[i] + 1);
        }
        if (run_test() == -1) {
            if (fscanf(fout, "%d", &t) != 1 || t != -1) {
                sprintf(buf, "wrong answer, line %d expect '-1'", tid);
                quitf(0, buf);
            }
        } else {
            for (int i = B - 1; i >= 0; i --) {
                if (fscanf(fout, "%d", &t) != 1 || t != f[i]) {
                    sprintf(buf, "wrong answer, line %d ...", tid);
                    quitf(0, buf);
                }
            }
        }
    }

    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%s", buf) != 1 || strlen(buf) != N) {
            quitf(0, "final: invalid output");
        }
        for (int j = 1; j <= N; j ++) {
            mp[i][j] = buf[j - 1];
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    run_test();
    if (f[0] != 1 || f[B - 1] != 1) {
        quitf(0, "final: wrong answer, ...");
    }
    quitf(1, "ok");
    return 0;
}