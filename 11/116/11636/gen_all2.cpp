#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11636 + 233);
int sid, pid;
char fn[1000];

const int MAX_N = 500000 + 5;

void gen_one(int N, int H = 0, string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static int a[MAX_N], h[MAX_N], s[MAX_N], st;
    if (H == 0) H = sqrt(N), H = max(H, 4);
    if (Ty == "sub4") H = 2;

    for (int i = 1; i <= N; i ++) a[i] = 0;
    if (Ty == "sub3") {
        for (int i = 1; i <= N; i ++) h[i] = i;
        shuffle(h + 1, h + 1 + N, Rand);
    } else {
        for (int i = 1; i <= N; i ++) {
            h[i] = Rand() % H + 1;
            if (H == 10 && Rand() % 5) h[i] = 3 - i % 2;
        }
    }
    if (pid % 2 == 0) {
        for (int i = 1; i <= 5; i ++) {
            int l, r;
            do {
                l = Rand() % N + 1;
                r = Rand() % N + 1;
            } while (l > r || r - l > max(1, N / 3));
            sort(h + l, h + r + 1);
            if (Rand() & 1) reverse(h + l, h + r + 1);
        }
    }

    h[0] = h[N + 1] = 1e9;
    s[st = 0] = 0;
    for (int i = 1; i <= N; i ++) {
        int la = -1;
        for (; st && h[s[st]] <= h[i]; st --) la = s[st];
        if (h[la] == h[i]) {
            a[i] += st + 1;
            a[i] += i - la - 1;
        } else {
            a[i] += st;
            a[i] += i - s[st] - 1;
        }
        s[++ st] = i;
    }
    s[st = 0] = N + 1;
    for (int i = N; i >= 1; i --) {
        int la = -1;
        for (; st && h[s[st]] <= h[i]; st --) la = s[st];
        if (h[la] == h[i]) {
            a[i] += st + 1;
            a[i] += la - i - 1;
        } else {
            a[i] += st;
            a[i] += s[st] - i - 1;
        }
        s[++ st] = i;
    }

    sprintf(fn, "data/%d-%02d.ans", sid, pid);
    FILE *fans = fopen(fn, "w");
    for (int i = 1; i <= N; i ++) {
        fprintf(fans, "%d%c", h[i], i < N ? ' ' : '\n');
    }
    if (sid == 3 || sid == 4) {
        sort(h + 1, h + 1 + N);
        if (sid == 3) {
            for (int i = 1; i <= N; i ++) {
                assert(h[i] == i);
            }
        } else {
            assert(h[1] >= 1);
            assert(h[N] <= 2);
        }
    }

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(2);
    gen_one(3);
    gen_one(6);
    gen_one(8);

    sid = 2, pid = 0;
    gen_one(12, 5);
    gen_one(13, 5);
    gen_one(15, 5);
    gen_one(15, 5);

    sid = 3, pid = 0;
    gen_one(5e5, 0, "sub3");
    gen_one(5e5, 0, "sub3");
    gen_one(5e5, 0, "sub3");

    sid = 4, pid = 0;
    gen_one(5e5, 2, "sub4");
    gen_one(5e5, 2, "sub4");
    gen_one(5e5, 2, "sub4");

    sid = 5, pid = 0;
    gen_one(100, 2);
    gen_one(100, 10);
    gen_one(100, 100);

    sid = 6, pid = 0;
    gen_one(2000, 2);
    gen_one(2000, 10);
    gen_one(2000, 100);
    gen_one(2000, 0, "sub3");

    sid = 7, pid = 0;
    gen_one(5e5, 2);
    gen_one(5e5, 10);
    gen_one(5e5, 100);
    gen_one(5e5, 1000);
    return 0;
}