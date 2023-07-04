#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N;
pair<int,int> s[MAX_N];
int na, nb, nc;
long long ans;
struct Segment {
    int len, cnt;
} a[MAX_N], b[MAX_N];
struct Triangle {
    int len_x, len_y, cnt;
} c[MAX_N << 2];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &s[i].first, &s[i].second);
    }
    sort(s + 1, s + 1 + N);
    for (int i = 1; i <= N; i ++) {
        int aa = s[i].first, bb = s[i].second;
        if (bb & 1) a[++ na] = (Segment){aa, 1};
        if (bb > 1) b[++ nb] = (Segment){aa, bb & ~1};
    }
    for (int i = 1; i <= nb; ) {
        for (; na && a[na].len >= b[nb].len << 1; na --);
        if (na) {
            c[++ nc] = (Triangle){b[nb].len, a[na].len, 1};
            na --, nb -= !(b[nb].cnt -= 2);
        } else if (i < nb) {
            int t = min(b[i].cnt, b[nb].cnt >> 1);
            c[++ nc] = (Triangle){b[nb].len, b[i].len, t};
            i += !(b[i].cnt -= t);
            nb -= !(b[nb].cnt -= t << 1);
        } else if (i == nb && b[i].cnt >= 3) {
            int t = b[i].cnt / 3;
            c[++ nc] = (Triangle){b[i].len, b[i].len, t};
            b[i].len -= 3;
            nb --;
        } else {
            break;
        }
    }
    for (int i = 1; i <= nc; i ++) {
        ans += c[i].cnt;
    }
    printf("%lld\n", ans);
    for (int i = 1; i <= nc; i ++) {
        printf("%d %d %d\n", c[i].cnt, c[i].len_x, c[i].len_y);
    }
    return 0;
}