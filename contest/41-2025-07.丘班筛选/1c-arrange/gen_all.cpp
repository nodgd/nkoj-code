#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x202507a);
int sid, pid;
char fn[1000];

const int MAX_N = 100000 + 5;

int a[MAX_N], b[MAX_N], c[MAX_N], f[MAX_N];

void gen_small(int l, int r) {
    int SN = sid == 1 ? 200 : sid == 2 ? 1000 : 1e6;
    vector<string> data;
    int S = 0;
    auto data_flush = [&] () {
        int T = data.size();
        if (!T) return;
        shuffle(data.begin(), data.end(), Rand);
        sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
        FILE *fin = fopen(fn, "w");
        fprintf(fin, "%d\n", T);
        for (int tid = 0; tid < T; tid ++) {
            fprintf(fin, "%s", data[tid].c_str());
        }
        fclose(fin);
        S = 0, data.clear();
    };
    for (int n = l; n <= r; n ++) {
        for (int i = 1; i <= n; i ++) b[i] = c[i] = i;
        do {
            do {
                if (S + n > SN) data_flush();
                S += n;
                string s = to_string(n) + "\n";
                for (int i = 1; i <= n; i ++) s += to_string(b[i]), s += i < n ? ' ' : '\n';
                for (int i = 1; i <= n; i ++) s += to_string(c[i]), s += i < n ? ' ' : '\n';
                data.push_back(s);
            } while (next_permutation(c + 1, c + 1 + n));
        } while (next_permutation(b + 1, b + 1 + n));
    }
    data_flush();
}
void gen_rand(int n, int pc) {
    int SN = sid == 1 ? 200 : sid == 2 ? 1000 : 1e6;
    int T = SN / n;
    for (int i = 1; i <= n; i ++) b[i] = c[i] = i;
    set<string> data;
    for (int i = 0; i < pc; i ++) {
        sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
        FILE *fin = fopen(fn, "w");
        fprintf(fin, "%d\n", T);
        for (int j = 1; j <= T; j ++) {
            while (1) {
                shuffle(b + 1, b + 1 + n, Rand);
                shuffle(c + 1, c + 1 + n, Rand);
                string s = to_string(n) + "\n";
                for (int i = 1; i <= n; i ++) s += to_string(b[i]), s += i < n ? ' ' : '\n';
                for (int i = 1; i <= n; i ++) s += to_string(c[i]), s += i < n ? ' ' : '\n';
                if (!data.count(s)) {
                    fprintf(fin, "%s", s.c_str());
                    data.insert(s);
                    break;
                }
            }
        }
        fclose(fin);
    }
}
void gen_small_2(int l, int r, string Ty) {
    int SN = sid == 1 ? 200 : sid == 2 ? 1000 : 1e6;
    vector<string> data;
    int S = 0;
    auto data_flush = [&] () {
        int T = data.size();
        if (!T) return;
        shuffle(data.begin(), data.end(), Rand);
        sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
        FILE *fin = fopen(fn, "w");
        fprintf(fin, "%d\n", T);
        for (int tid = 0; tid < T; tid ++) {
            fprintf(fin, "%s", data[tid].c_str());
        }
        fclose(fin);
        S = 0, data.clear();
    };
    for (int n = l; n <= r; n ++) {
        for (int i = 1; i <= n; i ++) b[i] = c[i] = i;
        do {
            if (S + n > SN) data_flush();
            S += n;
            string s, t;
            for (int i = 1; i <= n; i ++) s += to_string(b[i]), s += i < n ? ' ' : '\n';
            for (int i = 1; i <= n; i ++) t += to_string(c[i]), t += i < n ? ' ' : '\n';
            if (Ty == "b") {
                data.push_back(to_string(n) + "\n" + s + t);
            } else {
                data.push_back(to_string(n) + "\n" + t + s);
            }
        } while (next_permutation(c + 1, c + 1 + n));
    }
    data_flush();
}
void gen_rand_2(int n, string Ty) {
    int SN = sid == 1 ? 200 : sid == 2 ? 1000 : 1e6;
    int T = SN / n;
    for (int i = 1; i <= n; i ++) a[i] = b[i] = c[i] = i;
    set<string> data;

    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");
    fprintf(fin, "%d\n", T);
    for (int j = 1; j <= T; j ++) {
        while (1) {
            if (Ty == "b") {
                shuffle(c + 1, c + 1 + n, Rand);
            } else if (Ty == "c") {
                shuffle(b + 1, b + 1 + n, Rand);
            } else {
                shuffle(b + 1, b + 1 + n, Rand);
                shuffle(a + 1, a + 1 + n, Rand);
                for (int i = 1; i <= n; i ++) c[i] = a[b[a[i]]];
            }
            string s = to_string(n) + "\n";
            for (int i = 1; i <= n; i ++) s += to_string(b[i]), s += i < n ? ' ' : '\n';
            for (int i = 1; i <= n; i ++) s += to_string(c[i]), s += i < n ? ' ' : '\n';
            if (!data.count(s)) {
                fprintf(fin, "%s", s.c_str());
                data.insert(s);
                break;
            }
        }
    }
    fclose(fin);
}
void gen_rand_3(int n, int percent = 75) {
    int SN = sid == 1 ? 200 : sid == 2 ? 1000 : 1e6;
    int T = SN / n;
    for (int i = 1; i <= n; i ++) a[i] = b[i] = c[i] = i;

    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");
    fprintf(fin, "%d\n", T);
    for (int j = 1; j <= T; j ++) {
        shuffle(a + 1, a + 1 + n, Rand);
        shuffle(b + 1, b + 1 + n, Rand);
        for (int i = 1; i <= n; i ++) c[i] = a[b[a[i]]];
        if ((int)(Rand() % 100) < percent) {
            vector<int> p;
            int x = Rand() % n + 1, y = x;
            do {
                p.push_back(y), y = b[c[y]];
            } while (y != x);
            y = p[Rand() % (int)p.size()];
            swap(c[x], c[y]);
        }
        fprintf(fin, "%d\n", n);
        for (int i = 1; i <= n; i ++) {
            fprintf(fin, "%d%c", b[i], i < n ? ' ' : '\n');
        }
        for (int i = 1; i <= n; i ++) {
            fprintf(fin, "%d%c", c[i], i < n ? ' ' : '\n');
        }
    }
    fclose(fin);
}

int main() {
    printf("gen_all_in\n");
    sid = 1, pid = 0;
    gen_small(1, 4);
    gen_rand(5, 1);
    gen_rand(6, 1);
    gen_rand(8, 2);
    gen_rand(10, 3);

    sid = 2, pid = 0;
    gen_rand(12, 1);
    gen_rand(15, 1);
    gen_rand(17, 2);
    gen_rand(20, 3);

    sid = 3, pid = 0;
    gen_small_2(1, 9, "b");
    gen_rand_2(10, "b");
    gen_rand_2(1e3, "b");
    gen_rand_2(1e5, "b");

    sid = 4, pid = 0;
    gen_small_2(1, 9, "c");
    gen_rand_2(10, "c");
    gen_rand_2(1e3, "c");
    gen_rand_2(1e5, "c");

    sid = 5, pid = 0;
    gen_rand_2(10, "ok");
    gen_rand_2(1e3, "ok");
    gen_rand_2(1e5, "ok");

    sid = 6, pid = 0;
    gen_rand_3(10);
    gen_rand_3(50);
    gen_rand_3(1e3);
    gen_rand_3(1e3, 15);
    gen_rand_3(1e5);
    gen_rand_3(1e5, 15);

    auto solve = [] (int N) {
        int t = 0;
        for (int i = 1; i <= N; i ++) a[i] = f[i] = 0;
        for (int i = 1, j, k; i <= N; i ++) {
            if (a[i]) continue;
            for (j = i, k = 1; (a[j] = 1, j = b[c[j]]) != i; k ++);
            if (k & 1) continue;
            f[k] ^= 2, t += f[k] - 1;
        }
        return !t;
    };
    for (int s = 6; s >= 1; s --) {
        int MX = s == 1 ? 10 : s == 2 ? 20 : 1e5;
        int SN = s == 1 ? 200 : s == 2 ? 1000 : 1e6;
        for (int p = 1; p < 100; p ++) {
            sprintf(fn, "data/%d-%02d.in", s, p);
            FILE *fin = fopen(fn, "r");
            if (!fin) continue;
            printf("%s ", fn);

            int T, n, sn = 0;
            assert(fscanf(fin, "%d", &T) == 1);
            for (int tid = 1; tid <= T; tid ++) {
                assert(fscanf(fin, "%d", &n) == 1);
                assert(1 <= n && n <= MX);
                sn += n;
                for (int i = 1; i <= n; i ++) {
                    assert(fscanf(fin, "%d", &b[i]) == 1);
                    assert(1 <= b[i] && b[i] <= n && !f[b[i]]);
                    f[b[i]] = 1;
                    if (s == 3) assert(b[i] == i);
                }
                for (int i = 1; i <= n; i ++) {
                    assert(fscanf(fin, "%d", &c[i]) == 1);
                    assert(1 <= c[i] && c[i] <= n && f[c[i]]);
                    f[c[i]] = 0;
                    if (s == 4) assert(c[i] == i);
                }
                if (s == 5) assert(solve(n));
            }
            assert(sn <= SN);
            assert(fscanf(fin, "%*s") == -1);
            fclose(fin);

            printf("validator-ok ");
            sprintf(fn, "my-1.exe < data/%d-%02d.in > data/%d-%02d.out", s, p, s, p);
            system(fn);
            sprintf(fn, "spj_lemon_v2.exe data/%d-%02d.in data/%d-%02d.out xxx 10 spj_sco.out spj_rep.out", s, p, s, p);
            system(fn);
            system("cat spj_rep.out");
        }
    }
    return 0;
}