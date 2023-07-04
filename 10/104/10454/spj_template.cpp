// const char Ans[] = "";

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 200000 + 5;

int N, M, L;
struct Stack {
    int n, x[2];
    Stack() {
        n = x[0] = x[1] = 0;
    }
    inline int top() {
        return x[n - 1];
    }
    inline void pop() {
        n --;
    }
    inline void push(int y) {
        x[n ++] = y;
    }
} s[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    for (int tid = 0; fscanf(fin, "%d%d", &N, &M) == 2; tid ++) {
        for (int i = 1; i <= M; i ++) {
            fscanf(fin, "%d", &s[i].n);
            for (int j = 0; j < s[i].n; j ++) {
                fscanf(fin, "%d", &s[i].x[j]);
            }
        }

        if (fscanf(fout, "%d", &L) != 1) {
            quitf(0, "invalid output, read L failed");
        }
        if (Ans[tid] == '0') {
            if (L != -1) {
                quitf(0, "wrong answer, expect -1");
            }
        } else {
            if (L < 0 || L > N * 3 >> 1) {
                quitf(0, "invalid output, L out of range");
            }
            for (int i = 1; i <= L; i ++) {
                int f, t;
                if (fscanf(fout, "%d%d", &f, &t) != 2) {
                    quitf(0, "invalid output, read f and t failed");
                }
                if (f < 1 || f > M || t < 1 || t > M) {
                    quitf(0, "invalid output, expect f and/or t out of range");
                }
                if (s[f].n == 0) {
                    quitf(0, "wrong answer, s.pop() while empty");
                }
                if (s[t].n == 2) {
                    quitf(0, "wrong answer, s.push() while size==2");
                }
                if (s[t].n > 0 && s[f].top() != s[t].top()) {
                    quitf(0, "wrong answer, s[f].top() != s[t].top()");
                }
                s[t].push(s[f].top());
                s[f].pop();
            }
            for (int i = 1; i <= M; i ++) {
                if (s[i].n == 2) {
                    if (s[i].x[0] != s[i].x[1]) {
                        quitf(0, "wrong answer, one stack's elements are not equal");
                    }
                } else if (s[i].n != 0) {
                    quitf(0, "wrong answer, s.size() is neither 0 nor 2");
                }
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}