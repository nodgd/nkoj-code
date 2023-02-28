#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x102b);
int pid;
char fn[1000];

const int MAX_N = 50000 + 5;

int N;
int bw[MAX_N], bt[MAX_N];

void gen_write() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    assert(1 <= N && N <= 50000);
    if (1 <= pid && pid <= 2) assert(N <= 10);
    if (3 <= pid && pid <= 5) assert(N <= 20);
    if (21 <= pid && pid <= 22) assert(N <= 1000);
    fprintf(f, "%d\n", N);

    int cnt[10] = {};
    for (int i = 1; i <= N; i ++) {
        assert(1 <= bw[i] && bw[i] <= 2);
        assert(1 <= bt[i] && bt[i] <= 1000);
        if (6 <= pid && pid <= 7) assert(bt[i] == 2);
        if (8 <= pid && pid <= 10) assert(2 <= bt[i] && bt[i] <= 3);
        if (11 <= pid && pid <= 12) assert(bt[i] <= 10);
        fprintf(f, "%d %d\n", bw[i], bt[i]);
        cnt[bw[i]] ++;
    }
    if (pid == 13) assert(cnt[1] == 0);
    if (14 <= pid && pid <= 16) assert(cnt[1] <= 5);
    if (pid == 17) assert(cnt[2] == 0);
    if (18 <= pid && pid <= 20) assert(cnt[2] <= 5);
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}


void gen_1() {
    stringstream ss;
    ss << "6 2 100 1 95 2 90 2 85 2 10 2 10";
    ss >> N;
    for (int i = 1; i <= N; i ++) {
        ss >> bw[i] >> bt[i];
    }
    gen_write();
}
void gen_2() {
    stringstream ss;
    ss << "10 2 376 1 183 2 108 2 684 2 717 1 629 2 517 1 654 1 355 1 176";
    ss >> N;
    for (int i = 1; i <= N; i ++) {
        ss >> bw[i] >> bt[i];
    }
    gen_write();
}
void gen_3() {
    stringstream ss;
    ss << "17 2 804 1 667 2 215 1 563 2 807 1 862 2 877 2 45 2 356 1 335 1 395 1 213 1 151 2 444 1 966 1 214 2 148";
    ss >> N;
    for (int i = 1; i <= N; i ++) {
        ss >> bw[i] >> bt[i];
    }
    gen_write();
}
void gen_4() {
    stringstream ss;
    ss << "18 2 409 2 684 1 460 1 266 2 737 1 469 1 416 1 781 1 761 1 823 2 828 1 179 2 978 1 452 1 201 2 635 1 107 1 997";
    ss >> N;
    for (int i = 1; i <= N; i ++) {
        ss >> bw[i] >> bt[i];
    }
    gen_write();
}
void gen_one(int N_) {
    N = N_;
    int pid = ::pid + 1;
    int tl = 1, tr = 1000;
    if (6 <= pid && pid <= 7) tl = tr = 2;
    if (8 <= pid && pid <= 10) tl = 2, tr = 3;
    if (11 <= pid && pid <= 12) tr = 10;

    for (int i = 1; i <= N; i ++) {
        bw[i] = Rand() % 2 + 1;
        bt[i] = Rand() % (tr - tl + 1) + tl;
        if (13 <= pid && pid <= 16) bw[i] = 2;
        if (17 <= pid && pid <= 20) bw[i] = 1;
    }
    if (14 <= pid && pid <= 16) {
        int k = pid - 11;
        for (int i = 1, j; i <= k; i ++) {
            do {
                j = Rand() % N + 1;
            } while (bw[j] == 1);
            bw[j] = 1;
        }
    }
    if (18 <= pid && pid <= 20) {
        int k = pid - 15;
        for (int i = 1, j; i <= k; i ++) {
            do {
                j = Rand() % N + 1;
            } while (bw[j] == 2);
            bw[j] = 2;
        }
    }
    gen_write();
}

int main() {
    gen_1();
    gen_2();
    gen_3();
    gen_4();
    gen_one(20);

    gen_one(5e4);
    gen_one(5e4);
    gen_one(5e4);
    gen_one(5e4);
    gen_one(5e4);

    gen_one(5e4);
    gen_one(5e4);
    gen_one(5e4);
    gen_one(5e4);
    gen_one(5e4);

    gen_one(5e4);
    gen_one(5e4);
    gen_one(5e4);
    gen_one(5e4);
    gen_one(5e4);

    gen_one(1000);
    gen_one(1000);
    gen_one(5e4);
    gen_one(5e4);
    gen_one(5e4);
}