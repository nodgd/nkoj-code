#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x122b);
int sid, pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");
    fprintf(stderr, "%s\n", fn);

    int A = 1e9;
    static int a[MAX_N], b[MAX_N], f[MAX_N], p[MAX_N];
    static vector<int> son[MAX_N];
    for (int i = 2; i <= N; i ++) {
        if (Ty[1] == '1') f[i] = i - 1;
        else if (Ty[1] == '2') f[i] = i >> 1;
        else if (Ty[1] == '3') f[i] = i - 1 - i % 2;
        else if (Ty[1] == '4') f[i] = min(i - 1, i - (i - 1) % 200);
        else if (Ty[1] == '5') f[i] = i - 1 - Rand() % 5, f[i] = max(f[i], 1);
        else if (Ty[1] == '6') f[i] = Rand() % 200 ? i - 1 : 1;
        else if (Ty[1] == '7') f[i] = Rand() % (i - 1) + 1;
        else fprintf(stderr, "Ty[1] error"), exit(0);
    }
    for (int i = 1; i <= N; i ++) son[i].clear();
    for (int i = 2; i <= N; i ++) {
        assert(1 <= f[i] && f[i] < i);
        son[f[i]].push_back(i);
    }

    priority_queue<pair<int,int>> pq;
    pq.push(make_pair(1, 1));
    for (int i = 1; i <= N; i ++) {
        int x = pq.top().second;
        pq.pop();
        p[i] = x;
        for (int y: son[x]) {
            int t = Rand() >> 1;
            pq.push(make_pair(t, y));
        }
    }

    if (Ty[0] == 'A' || Ty[0] == 'a') {
        for (int i = 1; i <= N; i ++) b[i] = Rand() % A + 1;
        sort(b + 1, b + 1 + N);
        if (Ty[0] == 'A') reverse(b + 1, b + 1 + N);
        for (int i = 1; i <= N; i ++) a[p[i]] = b[i];
    } else if (Ty[0] == 'B') {
        for (int i = 1; i <= N; i ++) {
            do a[i] = Rand() >> 1;
            while (a[i] < 1 || a[i] > A);
        }
    } else if (Ty[0] == 'C') {
        for (int i = 1; i <= N; i ++) {
            b[i] = b[f[i]] + 1;
            if (b[i] & 1) {
                do a[i] = Rand() % A + 1;
                while (a[i] < a[f[i]]);
            } else {
                do a[i] = Rand() % A + 1;
                while (a[i] > a[f[i]]);
            }
        }
    } else if (Ty[0] == 'D' || Ty[0] == 'd') {
        int A1 = A, A2 = A / N * 5;
        if (Ty[0] == 'd') swap(A1, A2);
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % (son[i].size() ? A1 : A2) + 1;
        }
    } else {
        fprintf(stderr, "Ty[0] error");
        exit(0);
    }

    fprintf(fin, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(fin, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) p[i] = i;
    shuffle(p + 2, p + N + 1, Rand);
    for (int i = 2; i <= N; i ++) {
        fprintf(fin, "%d %d\n", p[i], f[p[i]]);
    }

    
    fclose(fin);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(20, "B1");
    gen_one(20, "B3");
    gen_one(20, "B5");
    gen_one(20, "B7");
    gen_one(20, "A7");
    gen_one(20, "a7");
    gen_one(20, "C7");
    gen_one(20, "C3");
    gen_one(20, "D7");
    gen_one(20, "d7");

    sid = 2, pid = 0;
    gen_one(1000, "B1");
    gen_one(1000, "B2");
    gen_one(1000, "B3");
    gen_one(1000, "B3");
    gen_one(1000, "B5");
    gen_one(1000, "B6");
    gen_one(1000, "B7");
    gen_one(1000, "A2");
    gen_one(1000, "a2");
    gen_one(1000, "A7");
    gen_one(1000, "a7");
    gen_one(1000, "C3");
    gen_one(1000, "C6");
    gen_one(1000, "C7");
    gen_one(1000, "D3");
    gen_one(1000, "d5");
    gen_one(1000, "D7");
    gen_one(1000, "d7");

    sid = 3, pid = 0;
    gen_one(200000, "A1");
    gen_one(200000, "A2");
    gen_one(200000, "A3");
    gen_one(200000, "A3");
    gen_one(200000, "A5");
    gen_one(200000, "A6");
    gen_one(200000, "A7");

    sid = 4, pid = 0;
    gen_one(200000, "B1");
    gen_one(200000, "B2");
    gen_one(200000, "B3");
    gen_one(200000, "B3");
    gen_one(200000, "B5");
    gen_one(200000, "B6");
    gen_one(200000, "B7");

    sid = 5, pid = 0;
    gen_one(200000, "B1");
    gen_one(200000, "B2");
    gen_one(200000, "B3");
    gen_one(200000, "B3");
    gen_one(200000, "B5");
    gen_one(200000, "B6");
    gen_one(200000, "B7");
    gen_one(200000, "A2");
    gen_one(200000, "a2");
    gen_one(200000, "A7");
    gen_one(200000, "a7");
    gen_one(200000, "C3");
    gen_one(200000, "C6");
    gen_one(200000, "C7");
    gen_one(200000, "D3");
    gen_one(200000, "d5");
    gen_one(200000, "D7");
    gen_one(200000, "d7");
}