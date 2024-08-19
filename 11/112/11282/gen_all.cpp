#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11282);
int sid, pid;
char fn[1000];

const int MAX_N = 100000 + 5;

// 先造一坨毛毛虫“|”，再填括号，所以只会出现1层的串
void gen_one_1(int N_) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    int N = N_;
    int M = N - 2;
    if (sid == 3) M = 0;

    static char a[MAX_N];
    static pair<int,int> e[MAX_N];
    for (int i = 2, j; i <= N; i ++) {
        if (i <= N / 2) {
            j = i - 1 - Rand() % 5;
            j = max(j, 1);
        } else {
            j = (i - 1) % (N / 2) + 1;
        }
        if (sid == 2) j = i - 1;
        e[i - 1] = make_pair(j, i);
    }
    for (int i = 1; i <= N; i ++) {
        a[i] = i <= N / 2 ? '|' : "{}"[Rand() % 2];
    }

    static int p[MAX_N], pp[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    if (sid != 2) {
        shuffle(p + 1, p + 1 + N, Rand);
        shuffle(e + 1, e + N, Rand);
    }
    for (int i = 1; i <= N; i ++) pp[p[i]] = i;
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%c", a[pp[i]]);
    }
    for (int i = 1; i < N; i ++) {
        int x = e[i].first, y = e[i].second;
        if (sid != 2 && Rand() % 2) swap(x, y);
        fprintf(f, "%d %d\n", p[x], p[y]);
    }
    
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    systme(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one_1(100);
    gen_one_1(4601);
    gen_one_2(4601);

    sid = 2, pid = 0;
    gen_one_3(1e5);

    sid = 3, pid = 0;
    gen_one_1(1e5, 0);


}