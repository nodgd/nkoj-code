#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;
int pid;
char fn[100];

void gen1() {
    sprintf(fn, "%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    int T = 252;
    fprintf(f, "%d\n", T);
    for (int n = 4; n <= 128; n <<= 1) {
        for (int k = 0; k < n; k ++) {
            fprintf(f, "%d %d\n", n, k);
        }
    }
    fclose(f);
}
void gen2() {
    vector<int> N;
    map<int,int> cnt;
    for (int n = 1 << 8; n <= 1 << 12; n <<= 1) {
        cnt[n] = 0;
    }
    int S = 0;
    for (; S + (1 << 8) <= 1 << 16 && N.size() < 400; ) {
        int n = Rand() % 5 + 8;
        n = 1 << n;
        if (S + n <= 1 << 16 && cnt[n] < n) {
            N.push_back(n);
            cnt[n] ++;
            S += n;
        }
    }
    int T = N.size();

    sprintf(fn, "%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    set<pair<int,int>> s;
    fprintf(f, "%d\n", T);
    for (int i = 0; i < T; i ++) {
        int n = N[i], k;
        do {
            k = Rand() % n;
        } while (s.count(make_pair(n, k)));
        fprintf(f, "%d %d\n", n, k);
        s.insert(make_pair(n, k));
    }
    fclose(f);
}
void gen3() {
    int T = 1;
    int N = 1 << 16;
    vector<int> K;
    for (int i = 0; i < 4; i ++) {
        K.push_back(i);
        K.push_back(N - 1 - i);
        K.push_back(Rand() % N);
    }
    sort(K.begin(), K.end());
    for (int k: K) {
        sprintf(fn, "%d.in", ++ pid);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d\n", T);
        fprintf(f, "%d %d\n", N, k);
        fclose(f);
    }
}

int main() {
    Rand.seed(9120);
    gen1();
    gen2();
    gen3();
    return 0;
}