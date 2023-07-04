#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xcf1830c);
int pid;
char fn[1000];
FILE *fin;

const int MAX_N = 300000 + 5;

void gen_one_rand(int N) {
    // printf("gen_one_rand: N=%d\n", N);
    int K = Rand() % N + 1;
    fprintf(fin, "%d %d\n", N, K);
    if (N & 1) {
        for (int i = 1; i <= K; i ++) {
            int l = Rand() % N + 1;
            int r = Rand() % N + 1;
            if (l > r) swap(l, r);
            assert(1 <= l && l <= r && r <= N);
            fprintf(fin, "%d %d\n", l, r);
        }
    } else {
        for (int i = 1; i <= K; i ++) {
            int l, r;
            do {
                l = Rand() % N + 1;
                r = Rand() % N + 1;
            } while (l >= r || (r - l + 1) % 2);
            assert(1 <= l && l <= r && r <= N);
            fprintf(fin, "%d %d\n", l, r);
        }
    }
    // fprintf(fin, "\n");
    fflush(fin);
}
void gen_one_look(int N) {
    // printf("gen_one_look: N=%d\n", N);
    static int a[MAX_N], s[MAX_N];
    for (int i = 1, j = N, si = 0, sj = 0; i <= j; i ++, j --) {
        do {
            do {
                a[i] = (Rand() & 2) - 1;
            } while (si + a[i] < 0);
            do {
                a[j] = (Rand() & 2) - 1;
            } while (sj - a[j] < 0);
        } while (abs((si + a[i]) - (sj - a[j])) > j - i - 1);
        si += a[i];
        sj -= a[j];
    }
    s[0] = 0;
    for (int i = 1; i <= N; i ++) {
        // printf(a[i] == 1 ? "(" : ")");
        s[i] = s[i - 1] + a[i];
    }
    // printf("\n");
    assert(s[N] == 0);

    int K = N;
    if (Rand() & 1) K = Rand() % N + 1;
    vector<vector<int>> mp;
    static vector<int> lp[MAX_N];
    mp.push_back(vector<int>());
    mp[0].push_back(0);
    for (int i = 1; i <= N; i ++) {
        if (a[i] == 1) {
            mp.push_back(vector<int>());
        } else {
            mp.pop_back();
        }
        lp[i] = mp.back();
        mp.back().push_back(i);
    }
    
    vector<pair<int,int>> itv;
    for (int i = 1; i <= K; i ++) {
        int l, r;
        while (1) {
            r = Rand() % N + 1;
            int n = lp[r].size();
            if (!n) continue;
            // printf("r=%d, lp=", r);
            // for (int x: lp[r]) printf("%d,", x);
            // printf("\n");
            l = Rand() % n;
            l = lp[r][l] + 1;
            // printf("    l=%d\n", l);
            break;
        }
        itv.push_back(make_pair(l, r));
    }
    fprintf(fin, "%d %d\n", N, K);
    for (int i = 0; i < K; i ++) {
        int l = itv[i].first, r = itv[i].second;
        assert(1 <= l && l <= r && r <= N);
        fprintf(fin, "%d %d\n", l, r);
    }
    // fprintf(fin, "\n");
    fflush(fin);
}

void gen_one_block(int N) {
    // printf("gen_one_block: N=%d\n", N);
    int K = N;
    if (Rand() & 1) K = Rand() % N + 1;

    int Bs = 100, Bn = (N - 1) / Bs + 1;
    vector<pair<int,int>> itv;
    for (int i = 1; i <= K; i ++) {
        int l, r, j;
        do {
            j = Rand() % Bn;
            int L = j * Bs + 1;
            int R = min((j + 1) * Bs, N);
            l = Rand() % (R - L + 1) + L;
            r = Rand() % (R - L + 1) + L;
        } while (l >= r || (r - l + 1) % 2 || r % 2 != j % 2);
        itv.push_back(make_pair(l, r));
    }
    
    fprintf(fin, "%d %d\n", N, K);
    for (int i = 0; i < K; i ++) {
        int l = itv[i].first, r = itv[i].second;
        assert(1 <= l && l <= r && r <= N);
        fprintf(fin, "%d %d\n", l, r);
    }
    // fprintf(fin, "\n");
    fflush(fin);
}

void gen_small() {
    sprintf(fn, "data/%d.in", ++ pid);
    fin = fopen(fn, "w");

    int T1 = 0, T2 = 0, T3 = 0;
    T1 = 2000;
    T2 = 2000; 
    T3 = 2000;
    int T = T1 + T2 + T3;
    fprintf(fin, "%d\n", T);
    for (int tid = 1; tid <= T1; tid ++) {
        int ty = Rand() % 3, n;
        if (ty == 1) n = Rand() % 6 + 1 << 1;
        else if (ty == 2) n = (Rand() % 6 + 1 << 1) - 1;
        else n = Rand() % 50 + 1 << 1;
        gen_one_rand(n);
    }
    for (int tid = 1; tid <= T2; tid ++) {
        int n = Rand() % 50 + 1 << 1;
        gen_one_look(n);
    }
    for (int tid = 1; tid <= T3; tid ++) {
        int n = Rand() % 50 + 1 << 1;
        gen_one_block(n);
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}
void gen_big(int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    fin = fopen(fn, "w");
    fprintf(fin, "1\n");
    if (Ty == 0) gen_one_rand(3e5);
    else if (Ty == 1) gen_one_look(3e5);
    else gen_one_block(3e5);

    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_small();
    for (int i = 1; i <= 9; i ++) {
        gen_big((i - 1) / 3);
    }
    return 0;
}