#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10385);
int pid;
char fn[1000];

const int MAX_N = 1e7 + 5;

char a[MAX_N];

void gen_one(int SN) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = SN == 20 ? 1 : 10;
    vector<int> nn;
    nn.resize(T, 1);
    for (int i = 1, j; i <= SN - T; i ++) {
        for (j = 0; j + 1 < T && Rand() % 2; j ++);
        nn[j] ++;
    }
    fprintf(f, "%d\n", T);
    for (int n: nn) {
        a[0] = '0' + Rand() % 2;
        for (int i = 1; i < n; i ++) {
            if (Rand() % min(1000, n / 2) == 0) {
                a[i] = '1' - a[i - 1] + '0';
            } else {
                a[i] = a[i - 1];
            }
        }
        a[n] = 0;
        fprintf(f, "%s\n", a);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}
void gen_enum(int SN) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    vector<pair<int,int>> ns;
    for (int n = 1; n <= SN; n ++) {
        for (int s = 0; s < 1 << n && n <= SN; s ++) {
            ns.push_back(make_pair(n, s));
            SN -= n;
        }
    }
    int T = ns.size();
    fprintf(f, "%d\n", T);
    for (int i = 0; i < T; i ++) {
        int n = ns[i].first, s = ns[i].second;
        for (int j = 0; j < n; j ++) {
            a[j] = '0' + (s >> j & 1);
        }
        a[n] = 0;
        fprintf(f, "%s\n", a);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}


int main() {
    gen_one(20);
    gen_one(1000);
    gen_one(100000);
    gen_one(10000000);
    gen_enum(10000000);
    return 0;
}