#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int T = 1000;
int fath[MAX_N], siz[MAX_N];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

void gen_datax() {
    FILE *fout = fopen("datax.in", "wb");
    int SN = 200000;
    fprintf(fout, "%d\n", T);
    for (int tt = 1; tt <= T; tt ++) {
        int N = 11111 - (rand() << 15 | rand()) % 1111;
        if (tt <= T / 10) N = 100000 - rand() % 100;
        int M = N - 1 - (rand() << 15 | rand()) % N;
        N = 20 - rand() % 15;
        M = 0;

        fprintf(fout, "%d %d\n", N, M);
        for (int i = 1; i <= N; i ++) {
            fath[i] = i, siz[i] = 1;
        }
        for (int i = 1; i <= M; i ++) {
            int x, y, fx, fy;
            do {
                do {
                    x = (rand() << 15 | rand()) % N + 1;
                    y = x - 10 + rand() % 21;
                } while (y < 1 || y > N);
                fx = get_fath(x), fy = get_fath(y);
            } while (fx == fy || siz[fx] + siz[fy] > SN / 4);
            fprintf(fout, "%d %d\n", x, y);
            fath[fx] = fy, siz[fy] += siz[fx];
        }
    }
    fclose(fout);

    printf("gen_std.exe < datax.in > gen_std.out\n");
    system("g++ gen_std.cpp -o gen_std.exe -O2");
    system("gen_std.exe < datax.in > gen_std.out");
}

void select_data() {
    FILE *fin = fopen("std.out", "r");
    deque<int> ca;
    int SN = 200000;
    int sn = 0;
    int cnt[2] = {};
    set<int> set_n;
    for (int t = 1; t <= T; t ++) {
        int N, ans;
        char ans_buf[20];
        fscanf(fin, "%d%s", &N, ans_buf);
        ans = ans_buf[0] - 'A';
        // if (ans == 0 && rand() % 20) continue;
        if (SN >= sn + N && !set_n.count(N) && (
                ca.empty() && ans == 1 || 
                ca.size() && N <= SN / 10 && cnt[ans] < 5 
            )) {
            cnt[ans] ++, ca.push_back(t), sn += N, set_n.insert(N);
            printf("t=%d, N=%d, ans=%s\n", t, N, ans_buf);
        }
    }
    fclose(fin);

    fin = fopen("datax.in", "r");
    FILE *fout = fopen("data/data1.in", "wb");
    fscanf(fin, "%d", &T);
    fprintf(fout, "%d\n", (int) ca.size());
    for (int t = 1; t <= T && ca.size(); t ++) {
        int n, m, x, y;
        if (t != ca.front()) {
            fscanf(fin, "%d%d", &n, &m);
            for (int i = 1; i <= m; i ++) {
                fscanf(fin, "%d%d", &x, &y);
            }
        } else {
            fscanf(fin, "%d%d", &n, &m);
            fprintf(fout, "%d %d\n", n, m);
            for (int i = 1; i <= m; i ++) {
                fscanf(fin, "%d%d", &x, &y);
                fprintf(fout, "%d %d\n", x, y);
            }
            ca.pop_front();
        }
    }
    fclose(fin);
    fclose(fout);
}

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());

    gen_datax();
    select_data();
    return 0;
}