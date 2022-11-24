#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_SEG = 1 << 18 | 5;
const int P = 1049681599, B = 19260817;

int N, Q;
int pw[MAX_N];
int fath[MAX_N];
vector<int> pos[MAX_N];

struct SegmentTree {
    int L, h[MAX_SEG][2];
    void update(int i, int d) {
        h[i][0] = (h[i << 1][0] + 1ll * h[i << 1 | 1][0] * pw[d]) % P;
        h[i][1] = (1ll * h[i << 1][1] * pw[d] + h[i << 1 | 1][1]) % P;
    }
    void build() {
        for (L = 1; L < N + 2; L <<= 1);
        for (int i = 1; i <= N; i ++) {
            h[L + i][0] = h[L + i][1] = i;
        }
        for (int j = 0; 1 << j < L; j ++) {
            int il = L >> j + 1, ir = (L >> j) - 1;
            for (int i = ir; i >= il; i --) {
                update(i, 1 << j);
            }
        }
    }
    void modify(int i, int v) {
        i += L, h[i][0] = h[i][1] = v;
        for (int d = 1; i >>= 1; d <<= 1) {
            update(i, d);
        }
    }
    pair<int,int> query(int l, int r) {
        l = L + l - 1, r = L + r + 1;
        int fl0 = 0, fl1 = 0, dl = 0, fr0 = 0, fr1 = 0, dr = 0;
        for (int d = 1; l + 1 < r; d <<= 1, l >>= 1, r >>= 1) {
            if (~l & 1) {
                fl0 = (fl0 + 1ll * h[l + 1][0] * pw[dl]) % P;
                fl1 = (1ll * fl1 * pw[d] + h[l + 1][1]) % P;
                dl += d;
            }
            if (r & 1) {
                fr0 = (h[r - 1][0] + 1ll * fr0 * pw[d]) % P;
                fr1 = (1ll * h[r - 1][1] * pw[dr] + fr1) % P;
                dr += d;
            }
        }
        fl0 = (fl0 + 1ll * fr0 * pw[dl]) % P;
        fl1 = (1ll * fl1 * pw[dr] + fr1) % P;
        return make_pair(fl0, fl1);
    }
} seg;

int get_fath(int x) {
    return x == fath[x] ? x : fath[x] = get_fath(fath[x]);
}
void seg_equal(int x, int y) {
    x = get_fath(x), y = get_fath(y);
    if (x == y) return;
    if (pos[x].size() < pos[y].size()) swap(x, y);
    fath[y] = x;
    for (int z: pos[y]) {
        seg.modify(z, x);
        pos[x].push_back(z);
    }
    vector<int>().swap(pos[y]);
}

int main() {
    scanf("%d%d", &N, &Q);
    for (int i = pw[0] = 1; i <= N; i ++) {
        pw[i] = 1ll * pw[i - 1] * B % P;
    }
    for (int i = 1; i <= N; i ++) {
        fath[i] = i, pos[i].push_back(i);
    }
    seg.build();
    for (int i = 1; i <= Q; i ++) {
        int op, l, r, u, v;
        scanf("%d%d%d", &op, &l, &r);
        if (op == 1) {
            for (int d = 0; ; ) {
                for (int dr = r - l + 1 >> 1; d < dr; ) {
                    int dm = d + dr + 1 >> 1;
                    pair<int,int> h1 = seg.query(l, l + dm - 1);
                    pair<int,int> h2 = seg.query(r - dm + 1, r);
                    if (h1.first == h2.second && h1.second == h2.first) {
                        d = dm;
                    } else {
                        dr = dm - 1;
                    }
                }
                if (d >= r - l + 1 >> 1) break;
                seg_equal(l + d, r - d);
            }
        } else {
            scanf("%d%d", &u, &v);
            if (r - l != v - u) {
                printf("Not equal\n");
            } else {
                pair<int,int> h1 = seg.query(l, r);
                pair<int,int> h2 = seg.query(u, v);
                printf(h1 == h2 ? "Equal\n" : "Unknown\n");
            }
        }
    }
    return 0;
}