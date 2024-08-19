#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11156);
int pid;
char fn[1000];

void gcd(int x, int y, vector<int> &v) {
    if (x < y) swap(x, y);
    int t = x % y;
    if (t > 0) {
        v.push_back(t);
        gcd(y, t,v);
    }
}

void gen_one(int N, int M, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    M = Rand() % (M / 3) + (M / 2);
    vector<int> v;
    if (Ty == 11) {
        for (int i = 1; i <= N; i ++) {
            int x, y, t;
            do {
                x = Rand() % M + 1;
                y = Rand() % M + 1;
                if (Rand() % 5) {
                    t = Rand() % 300 + 50;
                    x -= x % t;
                    y -= y % t;
                }
            } while (x == 0 || y == 0 || x == y);
            vector<int> v_;
            gcd(x, y, v_);
            if (v.size() + v_.size() > N) break;
            for (int t: v_) v.push_back(t);
        }
    } else if (Ty == 12 || Ty == 22) {
        for (int i = 1; i <= N * 0.5; i ++) {
            int x, y;
            do {
                x = min(min(Rand() % (M / 3), Rand() % (M / 3)), Rand() % (M / 3)) + 1;
                y = Rand() % (M / 2);
                y -= y % x;
            } while (y <= M / 3 || x + y + y > M);
            if (Ty == 22 && i == 1) {
                y += Rand() % (x - 1) + 1;
            }
            v.push_back(x);
            v.push_back(y);
        }
    } else if (Ty == 21) {
        for (int i = 1; i <= N; i ++) {
            int x = M + 1 - i;
            v.push_back(x);
        }
    }

    shuffle(v.begin(), v.end(), Rand);
    N = v.size();
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", v[i - 1], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1e3, 1e9, 11);
    gen_one(1e3, 1e9, 12);
    gen_one(1e3, 1e9, 21);
    gen_one(1e3, 1e9, 22);
}