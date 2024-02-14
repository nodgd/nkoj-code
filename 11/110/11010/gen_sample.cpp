#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x110a);
char fn[10000];

vector<int> a[100];

void gen_one(string filename, int T, int N, int A) {
    auto write_and_run = [&] () {
        FILE *f = fopen((filename + ".in").c_str(), "w");
        fprintf(f, "%d\n", T);
        for (int tid = 1; tid <= T; tid ++) {
            int n = a[tid].size();
            if (n == 0) {
                n ++;
                a[tid].push_back(1);
            }
            fprintf(f, "%d\n", n);
            for (int i = 0; i < n; i ++) {
                fprintf(f, "%d%c", a[tid][i], i + 1 < n ? ' ' : '\n');
            }
        }
        fclose(f);

        sprintf(fn, "std.exe < %s.in > %s.ans", filename.c_str(), filename.c_str());
        system(fn);
    };
    auto read_result = [&] () {
        FILE *f = fopen((filename + ".ans").c_str(), "r");
        vector<int> res;
        for (int tid = 1; tid <= T; tid ++) {
            int x;
            double y;
            fscanf(f, "%d%lf", &x, &y);
            if (y == 0 || y == 1) {
                x = -1;
            }
            res.push_back(x);
        }
        fclose(f);
        return res;
    };

    for (int tid = 1; tid <= T; tid ++) {
        int res_ = Rand() & 1;
        while (1) {
            int n = Rand() % N + 1;
            printf("tid=%d, n=%d, res_=%d\n", tid, n, res_);
            a[tid].clear();
            for (int i = 1; i <= n; i ++) {
                int x = Rand() % A + 1;
                a[tid].push_back(x);
            }

            write_and_run();
            vector<int> res = read_result();
            for (auto r: res) printf("%d", r);
            printf("\n");
            if (res[tid - 1] == res_) break;
        }
    }
    write_and_run();
}

int main() {
    gen_one("card2", 10, 100, 100);
}