#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(double sco, const char* rep) {
    printf("%.20lf\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 5000 + 5;
const int MAX_X = 500 + 5;
const int MAX_TESTCASES = 200000;

int N, Subtask;
int Xlim, X;
int s[MAX_X][MAX_N];

void read_all() {
    fscanf(fin, "%d%d", &N, &Subtask);
    Xlim = Subtask <= 1 ? 500 : Subtask == 2 ? 70 : 60;
    if (fscanf(fout, "%d", &X) != 1) {
        judge_exit(0, "read X failed");
    }
    if (X < 0 || X > Xlim) {
        judge_exit(0, "X out of range");
    }
    for (int i = 0; i <= X; i ++) {
        for (int j = 0; j <= N; j ++) {
            if (fscanf(fout, "%d", &s[i][j]) != 1) {
                judge_exit(0, "read s[i][j] failed");
            }
            if (j == 0 && (s[i][j] < 0 || s[i][j] > 1) ||
                j >= 1 && (s[i][j] < -2 || s[i][j] > X)) {
                judge_exit(0, "s[i][j] out of range");
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
}

char simu_vis[MAX_N][MAX_N];
int simu_cnt, val_vis[MAX_N];
void simulate_one(int A, int B) {
    if (A == B || simu_vis[A][B]) return;
    simu_vis[A][B] = 1, simu_cnt ++;
    int wb = 0;
    while (val_vis[wb] != simu_cnt) {
        val_vis[wb] = simu_cnt;
        int look = s[wb][0];
        wb = s[wb][look == 0 ? A : B];
        if (wb < 0) break;
    }
    if (wb != (A < B ? -1 : -2)) {
        sprintf(buf, "simulate failed N=%d,A=%d,B=%d", N, A, B);
        judge_exit(0, buf);
    }
}

void simulate_all() {
    srand(12345);
    if (N * (N - 1) <= MAX_TESTCASES) {
        for (int i = 1; i <= N; i ++) {
            for (int j = i + 1; j <= N; j ++) {
                simulate_one(i, j);
                simulate_one(j, i);
            }
        }
        return;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= i + 6 && j <= N; j ++) {
            simulate_one(i, j);
            simulate_one(j, i);
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1, k; j <= N; j += 7) {
            k = j + rand() % 7, k = k > N ? N : k;
            simulate_one(i, k);
            k = j + rand() % 7, k = k > N ? N : k;
            simulate_one(k, i);
        }
    }
    for (int i = 1; i <= 50 && i <= N; i ++) {
        for (int j = N < 50 ? 1 : N - 50 + 1; j <= N; j ++) {
            simulate_one(i, j);
            simulate_one(j, i);
        }
    }
    while (simu_cnt < MAX_TESTCASES) {
        int i = rand() % N + 1;
        int j = rand() % N + 1;
        simulate_one(i, j);
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }
    read_all();
    simulate_all();
    
    double sco = 0;
    sprintf(buf, "ok, X=%d", X);
    if (Subtask != 3 || X <= 20) {
        judge_exit(1, buf);
    } else {
        double sco = 
            X > 60 ? 0 :
            X >= 40 ? 20 :
            X >= 26 ? 25 + 1.5 * (40 - X) :
            X == 25 ? 50 :
            X == 24 ? 55 :
            X == 23 ? 62 :
            X == 22 ? 70 :
            X == 21 ? 80 :
            90;
        judge_exit(sco / 90.0, buf);
    }
    return 0;
}