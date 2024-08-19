#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11091);
int sid, pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N, int T, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    
    int H = 1e6;
    static int h[MAX_N];
    if (Ty == "") {
        for (int i = 1; i <= N; i ++) {
            h[i] = Rand() % H + 1;
        }
    } else if (Ty == "V") {
        for (int i = 1; i <= N; i ++) {
            h[i] = Rand() % H + 1;
        }
        int k = Rand() % (N / 3) + (N / 3);
        sort(h + 1, h + k + 1, greater<int>());
        sort(h + k + 1, h + N + 1);
    } else if (Ty == "^") {
        for (int i = 1; i <= N; i ++) {
            h[i] = Rand() % H + 1;
        }
        int k = Rand() % (N / 3) + (N / 3);
        sort(h + 1, h + k + 1);
        sort(h + k + 1, h + N + 1, greater<int>());
    } else if (Ty == "W") {
        for (int i = 1; i <= N; i ++) {
            while (1) {
                h[i] = Rand() % H + 1;
                if (i == 1) break;
                if (i & 1 && h[i] > h[i - 1]) break;
                if (~i & 1 && h[i] < h[i - 1]) break;
                if (Rand() % 20 == 0) {
                    h[i] = h[i - 1];
                    break;
                }
            }
        }
    } else if (Ty == "~") {
        for (int i = 1; i <= N; i ++) {
            h[i] = Rand() % H + 1;
            if (i > 10 && Rand() % 3) {
                h[i] = h[Rand() % (i - 1) + 1];
            }
        }
    } else if (Ty == "+") {
        for (int i = 1; i <= N; i ++) {
            h[i] = Rand() % (H / 100) + 1;
            if (Rand() & 1) {
                h[i] = H + 1 - h[i];
            }
        }
    } else {
        exit(-1);
    }



    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", h[i], i < N ? ' ' : '\n');
    }
    fprintf(f, "%d\n", T);
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(1000, 2, "");
    gen_one(1000, 2, "V");
    gen_one(1000, 2, "^");
    gen_one(1000, 2, "W");
    gen_one(1000, 2, "~");
    gen_one(1000, 2, "+");

    sid = 2, pid = 0;
    gen_one(2e5, 1, "");
    gen_one(2e5, 1, "V");
    gen_one(2e5, 1, "^");
    gen_one(2e5, 1, "W");
    gen_one(2e5, 1, "~");
    gen_one(2e5, 1, "+");
    
    sid = 3, pid = 0;
    gen_one(2e5, 2, "");
    gen_one(2e5, 2, "V");
    gen_one(2e5, 2, "^");
    gen_one(2e5, 2, "W");
    gen_one(2e5, 2, "~");
    gen_one(2e5, 2, "+");
    return 0;
}