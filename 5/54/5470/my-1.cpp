#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long u64;

//至多1000位的二进制数，压位64位
struct Binary {
    u64 x[16];
    Binary() {
        clear();
    }
    void clear() {  //*this = 0
        for (register int i = 0; i < 16; i ++) {
            x[i] = 0;
        }
    }
    void read() {
        static char buf[1 << 10];
        scanf("%s", buf);
        int len = strlen(buf);
        for (register int i = 0; i < len; i ++) {
            if (buf[len - 1 - i] == '1') {
                x[i >> 6] |= 1ull << (i & 63);
            }
        }
    }
    void write() {
        static char buf[1 << 10];
        int len = 0;
        for (register int i = 999; i >= 0; i --) {
            int xi = x[i >> 6] >> (i & 63) & 1;
            if (len || xi) {
                buf[len ++] = xi + '0';
            }
        }
        buf[len] = 0;
        printf("%s", buf);
    }
    void operator ^= (const Binary &b) {
        for (register int i = 0; i < 16; i ++) {
            x[i] ^= b.x[i];
        }
    }
    bool eq_zero() const {  //if (*this == 0)
        for (register int i = 0; i < 16; i ++) {
            if (x[i]) {
                return false;
            }
        }
        return true;
    }
    void xor_if_lt(const Binary &b) {   //*this = min(*this, *this ^ x)
        for (register int i = 15, flag = 0; i >= 0; i --) {
            if (flag || x[i] > (x[i] ^ b.x[i])) {
                x[i] ^= b.x[i];
                flag = 1;
            } else if (b.x[i]){
                break;
            }
        }
    }
    void xor_if_gt(const Binary &b) {   //*this = max(*this, *this ^ x)
        for (register int i = 15, flag = 0; i >= 0; i --) {
            if (flag || x[i] < (x[i] ^ b.x[i])) {
                x[i] ^= b.x[i];
                flag = 1;
            } else if (b.x[i]) {
                break;
            }
        }
    }
};

const int MAX_N = 500 + 5;
const int MAX_Q = 1000 + 5;
const int MAX_SEG = 1 << 11 | 5;

int N, M, Q, A;
int ax[MAX_Q], ay[MAX_Q], aq[MAX_Q];    //Add操作的两个节点，Add操作在1~Q中的编号
Binary qz[MAX_Q];   //Add或者Change时，向线性基里加入的数值

struct LinearBases {
    int n;
    Binary b[MAX_Q];
    void push(Binary x) {
        for (int i = 0; i < n && !x.eq_zero(); i ++) {
            x.xor_if_lt(b[i]);
        }
        if (!x.eq_zero()) {
            b[n ++] = x;
        }
    }
    void answer() { //输出当前的答案
        Binary x;
        for (int i = 0; i < n; i ++) {
            x.xor_if_gt(b[i]);
        }
        x.write();
        printf("\n");
    }
} lb;

struct UnionSet {
    int fath[MAX_N];
    Binary dis[MAX_N];
    void init() {
        for (int i = 1; i <= N; i ++) {
            fath[i] = i;
        }
    }
    int get_fath(int x) {
        if (fath[fath[x]] != fath[x]) {
            int fa = fath[x];
            fath[x] = get_fath(fath[x]);
            dis[x] ^= dis[fa];
        }
        return fath[x];
    }
    bool merge(int x, int y, Binary &z) {   //无需合并时，将z改成环的异或和
        int fx = get_fath(x);
        int fy = get_fath(y);
        z ^= dis[x];
        z ^= dis[y];
        if (fx != fy) {
            fath[fx] = fy;
            dis[fx] = z;
            return true;
        } else {
            return false;
        }
    }
} us;

struct SegmentTree {    //线段树分治
    vector<int> node[MAX_SEG];
    void insert(int i, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) {
            node[i].push_back(ql);
            return;
        }
        int mid = l + r >> 1;
        if (ql <= mid) {
            insert(i << 1, l, mid, ql, qr);
        }
        if (mid + 1 <= qr) {
            insert(i << 1 | 1, mid + 1, r, ql, qr);
        }
    }
    void solve(int i, int l, int r) {
        int n_ = lb.n;
        for (int k: node[i]) {
            lb.push(qz[k]);
        }
        if (l == r) {
            lb.answer();
        } else {
            int mid = l + r >> 1;
            solve(i << 1, l, mid);
            solve(i << 1 | 1, mid + 1, r);
        }
        lb.n = n_;
    }
} seg;

int main() {
    scanf("%d%d%d", &N, &M, &Q);
    us.init();
    for (int i = 1; i <= M; i ++) {
        int x, y;
        Binary z;
        scanf("%d%d", &x, &y);
        z.read();
        if (!us.merge(x, y, z)) {
            lb.push(z);
        }
    }
    lb.answer();
    if (Q) {
        for (int i = 1, k; i <= Q; i ++) {
            char op[10];
            scanf("%s", op);
            if (op[1] == 'd') {         //Add
                aq[++ A] = i;
                scanf("%d%d", &ax[A], &ay[A]);
                qz[i].read();
                us.merge(ax[A], ay[A], qz[i]);
            } else if (op[1] == 'h') {  //Change
                scanf("%d", &k);
                seg.insert(1, 1, Q, aq[k], i - 1);
                aq[k] = i;
                qz[i].read();
                us.merge(ax[k], ay[k], qz[i]);
            } else {                    //Cancel
                scanf("%d", &k);
                seg.insert(1, 1, Q, aq[k], i - 1);
                aq[k] = 0;
            }
        }
        for (int k = 1; k <= A; k ++) {
            if (aq[k]) {
                seg.insert(1, 1, Q, aq[k], Q);
            }
        }
        seg.solve(1, 1, Q);
    }
    return 0;
}