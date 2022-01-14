#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;
int sid, pid;
char fn[100];
FILE *f;
int t_limit, n_limit, sn_limit;

int psn;
vector<vector<int>> pa;

const int MAX_N = 15000 + 5;
int N, a[MAX_N];

void open_file() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    f = fopen(fn, "w");
}
void close_file() {
    fclose(f);
    f = NULL;
}

void write_all() {
    if (pa.size() == 0) return;
    open_file();
    fprintf(f, "%d\n", (int)pa.size());
    for (auto &v: pa) {
        int n = v.size();
        fprintf(f, "%d\n", n);
        for (int i = 0; i < n; i ++) {
            fprintf(f, "%d%c", v[i], i + 1 < n ? ' ' : '\n');
        }
    }
    close_file();
    psn = 0;
    pa.clear();
}
void push_one_case() {
    if (psn + N > sn_limit || (int)pa.size() + 1 > t_limit) write_all();
    psn += N;
    pa.push_back(vector<int>(a + 1, a + 1 + N));
}


void gen_one() {
    for (int i = 1; i <= N; i ++) a[i] = i;
    shuffle(a + 1, a + 1 + N, Rand);
    push_one_case();
}

void gen_sub_1() {
    sid = 1, pid = 0;
    t_limit = 10;
    n_limit = 12;
    sn_limit = 15000;
    for (int i = 1; i <= 50; i ++) {
        N = Rand() % n_limit + 1;
        gen_one();
    }
    write_all();
    printf("sub1 ok\n");
}
void gen_sub_2() {
    sid = 2, pid = 0;
    t_limit = 10;
    n_limit = 20;
    sn_limit = 15000;
    for (int i = 1; i <= 50; i ++) {
        N = Rand() % n_limit + 1;
        gen_one();
    }
    write_all();
    printf("sub2 ok\n");
}
void gen_sub_3() {
    sid = 3, pid = 0;
    t_limit = 10;
    n_limit = 32;
    sn_limit = 15000;
    for (int i = 1; i <= 100; i ++) {
        N = Rand() % n_limit + 1;
        gen_one();
    }
    write_all();
    printf("sub3 ok\n");
}
void gen_sub_4() {
    sid = 4, pid = 0;
    t_limit = 15000;
    n_limit = 1000;
    sn_limit = 1000;
    for (int i = 1; i <= 30; i ++) {
        N = Rand() % n_limit + 1;
        gen_one();
        N = sn_limit - N;
        gen_one();
    }
    N = n_limit;
    gen_one();
    gen_one();
    gen_one();
    write_all();
    for (N = 1; N <= 5; N ++) {
        for (int i = 1; i <= sn_limit / N; i ++) {
            gen_one();
        }
        write_all();
    }
    printf("sub4 ok\n");
}
void gen_sub_5() {
    sid = 5, pid = 0;
    t_limit = 15000;
    n_limit = 15000;
    sn_limit = 15000;
    for (int i = 1; i <= 30; i ++) {
        N = Rand() % n_limit + 1;
        gen_one();
        N = sn_limit - N;
        gen_one();
    }
    N = n_limit;
    gen_one();
    gen_one();
    gen_one();
    write_all();
    for (N = 1; N <= n_limit / 40; N *= 2) {
        for (int i = 1; i <= sn_limit / N; i ++) {
            gen_one();
        }
        write_all();
    }
    printf("sub5 ok\n");
}



int main() {
    Rand.seed(0x909c909c);

    gen_sub_1();
    gen_sub_2();
    gen_sub_3();
    gen_sub_4();
    gen_sub_5();
    
    return 0;
}