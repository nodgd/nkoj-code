#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;
int sid, pid;
char fn[100];
FILE *f;
int t_limit, n_limit, sn_limit;
vector<string> fpa, fpb;
vector<int> fk;
int fsn;

const int MAX_N = 2000 + 5;
int T, N, K;
char a[MAX_N], b[MAX_N];

void open_file() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    f = fopen(fn, "w");
}
void close_file() {
    fclose(f);
    f = NULL;
}
void write_all() {
    open_file();
    int t = fk.size();
    assert(t == (int)fpa.size());
    assert(t == (int)fpb.size());
    fprintf(f, "%d\n", (int)fk.size());
    for (int i = 0; i < t; i ++) {
        fprintf(f, "%d %d\n", (int)fpa[i].size(), (int)fk[i]);
        fprintf(f, "%s\n", fpa[i].c_str());
        fprintf(f, "%s\n", fpb[i].c_str());
    }
    close_file();

    fpa.clear();
    fpb.clear();
    fk.clear();
    fsn = 0;
}
void push_one_case() {
    if (fsn + N > sn_limit || (int)fk.size() + 1 > t_limit) write_all();
    fpa.push_back(a + 1);
    fpb.push_back(b + 1);
    fk.push_back(K);
    fsn += N;
}


void gen_all_01(int a_, int b_) {
    for (int i = 1; i <= N; i ++) {
        a[i] = a_ + '0';
        b[i] = b_ + '0';
    }
    a[N + 1] = b[N + 1] = 0;
    push_one_case();
}
void gen_random_all() {
    for (int i = 1; i <= N; i ++) {
        a[i] = '0' + Rand() % 2;
        b[i] = '0' + Rand() % 2;
    }
    a[N + 1] = b[N + 1] = 0;
    push_one_case();
}
void gen_random_cnt() {
    for (int i = 1; i <= N; i ++) {
        a[i] = b[i] = '0';
    }
    a[N + 1] = b[N + 1] = 0;
    for (int i = 1, j; i <= N; i ++) {
        if (Rand() % 2) continue;
        a[i] = '1';
        do j = Rand() % N + 1;
        while (b[j] == '1');
        b[j] = '1';
    }
    push_one_case();
}
void gen_random_opt() {
    int c = Rand() % (N - K + 1) + K;
    for (int i = 1; i <= N; i ++) {
        a[i] = '0';
    }
    for (int i = 1, j; i <= c; i ++) {
        do j = Rand() % N + 1;
        while (a[j] == '1');
        a[j] = '1';
    }
    for (int i = 1; i <= N; i ++) {
        b[i] = a[i];
    }

    static int sb[MAX_N];
    for (int k = 1; k <= N * 2; k ++) {
        sb[0] = 0;
        for (int i = 1; i <= N; i ++) {
            sb[i] = sb[i - 1] + (b[i] == '1');
        }
        int l, r, p, q;
        do {
            p = lower_bound(sb, sb + N + 1, K) - sb;
            q = upper_bound(sb, sb + N + 1, c) - sb;
            r = Rand() % max(1, q - p) + p;
            p = lower_bound(sb, sb + N + 1, sb[r] - K) - sb;
            q = upper_bound(sb, sb + N + 1, sb[r] - K) - sb;
            l = Rand() % max(1, q - p) + p;
            l += l < N;
        } while (l > r);
        reverse(b + l, b + r + 1);
    }
    a[N + 1] = b[N + 1] = 0;
    push_one_case();
}
void gen_same() {
    int c = Rand() % (N + 1);
    for (int i = 1; i <= N; i ++) {
        a[i] = '0';
    }
    for (int i = 1, j; i <= c; i ++) {
        do j = Rand() % N + 1;
        while (a[j] == '1');
        a[j] = '1';
    }
    for (int i = 1; i <= N; i ++) {
        b[i] = a[i];
    }
    a[N + 1] = b[N + 1] = 0;
    push_one_case();
}
void gen_sort_ab(int ca, int cb) {
    for (int i = 1; i <= N; i ++) {
        a[i] = '0' + (i >= N - ca + 1);
        b[i] = '0' + (i <= cb);
    }
    a[N + 1] = b[N + 1] = 0;
    push_one_case();
}
void gen_sort_a(int ca, int cb) {
    for (int i = 1; i <= N; i ++) {
        a[i] = '0' + (i >= N - ca + 1);
        b[i] = '0' + (i <= cb);
    }
    shuffle(b + 1, b + 1 + N, Rand);
    a[N + 1] = b[N + 1] = 0;
    push_one_case();
}
void gen_k_c(int n, int ty) {
    if (n == 0) {
        n = Rand() % N + 1;
    }
    for (int i = 1; i <= N; i ++) {
        a[i] = b[i] = '0';
    }
    int al = Rand() % (N - n + 1);
    int bl = Rand() % (N - n + 1);
    for (int i = 1; i <= n; i ++) {
        if (Rand() % 2 || i == 1 || i == n) {
            a[al + i] = '1';
            b[bl + i] = '1';
        }
    }
    if (ty == 0) {
    } else if (ty == 1) {
        reverse(b + bl + 1, b + bl + n + 1);
    } else if (ty == 2) {
        shuffle(b + bl + 1, b + bl + n + 1, Rand);
    }
    push_one_case();
}


void gen_sub_1() {
    sid = 1, pid = 0;
    t_limit = 10;
    n_limit = 18;
    sn_limit = 2000;

    for (int i = 1; i <= 4; i ++) {
        for (int k = 0; k <= i; k ++) {
            N = i;
            K = k;
            gen_all_01(0, 0);
            gen_all_01(0, 1);
            gen_all_01(1, 0);
            gen_all_01(1, 1);
        }
    }
    N = 18;
    for (int i = 0; i <= N; i ++) {
        K = i;
        gen_random_all();
        gen_random_cnt();
        gen_random_opt();
        gen_same();
        gen_random_all();
        gen_random_cnt();
        gen_random_opt();
        gen_same();
        if (i == 4) i += 10;
    }
    N = 18;
    gen_k_c(N / 2, 0);
    gen_k_c(N / 2, 1);
    gen_k_c(N / 2, 2);
    gen_k_c(N, 0);
    gen_k_c(N, 1);
    gen_k_c(N, 2);
    gen_k_c(0, 0);
    gen_k_c(0, 1);
    gen_k_c(0, 2);
    write_all();
}
void gen_sub_2() {
    sid = 2, pid = 0;
    t_limit = 2000;
    n_limit = 2000;
    sn_limit = 2000;

    K = 1;
    for (int i = 1; i <= 5; i ++) {
        N = i;
        gen_all_01(0, 0);
        gen_all_01(0, 1);
        gen_all_01(1, 0);
        gen_all_01(1, 1);
        gen_random_all();
        gen_random_cnt();
        gen_random_opt();
        gen_same();
        gen_random_all();
        gen_random_cnt();
        gen_random_opt();
        gen_same();
    }
    for (int i = n_limit; i > n_limit * 0.1; i *= 0.79) {
        N = i;
        gen_random_all();
        gen_random_cnt();
        gen_random_opt();
        gen_same();
        gen_random_all();
        gen_random_cnt();
        gen_random_opt();
        gen_same();
    }
    write_all();
}
void gen_sub_3() {
    sid = 3, pid = 0;
    t_limit = 2000;
    n_limit = 2000;
    sn_limit = 2000;

    for (N = n_limit; N > n_limit * 0.1; N *= 0.39) {
        vector<int> c;
        for (int i = 0; i <= 3; i ++) c.push_back(i);
        for (int i = 0; i <= 3; i ++) c.push_back(N * (i * 2 + 2) / 10);
        for (int i = 0; i <= 3; i ++) c.push_back(N - 3 + i);
        for (int ci: c) {
            K = Rand() % N + 1;
            gen_sort_ab(ci, ci);
        }
        for (int i = 0; i < 4; i ++) {
            shuffle(c.begin(), c.end(), Rand);
            K = Rand() % N + 1;
            gen_sort_ab(c.front(), c.back());
        }
    }
    write_all();
}
void gen_sub_4() {
    sid = 4, pid = 0;
    t_limit = 2000;
    n_limit = 2000;
    sn_limit = 2000;

    for (N = n_limit; N > n_limit * 0.1; N *= 0.39) {
        vector<int> c;
        for (int i = 0; i <= 3; i ++) c.push_back(i);
        for (int i = 0; i <= 3; i ++) c.push_back(N * (i * 2 + 2) / 10);
        for (int i = 0; i <= 3; i ++) c.push_back(N - 3 + i);
        for (int ci: c) {
            K = Rand() % N + 1;
            gen_sort_a(ci, ci);
        }
        for (int i = 0; i < 4; i ++) {
            shuffle(c.begin(), c.end(), Rand);
            K = Rand() % N + 1;
            gen_sort_a(c.front(), c.back());
        }
    }
    write_all();
}
void gen_sub_5() {
    sid = 5, pid = 0;
    t_limit = 2000;
    n_limit = 2000;
    sn_limit = 2000;

    N = n_limit;
    gen_k_c(N / 2, 0);
    gen_k_c(N / 2, 1);
    gen_k_c(N / 2, 2);
    gen_k_c(N, 0);
    gen_k_c(N, 1);
    gen_k_c(N, 2);
    gen_k_c(0, 0);
    gen_k_c(0, 1);
    gen_k_c(0, 2);
    for (N = n_limit; N > n_limit * 0.1; N *= 0.39) {
        for (int k = 1; k <= 4; k ++) {
            K = Rand() % N + 1;
            gen_random_all();
            gen_random_cnt();
            gen_random_opt();
            gen_same();
        }
    }
    write_all();
    for (N = 1; N <= 5; N ++) {
        for (int i = 1; i <= sn_limit / N; i ++) {
            K = Rand() % (N + 1);
            gen_random_all();
        }
        write_all();
    }
}


int main() {
    Rand.seed(0x909b909b);

    gen_sub_1();
    printf("sub1: ok\n");
    
    gen_sub_2();
    printf("sub2: ok\n");

    gen_sub_3();
    printf("sub3: ok\n");
    
    gen_sub_4();
    printf("sub4: ok\n");
    
    gen_sub_5();
    printf("sub5: ok\n");

    return 0;
}