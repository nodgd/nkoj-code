#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x104a);
char fn[1000];

const int MAX_N = 50 + 5;

set<vector<int>> ds;
vector<vector<int>> dt[10];

void gen_rand(int N) {
    vector<int> a(N, 0);
    for (int i = 1; i <= N; i ++) {
        a[i - 1] = i;
    }
    do {
        shuffle(a.begin(), a.end(), Rand);
    } while (ds.count(a));
    int sid = N <= 20 ? 1 : N <= 32 ? 2 : 4;
    dt[sid].push_back(a);
}
void gen_sub3() {
    for (int pid = 1; pid <= 10; pid ++) {
        int N = 50 - (10 - pid) * 5;
        if (pid < 10) N -= Rand() % 3;
        vector<int> a(N, 0);
        for (int i = 0; i < N; ) {
            int k = Rand() % 2 + 1;
            k = min(k, N - i);
            if (k == 1) {
                a[i] = i + 1;
            } else {
                a[i] = i + 2;
                a[i + 1] = i + 1;
            }
            i += k;
        }
        dt[3].push_back(a);
    }
}

void write_all() {
    system("rm data/*");
    for (int sid = 1; sid <= 4; sid ++) {
        int pid = 0, N;
        for (auto a: dt[sid]) {
            sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
            FILE *f = fopen(fn, "w");
            N = a.size();
            fprintf(stderr, "sid=%d, pid=%d, N=%d\n", sid, pid, N);
            fprintf(f, "%d\n", N);
            for (int i = 1; i <= N; i ++) {
                fprintf(f, "%d%c", a[i - 1], i < N ? ' ' : '\n');
            }
            fclose(f);

            sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
            system(fn);
        }
    }
}


int main() {
    gen_rand(1);
    for (int i = 1; i <= 2; i ++) gen_rand(2);
    for (int i = 1; i <= 6; i ++) gen_rand(3);
    for (int i = 1; i <= 5; i ++) gen_rand(4);
    for (int i = 1; i <= 5; i ++) gen_rand(5);
    for (int i = 1; i <= 5; i ++) gen_rand(6);
    for (int i = 1; i <= 5; i ++) gen_rand(15);
    for (int i = 1; i <= 5; i ++) gen_rand(20);
    for (int i = 1; i <= 5; i ++) gen_rand(25);
    for (int i = 1; i <= 5; i ++) gen_rand(30);
    for (int i = 1; i <= 5; i ++) gen_rand(31);
    for (int i = 1; i <= 5; i ++) gen_rand(32);
    for (int i = 1; i <= 5; i ++) gen_rand(40);
    for (int i = 1; i <= 5; i ++) gen_rand(45);
    for (int i = 1; i <= 5; i ++) gen_rand(50);
    gen_sub3();

    write_all();
    return 0;
}