#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;
int sid, pid;
char fn[100];
FILE *f;
void open_file() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    f = fopen(fn, "w");
}
void close_file() {
    fclose(f);
    f = NULL;
}


vector<string> fs;
int fsl;
int n_limit, sl_limit, t_limit;

const int MAX_N = 1000000 + 5;
int T, N, SN, Z;
char s[MAX_N];


void write_all() {
    if (fs.size() == 0) return;
    open_file();
    fprintf(f, "%d\n", (int)fs.size());
    for (string &s: fs) {
        fprintf(f, "%s\n", s.c_str());
    }
    close_file();
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.ans", sid, pid, sid, pid);
    system(fn);

    fs.clear();
    fsl = 0;
}
void push_one_case() {
    string str = s + 1;
    if (fsl + (int)str.size() > sl_limit || (int)fs.size() + 1 > t_limit) write_all();
    fs.push_back(str);
    fsl += (int)str.size();
}

void gen_random(int Z_) {
    Z = Z_;
    for (int i = 1; i <= N; i ++) {
        s[i] = Rand() % Z + 'a';
    }
    s[N + 1] = 0;
    push_one_case();
}
void gen_binary(int N_, int ty) {
    N = N_;
    Z = 0;
    s[1] = 'a';
    for (int i = 2, j = 1; i <= N; i ++) {
        s[i] = s[i - j];
        if (i == j << 1) {
            s[i] ++;
            j <<= 1;
        }
        Z = max(Z, (int)(s[i] - 'a'));
    }
    s[N + 1] = 0;

    static char f[128];
    for (int i = 0; i < 26; i ++) {
        f[i] = i;
    }
    if (ty == 0) {
    } else if (ty == 1) {
        reverse(f, f + 26);
    } else if (ty == 2) {
        shuffle(f, f + 26, Rand);
    }
    for (int i = 1; i <= N; i ++) {
        s[i] = f[s[i] - 'a'] + 'a';
    }
    push_one_case();
}
void gen_all_ab(int k) {
    // printf("gen_all_ab N=%d, k=%d\n", N, k);
    for (int i = 1; i <= N; i ++) {
        s[i] = 'a';
    }
    for (int i = 1, j; i <= k; i ++) {
        do j = Rand() % N + 1;
        while (s[j] == 'b');
        s[j] = 'b';
    }
    s[N + 1] = 0;
    push_one_case();
}

void gen_sub_1() {
    sid = 1, pid = 0;
    printf("sid=%d, pid=%d\n", sid, pid);
    t_limit = 10;
    n_limit = 10;
    sl_limit = 1e5;

    N = n_limit;
    gen_random(1);
    gen_random(2);
    gen_random(3);
    gen_random(5);
    gen_random(10);
    gen_random(26);
    for (int i = 1; i <= 10; i ++) {
        gen_binary(i, 0);
        gen_binary(i, 1);
        gen_binary(i, 2);
        gen_random(2);
        gen_random(26);
    }
    
    write_all();
}
void gen_sub_2() {
    sid = 2, pid = 0;
    printf("sid=%d, pid=%d\n", sid, pid);
    t_limit = 10;
    n_limit = 18;
    sl_limit = 1e5;

    N = n_limit;
    gen_random(1);
    gen_random(2);
    gen_random(3);
    gen_random(5);
    gen_random(10);
    gen_random(26);
    for (int i = 11; i <= 18; i ++) {
        gen_binary(i, 0);
        gen_binary(i, 1);
        gen_binary(i, 2);
        gen_random(2);
        gen_random(26);
    }
    
    write_all();
}
void gen_sub_3() {
    sid = 3, pid = 0;
    printf("sid=%d, pid=%d\n", sid, pid);
    t_limit = 10;
    n_limit = 1000;
    sl_limit = 1e5;

    N = n_limit;
    gen_random(2);
    gen_random(2);
    gen_random(2);
    gen_random(2);
    for (N = n_limit; N > n_limit * 0.1; N *= 0.81) {
        gen_all_ab(0);
        gen_all_ab(1);
        gen_all_ab(2);
        gen_all_ab(3);
        gen_all_ab(N * 0.2);
        gen_all_ab(N * 0.4);
        gen_all_ab(N * 0.6);
        gen_all_ab(N * 0.8);
        gen_all_ab(N - 3);
        gen_all_ab(N - 2);
        gen_all_ab(N - 1);
        gen_all_ab(N - 0);
    }
    
    write_all();
}
void gen_sub_4() {
    sid = 4, pid = 0;
    printf("sid=%d, pid=%d\n", sid, pid);
    t_limit = 1e5;
    n_limit = 1e5;
    sl_limit = 1e5;

    N = n_limit;
    gen_random(2);
    gen_random(2);
    gen_random(2);
    gen_random(2);
    for (N = n_limit; N > n_limit * 0.1; N *= 0.81) {
        gen_all_ab(0);
        gen_all_ab(1);
        gen_all_ab(2);
        gen_all_ab(3);
        gen_all_ab(N * 0.2);
        gen_all_ab(N * 0.4);
        gen_all_ab(N * 0.6);
        gen_all_ab(N * 0.8);
        gen_all_ab(N - 3);
        gen_all_ab(N - 2);
        gen_all_ab(N - 1);
        gen_all_ab(N - 0);
    }
    write_all();
    for (N = 1; N <= 4; N ++) {
        for (int i = 1; i <= t_limit / N; i ++) {
            gen_random(2);
        }
        write_all();
    }
    
    write_all();
}
void gen_sub_5() {
    sid = 5, pid = 0;
    printf("sid=%d, pid=%d\n", sid, pid);
    t_limit = 1e5;
    n_limit = 1e5;
    sl_limit = 1e5;

    for (N = n_limit; N > n_limit * 0.1; N *= 0.81) {
        gen_random(1);
        gen_random(2);
        gen_random(3);
        gen_random(5);
        gen_random(10);
        gen_random(26);
        gen_binary(N, 0);
        gen_binary(N, 1);
        gen_binary(N, 2);
    }
    
    write_all();
}


int main() {
    Rand.seed(0x909a909a);

    gen_sub_1();
    gen_sub_2();
    gen_sub_3();
    gen_sub_4();
    gen_sub_5();

    return 0;
}