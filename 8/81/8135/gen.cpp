#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 3e5;

int N, M, A, B, D, P, Q;
int a[MAX_N], b[MAX_N], c[MAX_N];
int f[MAX_N];

// ty=0随机, ty=1都相等, ty=2都为0, ty=3仅一项, ty=4每组等价
void gen_core_b(int ty) {
    D = __gcd(N, M);
    if (ty == 0) {
        long long y = 0;
        for (int i = 0; i < M; i ++) {
            b[i] = (rand() << 15 | rand()) % (B + 1);
            y += b[i];
        }
        if (y == 0) {
            gen_core_b(ty);
        }
    } else if (ty == 1 || ty == 2) {
        int b0 = (rand() << 15 | rand()) % B + 1;
        if (ty == 2) b0 = 0;
        for (int i = 0; i < M; i ++) {
            b[i] = b0;
        }
    } else if (ty == 3) {
        for (int i = 0; i < M; i ++) {
            b[i] = 0;
        }
        int i = rand() % M;
        b[i] = (rand() << 15 | rand()) % B + 1;
    } else if (ty == 4) {
        int m = M / D;
        static int bb[MAX_N];
        for (int i = 0; i < m; i ++) {
            bb[i] = (rand() << 15 | rand()) % (B + 1);
        }
        for (int d = 0; d < D; d ++) {
            for (int i = 0; i < m; i ++) {
                int j = (rand() << 15 | rand()) % (i + 1);
                swap(bb[i], bb[j]);
            }
            for (int i = 0; d + i * D < M; i ++) {
                b[d + i * D] = bb[i];
            }
        }
    }
}
// ty&1有解, ty&2都相等
void gen_core_ac(int ty) {
    static int f[MAX_N];
    static vector<int> s[2];
    D = __gcd(N, M);
    int I = (rand() << 15 | rand()) % N;
    if (ty & 1) I = -1;
    if (ty == 3) I = 0;
    for (int d = 0; d < D; d ++) {
        for (int j = 0; j <= A; j ++) {
            f[j] = 0;
        }
        f[0] = 1;
        for (int i = d; i < M; i += D) {
            for (int j = b[i]; j <= A; j ++) {
                f[j] |= f[j - b[i]];
            }
        }
        s[0].clear(), s[1].clear();
        for (int j = 0; j <= A; j ++) {
            s[f[j]].push_back(j);
        }
        for (int i = d; i < N; i += D) {
            vector<int> &t = s[i != I];
            int sz = max(1, (int)t.size());
            a[i] = t[(rand() << 15 | rand()) % sz];
        }
    }
    for (int i = 0; i < N; i ++) {
        int t = (rand() << 15 | rand()) % (A + 1 - a[i]);
        c[i] = a[i] + t, a[i] = t;
    }
    if (ty & 2) {
        for (int i = 1; i < N; i ++) {
            a[i] = a[0], c[i] = c[0];
        }
    }
    long long x = 0, y = 0;
    for (int i = 0; i < N; i ++) {
        x += c[i] - a[i];
        y += b[i];
    }
    if (x == 0 && y == 0) {
        int i = (rand() << 15 | rand()) % N;
        do {
            a[i] = (rand() << 15 | rand()) % (A + 1);
            c[i] = (rand() << 15 | rand()) % (A + 1);
            if (a[i] > c[i]) swap(a[i], c[i]);
        } while (a[i] == c[i]);
    } else if (x == 0) {
        int i, j;
        do {
            i = (rand() << 15 | rand()) % N;
            j = i % D;
            for (; j < M && b[j] == 0; j += D);
        } while (j >= M);
        c[i] += b[j];
        a[i] -= max(c[i] - A, 0);
        c[i] = min(c[i], A);
    }
}
void write() {
    assert(2 <= N && N <= 300000);
    assert(1 <= M && M <= 100 && M < N);
    assert(0 <= A && A <= 30000);
    assert(0 <= B && B <= 30000);
    long long s = 0;
    for (int i = 0; i < N; i ++) {
        assert(0 <= a[i] && a[i] <= c[i] && c[i] <= A);
        s += c[i] - a[i];
    }
    assert(s);
    for (int i = 0; i < M; i ++) {
        assert(0 <= b[i] && b[i] <= B);
    }

    static char fn[100];
    Q ++;
    printf("P=%d, Q=%d\n", P, Q);
    sprintf(fn, "data/data%d-%02d.in", P, Q);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, M);
    for (int i = 0; i < N; i ++) {
        fprintf(f, "%d%c", a[i], i + 1 < N ? ' ' : '\n');
        a[i] = 0;
    }
    for (int i = 0; i < M; i ++) {
        fprintf(f, "%d%c", b[i], i + 1 < M ? ' ' : '\n');
        b[i] = 0;
    }
    for (int i = 0; i < N; i ++) {
        fprintf(f, "%d%c", c[i], i + 1 < N ? ' ' : '\n');
        c[i] = 0;
    }
    fclose(f);
}

int main() {
    srand(12345);
    for (int i = 1; i < 1e9; i += rand());
    
    //子任务1: M=1
    P ++, Q = 0;
    N = 2, M = 1, A = 2, B = 2;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(2), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(2), gen_core_ac(0), write();
    N = 3000, M = 1, A = 200, B = 200;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    N = 300000, M = 1, A = 30000, B = 30000;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(2), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(2), gen_core_ac(0), write();
    N = 300000, M = 1, A = 30000, B = 200;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(2), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(2), gen_core_ac(0), write();
    N = 300000, M = 1, A = 30000, B = 2;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(2), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(2), gen_core_ac(0), write();

    //子任务2: b[i]都相等
    P ++, Q = 0;
    N = 2, M = 1, A = 2, B = 2;
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(2), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    gen_core_b(2), gen_core_ac(0), write();
    N = 3000, M = 100, A = 200, B = 200;
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    N = 3000, M = 70, A = 200, B = 200;
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    N = 3000, M = 97, A = 200, B = 200;
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    N = 300000, M = 100, A = 30000, B = 30000;
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(2), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    gen_core_b(2), gen_core_ac(0), write();
    N = 300000, M = 96, A = 30000, B = 30000;
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(2), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    gen_core_b(2), gen_core_ac(0), write();
    N = 300000, M = 97, A = 30000, B = 30000;
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(2), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    gen_core_b(2), gen_core_ac(0), write();
    N = 300000, M = 98, A = 30000, B = 30000;
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(2), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    gen_core_b(2), gen_core_ac(0), write();
    N = 300000, M = 100, A = 30000, B = 200;
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(2), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    gen_core_b(2), gen_core_ac(0), write();
    N = 300000, M = 96, A = 30000, B = 200;
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(2), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    gen_core_b(2), gen_core_ac(0), write();
    N = 300000, M = 97, A = 30000, B = 200;
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(2), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    gen_core_b(2), gen_core_ac(0), write();
    N = 300000, M = 98, A = 30000, B = 200;
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(2), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    gen_core_b(2), gen_core_ac(0), write();
    N = 300000, M = 100, A = 30000, B = 2;
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(2), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    gen_core_b(2), gen_core_ac(0), write();
    N = 300000, M = 96, A = 30000, B = 2;
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(2), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    gen_core_b(2), gen_core_ac(0), write();
    N = 300000, M = 97, A = 30000, B = 2;
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(2), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    gen_core_b(2), gen_core_ac(0), write();
    N = 300000, M = 98, A = 30000, B = 2;
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(2), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    gen_core_b(2), gen_core_ac(0), write();


    //子任务3: b[i]仅一项
    P ++, Q = 0;
    N = 2, M = 1, A = 2, B = 2;
    gen_core_b(3), gen_core_ac(1), write();
    gen_core_b(3), gen_core_ac(0), write();
    N = 3000, M = 100, A = 200, B = 200;
    gen_core_b(3), gen_core_ac(1), write();
    gen_core_b(3), gen_core_ac(0), write();
    N = 3000, M = 70, A = 200, B = 200;
    gen_core_b(3), gen_core_ac(1), write();
    gen_core_b(3), gen_core_ac(0), write();
    N = 3000, M = 97, A = 200, B = 200;
    gen_core_b(3), gen_core_ac(1), write();
    gen_core_b(3), gen_core_ac(0), write();
    N = 300000, M = 100, A = 30000, B = 30000;
    gen_core_b(3), gen_core_ac(1), write();
    gen_core_b(3), gen_core_ac(0), write();
    N = 300000, M = 96, A = 30000, B = 30000;
    gen_core_b(3), gen_core_ac(1), write();
    gen_core_b(3), gen_core_ac(0), write();
    N = 300000, M = 97, A = 30000, B = 30000;
    gen_core_b(3), gen_core_ac(1), write();
    gen_core_b(3), gen_core_ac(0), write();
    N = 300000, M = 98, A = 30000, B = 30000;
    gen_core_b(3), gen_core_ac(1), write();
    gen_core_b(3), gen_core_ac(0), write();
    N = 300000, M = 100, A = 30000, B = 200;
    gen_core_b(3), gen_core_ac(1), write();
    gen_core_b(3), gen_core_ac(0), write();
    N = 300000, M = 96, A = 30000, B = 200;
    gen_core_b(3), gen_core_ac(1), write();
    gen_core_b(3), gen_core_ac(0), write();
    N = 300000, M = 97, A = 30000, B = 200;
    gen_core_b(3), gen_core_ac(1), write();
    gen_core_b(3), gen_core_ac(0), write();
    N = 300000, M = 98, A = 30000, B = 200;
    gen_core_b(3), gen_core_ac(1), write();
    gen_core_b(3), gen_core_ac(0), write();
    N = 300000, M = 100, A = 30000, B = 2;
    gen_core_b(3), gen_core_ac(1), write();
    gen_core_b(3), gen_core_ac(0), write();
    N = 300000, M = 96, A = 30000, B = 2;
    gen_core_b(3), gen_core_ac(1), write();
    gen_core_b(3), gen_core_ac(0), write();
    N = 300000, M = 97, A = 30000, B = 2;
    gen_core_b(3), gen_core_ac(1), write();
    gen_core_b(3), gen_core_ac(0), write();
    N = 300000, M = 98, A = 30000, B = 2;
    gen_core_b(3), gen_core_ac(1), write();
    gen_core_b(3), gen_core_ac(0), write();

    //子任务4: a[i]都相等, c[i]都相等
    P ++, Q = 0;
    N = 2, M = 1, A = 2, B = 2;
    gen_core_b(4), gen_core_ac(3), write();
    gen_core_b(4), gen_core_ac(2), write();
    N = 3000, M = 100, A = 200, B = 200;
    gen_core_b(4), gen_core_ac(3), write();
    gen_core_b(4), gen_core_ac(2), write();
    N = 3000, M = 70, A = 200, B = 200;
    gen_core_b(4), gen_core_ac(3), write();
    gen_core_b(4), gen_core_ac(2), write();
    N = 3000, M = 97, A = 200, B = 200;
    gen_core_b(4), gen_core_ac(3), write();
    gen_core_b(4), gen_core_ac(2), write();
    N = 300000, M = 100, A = 30000, B = 30000;
    gen_core_b(4), gen_core_ac(3), write();
    gen_core_b(4), gen_core_ac(2), write();
    N = 300000, M = 96, A = 30000, B = 30000;
    gen_core_b(4), gen_core_ac(3), write();
    gen_core_b(4), gen_core_ac(2), write();
    N = 300000, M = 97, A = 30000, B = 30000;
    gen_core_b(4), gen_core_ac(3), write();
    gen_core_b(4), gen_core_ac(2), write();
    N = 300000, M = 98, A = 30000, B = 30000;
    gen_core_b(4), gen_core_ac(3), write();
    gen_core_b(4), gen_core_ac(2), write();
    N = 300000, M = 100, A = 30000, B = 200;
    gen_core_b(4), gen_core_ac(3), write();
    gen_core_b(4), gen_core_ac(2), write();
    N = 300000, M = 96, A = 30000, B = 200;
    gen_core_b(4), gen_core_ac(3), write();
    gen_core_b(4), gen_core_ac(2), write();
    N = 300000, M = 97, A = 30000, B = 200;
    gen_core_b(4), gen_core_ac(3), write();
    gen_core_b(4), gen_core_ac(2), write();
    N = 300000, M = 98, A = 30000, B = 200;
    gen_core_b(4), gen_core_ac(3), write();
    gen_core_b(4), gen_core_ac(2), write();
    N = 300000, M = 100, A = 30000, B = 2;
    gen_core_b(4), gen_core_ac(3), write();
    gen_core_b(4), gen_core_ac(2), write();
    N = 300000, M = 96, A = 30000, B = 2;
    gen_core_b(4), gen_core_ac(3), write();
    gen_core_b(4), gen_core_ac(2), write();
    N = 300000, M = 97, A = 30000, B = 2;
    gen_core_b(4), gen_core_ac(3), write();
    gen_core_b(4), gen_core_ac(2), write();
    N = 300000, M = 98, A = 30000, B = 2;
    gen_core_b(4), gen_core_ac(3), write();
    gen_core_b(4), gen_core_ac(2), write();


    //子任务5: N是M的倍数
    P ++, Q = 0;
    N = 2, M = 1, A = 2, B = 2;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    N = 3000, M = 100, A = 200, B = 200;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    N = 300000, M = 1, A = 30000, B = 30000;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    N = 300000, M = 100, A = 30000, B = 30000;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    gen_core_b(2), gen_core_ac(1), write();
    gen_core_b(2), gen_core_ac(0), write();
    gen_core_b(3), gen_core_ac(1), write();
    gen_core_b(3), gen_core_ac(0), write();
    N = 300000, M = 97, A = 30000, B = 200, N -= N % M;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    N = 300000, M = 89, A = 30000, B = 2, N -= N % M;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();

    //子任务6: n<=200, A,B<=200
    P ++, Q = 0;
    N = 2, M = 1, A = 2, B = 2;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    N = 200, M = 100, A = 200, B = 200;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    N = 200, M = 100, A = 200, B = 2;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    N = 200, M = 75, A = 200, B = 200;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    N = 200, M = 80, A = 200, B = 200;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    N = 200, M = 97, A = 200, B = 200;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();

    //子任务7: 无特殊限制
    P ++, Q = 0;
    N = 2, M = 1, A = 2, B = 2;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    N = 200, M = 100, A = 200, B = 200;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    N = 300000, M = 1, A = 30000, B = 30000;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    N = 300000, M = 100, A = 30000, B = 30000;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    gen_core_b(2), gen_core_ac(1), write();
    gen_core_b(2), gen_core_ac(0), write();
    gen_core_b(3), gen_core_ac(1), write();
    gen_core_b(3), gen_core_ac(0), write();
    N = 300000, M = 97, A = 30000, B = 200;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    N = 300000, M = 75, A = 30000, B = 2;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();
    N = 300000, M = 96, A = 30000, B = 2;
    gen_core_b(0), gen_core_ac(1), write();
    gen_core_b(0), gen_core_ac(0), write();
    gen_core_b(1), gen_core_ac(1), write();
    gen_core_b(1), gen_core_ac(0), write();

    return 0;
}
