#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 10000 + 5;
const int MAX_M = 1010000 + 5;

int N, M;
struct Opt {
    int o, i, j;
    void read(int id) {
        if (fscanf(fout, "%[^\n]\n", buf) != 1) {
            sprintf(buf, "opt %d: not found", id);
            judge_exit(0, buf);
        }
        int len = strlen(buf);
        static int p[MAX_M], v[MAX_M], pn;
        pn = 0;
        for (int i = 0; i < len; i ++) {
            if (buf[i] == ' ') {
                buf[i] = 0;
                p[pn] = i;
                long long x = -1;
                if (sscanf(buf + i + 1, "%lld", &x) != 1) {
                    sprintf(buf, "opt %d: value not found", id);
                    judge_exit(0, buf);
                }
                if (x < 0 || x > 1e9) {
                    sprintf(buf, "opt %d: value out of range", id);
                    judge_exit(0, buf);
                }
                v[pn ++] = x;
            }
        }
        string name = buf;
        if (pn < 1 || pn > 2 || 
            pn == 1 && name != "put" && name != "compose" || 
            pn == 2 && name != "add" && name != "subtract" && name != "multiply" && name != "xor" && name != "compare") {
            sprintf(buf, "opt %d: tokens number invalid", id);
            judge_exit(0, buf);
        }
        int k = N + id - 1;
        if (name == "put") {
            o = 'p', i = v[0], j = 0;
        } else if (name == "compose") {
            o = 'c', i = v[0];
            if (i < 0 | i >= k) {
                sprintf(buf, "opt %d: value out of range", id);
                judge_exit(0, buf);
            }
        } else if (name == "add") {
            o = '+', i = v[0], j = v[1];
            if (i < 0 || i >= k || j < 0 || j >= k) {
                sprintf(buf, "opt %d: value out of range", id);
                judge_exit(0, buf);
            }
        } else if (name == "subtract") {
            o = '-', i = v[0], j = v[1];
            if (i < 0 || i >= k || j < 0 || j >= k) {
                sprintf(buf, "opt %d: value out of range", id);
                judge_exit(0, buf);
            }
        } else if (name == "multiply") {
            o = '*', i = v[0], j = v[1];
            if (i < 0 || i >= k || j < 0 || j >= k) {
                sprintf(buf, "opt %d: value out of range", id);
                judge_exit(0, buf);
            }
        } else if (name == "xor") {
            o = '^', i = v[0], j = v[1];
            if (i < 0 || i >= k || j < 0 || j >= k) {
                sprintf(buf, "opt %d: value out of range", id);
                judge_exit(0, buf);
            }
        } else if (name == "compare") {
            o = '<', i = v[0], j = v[1];
            if (i < 0 || i >= k || j < 0 || j >= k) {
                sprintf(buf, "opt %d: value out of range", id);
                judge_exit(0, buf);
            }
        }
    }
    void run(int a[], int id) {
        int k = N + id - 1;
        long long t = - 1;
        if (o == 'p') {
            t = i;
        } else if (o == 'c') {
            if (a[i] >= k) {
                sprintf(buf, "opt %d: runtime out of range", id);
                judge_exit(0, buf);
            }
            t = a[a[i]];
        } else if (o == '+') {
            t = a[i] + a[j];
        } else if (o == '-') {
            t = a[i] - a[j];
        } else if (o == '*') {
            t = 1ll * a[i] * a[j];
        } else if (o == '^') {
            t = a[i] ^ a[j];
        } else if (o == '<') {
            t = a[i] < a[j];
        } else {
            t = -1;
        }
        if (t < 0 || t > 1e9) {
            sprintf(buf, "opt %d: runtime out of range", id);
            judge_exit(0, buf);
        }
        a[k] = t;
    }
} opt[MAX_M];
int a[MAX_M], c[MAX_N];

void load_code() {
    if (fscanf(fout, "%d\n", &M) != 1) {
        judge_exit(0, "M not found");
    }
    if (M < 0 || M > 1e6) {
        judge_exit(0, "M out of range");
    }
    for (int i = 1; i <= M; i ++) {
        opt[i].read(i);
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
}
void test_one() {
    for (int i = 1; i <= M; i ++) {
        opt[i].run(a, i);
    }
    int ans = 0;
    for (int i = 0; i <= N; i ++) {
        c[i] = 0;
    }
    for (int i = 0; i < N; i ++) {
        for (int j = a[i] + 2; j <= N; j += j & -j) {
            ans += c[j];
        }
        for (int j = a[i] + 1; j >= 1; j -= j & -j) {
            c[j] ++;
        }
    }
    if (ans != a[N + M - 1]) {
        judge_exit(0, "wrong answer");
    }
    printf("++ ok\n");
}
void test_all() {
    for (int i = 0; i < N; i ++) {
        a[i] = i;
    }
    test_one();
    for (int i = 0; i + 2 < N; i += 3) {
        a[i] = i + 1, a[i + 1] = i + 2, a[i + 2] = i;
    }
    test_one();
    for (int i = 0; i + 1 < N; i += 2) {
        a[i] = i + 1, a[i + 1] = i;
    }
    test_one();
    for (int i = 0; i < N; i ++) {
        a[i] = N - 1 - i;
    }
    test_one();
    for (int k = 1; k <= 20; k ++) {
        int l, r;
        do {
            l = (rand() << 15 | rand()) % N;
            r = l + (rand() << 15 | rand()) % (k * 40);
        } while (r >= N);
        for (int i = 0; i < r - l; i ++) {
            int j = (rand() << 15 | rand()) % (i + 1), t;
            swap(a[l + i], a[l + j]);
        }
        test_one();
    }
}

int main() {
    srand(12345);
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }
    fscanf(fin, "%d", &N);
    load_code();
    test_all();
    judge_exit(1, "ok");
    return 0;
}