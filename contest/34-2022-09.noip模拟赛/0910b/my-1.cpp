#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_S = 22;

int N, cnt;
int d[MAX_N], b[MAX_N];

void op12(int op, vector<int> &x) {
    int k = x.size();
    if (!k) return;
    printf("%d %d ", op, k);
    for (int i = 0; i < k; i ++) {
        assert(b[x[i]] == (op == 2));
        b[x[i]] ^= 1;
        printf("%d%c", x[i], i + 1 < k ? ' ' : '\n');
    }
    cnt += op == 1 ? k : -k;
    x.clear();
}
void op3(int t) {
    if (!cnt) return;
    printf("3 %d\n", t);
}

int main() {
    scanf("%d", &N);
    for (int i = 0, x; i < N; i ++) {
        scanf("%d", &x);
        d[x] = (x - i + N) % N;
    }
    vector<int> a, d;
    for (int t = 1; t < N; t <<= 1) {
        for (int i = 0; i < N; i ++) {
            if ((d[i] & t) && !b[i]) {
                u.push_back(i);
            } else if ((~d[i] & t) && b[i]) {
                d.push_back(i);
            }
        }
        op12(1, s);
        op12(2, d);
        op3(t);
    }
    for (int i = 0; i < N; i ++) {
        if (b[i]) {
            d.push_back(i);
        }
    }
    op12(2, d);
    return 0;
}