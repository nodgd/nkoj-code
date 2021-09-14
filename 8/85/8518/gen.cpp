#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, M, Mq, L;
string a[MAX_N], q[MAX_N];

void gen(int n, int t, string s[], int ty) {
    int k = 0;
    for (int i = 0; i < 26; i ++) {
        k ++, t -= 1;
        s[k] += 'a' + i;
    }
    for (int i = 0; i < 26; i ++) {
        for (int j = 0; j < 26; j ++) {
            k ++, t -= 2;
            s[k] += 'a' + i;
            s[k] += 'a' + j;
        }
    }
    for (int i = 0; i < 26; i ++) {
        for (int j = 0; j < 26; j ++) {
            for (int l = 0; l < 26; l ++) {
                k ++, t -= 3;
                s[k] += 'a' + i;
                s[k] += 'a' + j;
                s[k] += 'a' + l;
            }
        }
    }
    assert(n - k <= t);
    if (ty == 2) {
        int len10 = a[k + 10].size();
        for (int i = 1; i <= 5; i ++) {
            int len = a[k + 1].size();
            len = min(len, len10 * i);
            s[n] = a[k + 1].substr(0, len);
            t -= len, n --;
        }
        for (int i = 1; i <= 5; i ++) {
            int len = a[k + 2].size() * 0.53;
            len = min(len, len10 * i);
            s[n] = a[k + 2].substr(0, len);
            t -= len, n --;
        }
    }
    assert(n - k <= t);
    for (int i = k + 1; i <= n; i ++) {
        t -= 1;
        s[i] += 'a' + rand() % 26;
    }
    for (; t --; ) {
        int j = (rand() << 15 | rand()) % (n - k) + 1;
        if (ty == 1 && rand() % 3 == 0) j = 1.0 * (n - k) / j + 0.5;
        s[j + k] += 'a' + rand() % 26;
    }
    for (int i = 3; i <= 10; i ++) {
        int j = i & 1 ? 1 : 2;
        int len = s[i + k].size();
        s[i + k] = s[j + k].substr(0, len);
    }
}

int main() {
    srand(123451);
    for (int i = 1; i <= 1e9; i += rand());

    N = 50000;
    M = 200000;
    Mq = 80000;
    L = 200000;
    gen(N, L, a, 1);
    gen(Mq, L, q, 2);
    for (int i = 1; i <= 5; i ++) {
        random_shuffle(a + 1, a + 1 + N);
    }
    for (int i = 1; i <= 5; i ++) {
        random_shuffle(q + 1, q + 1 + M);
    }

    freopen("data/2.in", "w", stdout);
    assert(1 <= N && N <= L);
    assert(1 <= M && M <= L);
    printf("%d %d\n", N, M);
    int t = 0;
    for (int i = 1; i <= N; i ++) {
        int len = a[i].size();
        assert(1 <= len);
        t += len;
        printf("%s\n", a[i].c_str());
    }
    assert(t <= L);
    t = 0;
    for (int i = 1; i <= M; i ++) {
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1, k;
        if (q[i].size()) {
            for (k = q[i].size(); k > 1 && rand() % 100 == 0; k --);
            if (l > r) swap(l, r);
            int len = q[i].size();
            if (k >= 20) {
                l = 1 + (rand() << 15 | rand()) % (N / 5);
                r = N - (rand() << 15 | rand()) % (N / 5);
            }
            assert(1 <= l && l <= r && r <= N);
            assert(1 <= len);
            assert(k <= len);
            t += len;
            printf("2 %s %d %d %d\n", q[i].c_str(), k, l, r);
        } else {
            assert(1 <= l && l <= N);
            assert(1 <= r && r <= N);
            printf("1 %d %d\n", l, r);
        }
    }
    assert(t <= L);
    return 0;
}