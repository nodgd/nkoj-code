#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;

int N;
int id[MAX_N];
pair<int,int> e[MAX_N];
char s[MAX_N];

int main() {
    srand(time(0));
    for (int T = 1; T <= 20; T ++) {
        if (1) {
            string fn = "data/data" + to_string(T) + ".out";
            FILE *f = fopen(fn.c_str(), "r");
            int ans = 0;
            fscanf(f, "%d", &ans);
            if (T < 20 && ans != -1 || T == 20 && ans == -1) {
                continue;
            }
        }


        N = T <= 4 ? 10 :
            T <= 8 ? 200 :
            2000;
        for (int i = 1; i <= N; i ++) {
            int j = rand() % i + 1;
            id[i] = id[j], id[j] = i;
            s[i] = '0' + !(rand() % 3);
        }
        if (9 <= T && T <= 12) {
            for (int i = 1; i <= N; i ++) {
                s[i] = '0';
            }
            for (int i = 1; i <= 10; i ++) {
                int j = rand() % N + 1;
                s[j] = '1';
            }
        }
        s[N + 1] = 0;
        for (int i = 1; i < N; i ++) {
            int x = i + 1;
            int y = x >> 1;
            if (x > N * 0.25) y = x - 1;
            if (x > N * 0.50) y = x - 1 - rand() % 5;
            if (x > N * 0.75) y = rand() % (x - 1) + 1;
            if (rand() % 2) e[i] = make_pair(x, y);
            else e[i] = make_pair(y, x);
        }
        for (int i = 1; i < N; i ++) {
            int j = rand() % i + 1;
            swap(e[j], e[i]);
        }

        string fn = "data/data" + to_string(T) + ".in";
        FILE *f = fopen(fn.c_str(), "w");
        fprintf(f, "%d\n", N);
        fprintf(f, "%s\n", s + 1);
        for (int i = 1; i < N; i ++) {
            fprintf(f, "%d %d\n", id[e[i].first], id[e[i].second]);
        }
    }   
    return 0;
}