#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x5470);
int pid;
char fn[1000];

typedef unsigned long long u64;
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
    void write(FILE *&f) {
        static char buf[1 << 10];
        int len = 0;
        for (register int i = 999; i >= 0; i --) {
            int xi = x[i >> 6] >> (i & 63) & 1;
            if (len || xi) {
                buf[len ++] = xi + '0';
            }
        }
        buf[len] = 0;
        fprintf(f, "%s", buf);
    }
    void rand(int len) {
        clear();
        for (int i = 0; i <= len / 64; i ++) {
            x[i] = Rand();
        }
        x[len / 64] &= (1ull << len % 64) - 1;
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

void gen_one(int N, int M, int Q, int Len, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d %d %d\n", N, M, Q);

    static pair<int,int> e[MAX_N];
    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (i < N) {
            x = i + 1;
            y = x - 1 - Rand() % 10;
            y = max(y, 1);
        } else {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
        }
        if (Rand() & 1) swap(x, y);
        e[i] = make_pair(p[x], p[y]);
    }
    shuffle(e + 1, e + 1 + M, Rand);

    for (int i = 1; i <= M; i ++) {
        int x = e[i].first, y = e[i].second;
        fprintf(f, "%d %d ", x, y);
        Binary z;
        z.rand(Len);
        z.write(f);
        fprintf(f, "\n");
    }

    vector<int> qe;
    for (int i = 1, k = 0; i <= Q; i ++) {
        int op = Rand() % 3;
        if (qe.size() < 40) op = 0;
        if (Ty == "6") op = 0;
        if (op == 0) {
            int x, y;
            x = Rand() % N + 1;
            y = Rand() % N + 1;
            fprintf(f, "Add %d %d ", x, y);
            Binary z;
            z.rand(Len);
            z.write(f);
            fprintf(f, "\n");
            qe.push_back(++ k);
        } else if (op == 1) {
            int j = Rand() % (int)qe.size();
            fprintf(f, "Change %d ", qe[j]);
            Binary z;
            z.rand(Len);
            z.write(f);
            fprintf(f, "\n");
        } else {
            int j = Rand() % (int)qe.size();
            fprintf(f, "Cancel %d\n", qe[j]);
            qe[j] = qe.back();
            qe.pop_back();
        }
    }
    fclose(f);
}

int main() {
    gen_one(500 - 10, 500, 200, 1000, "6");
    gen_one(500 - 10, 500, 1000, 1000, "10");
    return 0;
}