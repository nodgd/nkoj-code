#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10752);
int pid;
char fn[1000];

const int MAX_N = 3000 + 5;


void gen_one(string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 10;
    int N = 3000;
    int M = 1e9 + 7;
    static int n_[100];

    static vector<pair<int,pair<int,int>>> val;
    static char is_prime[MAX_N];
    if (!is_prime[2]) {
        for (int i = 2; i <= N; i ++) {
            is_prime[i] = 1;
        }
        for (int i = 2; i <= N; i ++) {
            if (is_prime[i]) {
                for (int j = i + i; j <= N; j += i) {
                    is_prime[j] = 0;
                }
            }
        }
        for (int n = 2; n <= N; n ++) {
            int a = 0, b = 0;
            for (int p = 2; p <= n; p ++) {
                if (!is_prime[p]) continue;
                int s = 0;
                for (int t = n / p; t; t /= p) s += t;
                if (s & 1) (p <= 53 ? a : b) ++;
            }
            val.push_back(make_pair(n, make_pair(a, a + b)));
        }
    }
    if (Ty == "most") {
        sort(val.begin(), val.end(), [] (auto a, auto b) {
            return a.second.second > b.second.second;
        });
    } else if (Ty == "full") {
        sort(val.begin(), val.end(), [] (auto a, auto b) {
            return a.second.first > b.second.first;
        });
    }


    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= 10; tid ++) {
        int n, m;
        if (Ty == "small") {
            n = tid;
            m = Rand() % 50 + 2;
        } else if (Ty == "rand") {
            n = Rand() % N + 1;
            m = Rand() % (M - 1) + 2;
        } else if (Ty == "big") {
            n = N - Rand() % (N / 5);
            m = M - Rand() % (M / 5);
        } else {
            auto t = val[tid - 1];
            n = t.first;
            printf("%s: %d,(%d,%d)\n", Ty.c_str(), t.first, t.second.first, t.second.second);
            m = M - Rand() % (M / 5);
        }
        fprintf(f, "%d %d\n", n, m);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one("small");
    gen_one("rand");
    gen_one("big");
    gen_one("most");
    gen_one("full");
    return 0;
}