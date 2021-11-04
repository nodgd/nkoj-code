#include <bits/stdc++.h>

using namespace std;

int N, P;
char s[20000 + 5], fn[100];

void gen_write(int sid, int cid) {
    s[N + 1] = 0;
    sprintf(fn, "data/%d-%d.in", sid, cid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%s\n", s + 1);
    fclose(f);
}
void gen0(int sid, int cid, int n, char c) {
    N = n;
    for (int i = 1; i <= N; i ++) {
        s[i] = c;
    }
    gen_write(sid, cid);
}
void gen1(int sid, int cid, int n, double fr) {
    N = n;
    for (int i = 1; i <= N; i ++) {
        s[i] = '0' + (rand() <= RAND_MAX * fr);
    }
    gen_write(sid, cid);
}
void gen2(int sid, int cid, int n, int d) {
    N = n;
    for (int i = 1; i <= N; i ++) {
        s[i] = 0;
        if (i == 1) s[i] = 1;
        if (rand() % d == 0) s[i] = 1;
        s[i] ^= s[i - 1];
    }
    for (int i = 1; i <= N; i ++) {
        s[i] += '0';
    }
    gen_write(sid, cid);
}
void gen3(int sid, int cid, int x) {
    N = log2(x) + 1;
    for (int i = 0; i < N; i ++) {
        s[N - i] = '0' + (x  >> i & 1);
    }
    gen_write(sid, cid);
}
void gen_sub(int sid, int cid, int n, double fr, int len) {
    N = n;
    for (int i = 1; i <= N; i ++) {
        s[i] = '0' + (rand() <= RAND_MAX * fr);
        int t = 0;
        for (int j = 1; j < len; j ++) t += s[j] == '0';
        if (!t) s[i] = '0';
    }
    gen_write(sid, cid);
}

int main() {
    srand(123456);
    system("rm data/*");
    int sid = 0, cid = 0, n;
    
    //sub1
    ++ sid;
    n = 20;
    for (int i = 1; i <= n; i ++) {
        gen0(sid, ++ cid, i, '0');
        gen0(sid, ++ cid, i, '1');
    }
    for (int i = 0; i <= 20; i ++) {
        gen1(sid, ++ cid, n, i * 0.05);
    }
    for (int i = 1; i <= 39; i ++) {
        gen3(sid, ++ cid, i);
    }
    for (int i = 1; i <= 20; i ++) {
        gen2(sid, ++ cid, n, i);
    }

    //sub2
    ++ sid;
    n = 5000;
    gen0(sid, ++ cid, 10, '0');
    gen0(sid, ++ cid, n, '0');
    for (int i = 0; i <= 10; i ++) {
        gen_sub(sid, ++ cid, n, i * 0.1, 2);
    }

    //sub3
    ++ sid;
    n = 5000;
    for (int i = 0; i <= 10; i ++) {
        gen_sub(sid, ++ cid, n, i * 0.1, 3);
    }

    //sub4
    ++ sid;
    n = 3000;
    gen0(sid, ++ cid, n, '0');
    gen0(sid, ++ cid, n, '1');
    for (int i = 0; i <= 20; i ++) {
        gen1(sid, ++ cid, n, i * 0.05);
    }
    for (int i = 1; i <= 20; i ++) {
        gen2(sid, ++ cid, n, i);
    }

    //sub5
    ++ sid;
    n = 20000;
    gen0(sid, ++ cid, n, '0');
    gen0(sid, ++ cid, n, '1');
    for (int i = 0; i <= 20; i ++) {
        gen1(sid, ++ cid, n, i * 0.05);
    }
    for (int i = 1; i <= 20; i ++) {
        gen2(sid, ++ cid, n, i);
    }

    return 0;
}