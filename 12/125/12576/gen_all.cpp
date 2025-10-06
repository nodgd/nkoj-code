#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12576);
int pid;
char fn[1000];

const int MAX_N = 10000 + 5;
struct Data {
    int x, y, k;
    string s;
    Data(int x_, int y_, int k_, char* s_) {
        x = x_, y = y_, k = k_, s = s_;
        assert(s.size() == x + y);
    }
};

void gen_one(string Ty) {
    static char a[MAX_N];
    static int al[MAX_N], ar[MAX_N];

    auto calc = [&] (int &x, int &y, int &k) {
        int n = strlen(a + 1);
        x = 0, y = 0, k = 0;
        for (int i = 1; i <= n; i ++) {
            x += a[i] == '0';
            y += a[i] == '1';
        }
        for (int i = 1, t0 = 0, t1 = 0; i <= n; i ++) {
            if (a[i] == '0') t0 ++;
            else t1 = max(t0, t1) + 1;
            al[i] = max(t0, t1);
        }
        for (int i = n, t0 = 0, t1 = 0; i >= 1; i --) {
            if (a[i] == '0') t0 ++;
            else t1 = max(t0, t1) + 1;
            ar[i] = max(t0, t1);
        }
        for (int i = 1; i < n; i ++) {
            k = max(k, min(al[i], ar[i + 1]));
        }
        return make_tuple(x, y, k);
    };

    if (Ty == "small") {
        vector<Data> data;
        static int g[15][15][15];
        for (int n = 4; n <= 8; n ++) {
            memset(g, 0, sizeof(g));
            for (int s = 0; s < 1 << n; s ++) {
                for (int i = 1; i <= n; i ++) {
                    a[i] = (s >> i - 1 & 1) + '0';
                }
                int x, y, k;
                calc(x, y, k);
                for (int i = k; i >= 1; i --) {
                    g[x][y][i] = max(g[x][y][i], s);
                }
            }
            for (int x = 1; x < n; x ++)  {
                int y = n - x;
                for (int k = 1; k < x + y; k ++) {
                    for (int s = 0; s < 1 << n; s ++) {
                        for (int i = 1; i <= n; i ++) {
                            a[i] = (s >> i - 1 & 1) + '0';
                        }
                        data.push_back(Data(x, y, k, a + 1));
                        if (s > g[x][y][k]) break;
                    }
                    if (!g[x][y][k]) break;
                }
            }
        }
        for (int l = 0, r; l < (int)data.size(); l = r) {
            int sx = 0, sy = 0;
            for (r = l; r < (int)data.size(); r ++) {
                if (sx + data[r].x > 5000) break;
                if (sy + data[r].y > 5000) break;
                sx += data[r].x;
                sy += data[r].y;
            }
            sprintf(fn, "data/%d.in", ++ pid);
            FILE *fin = fopen(fn, "w");
            fprintf(fin, "%d\n", r - l);
            for (; l < r; l ++) {
                auto &d = data[l];
                fprintf(fin, "%d %d %d\n", d.x, d.y, d.k);
                fprintf(fin, "%s\n", d.s.c_str());
            }
            fclose(fin);
        }


    } else {
        int x = 5000, y = 5000, k;
        if (Ty.substr(0, 4) == "rand") {
            for (int i = 1; i <= x + y; i ++) a[i] = '0';
            for (int i = 1, j; i <= y; i ++) {
                do {
                    j = max(Rand() % (x + y) + 1, Rand() % (x + y) + 1);
                    if (Ty[4] == '1') j = Rand() % (x + y) + 1;
                } while (a[j] == '1');
                a[j] = '1';
            }
            calc(x, y, k);
        } else {
            for (int i = 1; i <= x + y; i ++) {
                a[i] = '0';
                if (Ty[4] == '1' && Rand() % 20 == 0) a[i] = '1';
            }
            k = Ty[4] == '1' ? 4000 : 3000;
        }
        assert(strlen(a + 1) == x + y);

        sprintf(fn, "data/%d.in", ++ pid);
        FILE *fin = fopen(fn, "w");
        fprintf(fin, "1\n");
        fprintf(fin, "%d %d %d\n", x, y, k);
        fprintf(fin, "%s\n", a + 1);
        fclose(fin);
    }

}

int main() {
    gen_one("small");
    gen_one("rand1");
    gen_one("rand2");
    gen_one("full1");
    gen_one("full2");

    for (int p = 1; p <= pid; p ++) {
        sprintf(fn, "std.exe < data/%d.in > data/%d.out", p, p);
        system(fn);
    }
}