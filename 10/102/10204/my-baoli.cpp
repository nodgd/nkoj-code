#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

const int MAX_N = 500 + 5;
const int MAX_Q = 300000 + 5;
const int INF32 = 1e9;

inline int max4(int a, int b, int c, int d) {
    a = a < b ? b : a;
    a = a < c ? c : a;
    a = a < d ? d : a;
    return a;
}

int N, Q;
int au[MAX_N], av[MAX_N], aw[MAX_N][MAX_N];
int fo[MAX_N][MAX_N], fu[MAX_N][MAX_N], fv[MAX_N][MAX_N];
vector<int> qid[MAX_N][MAX_N];
struct Query {
    int a, b, c, d, ans;
} qry[MAX_Q];
bool cmp_by_bd(int i, int j) {
    return qry[i].b < qry[j].b || qry[i].b == qry[j].b && qry[i].d < qry[j].d;
}

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        au[i] = read_int();
    }
    for (int j = 1; j <= N; j ++) {
        av[j] = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            aw[i][j] = read_int();
        }
    }
    for (int i = 1; i <= Q; i ++) {
        qry[i].a = read_int();
        qry[i].b = read_int();
        qry[i].c = read_int();
        qry[i].d = read_int();
        qid[qry[i].a][qry[i].c].push_back(i);
    }
    for (int qa = N; qa >= 1; qa --) {
        for (int i = qa - 1; i <= N; i ++) {
            for (int j = 0; j <= N; j ++) {
                fo[i][j] = -INF32;
                fu[i][j] = -INF32;
                fv[i][j] = -INF32;
            }
        }
        for (int qc = N; qc >= 1; qc --) {
            auto &qi = qid[qa][qc];
            if (qi.empty()) continue;
            sort(qi.begin(), qi.end(), cmp_by_bd);
            fo[qa][qc] = 0;
            fu[qa][qc] = -au[qa];
            fv[qa][qc] = -av[qc];
            int k = 0, qn = (int)qi.size();
            for (int i = qa; i <= N && k < qn; i ++) {
                for (int j = qc; j <= N && k < qn; j ++) {
                    if (i > qa || j > qc) {
                        fo[i][j] = max4(
                            fo[i - 1][j],
                            fo[i][j - 1],
                            fu[i - 1][j],
                            fv[i][j - 1]
                        );
                        fu[i][j] = max4(
                            fo[i - 1][j] - au[i],
                            fu[i][j - 1],
                            fu[i][j - 1] + aw[i][j - 1] - av[j - 1],
                            fv[i][j - 1] + aw[i][j - 1] - au[i]
                        );
                        fv[i][j] = max4(
                            fo[i][j - 1] - av[j],
                            fv[i - 1][j],
                            fv[i - 1][j] + aw[i - 1][j] - au[i - 1],
                            fu[i - 1][j] + aw[i - 1][j] - av[j]
                        );
                    }
                    // printf("i=%d,j=%d, fo=%d,fv=%d,fu=%d\n", i, j, fo[i][j], fu[i][j], fv[i][j]);
                    // printf("i=%d,j=%d, b=%d,d=%d\n", i, j, qry[qi[k]].b, qry[qi[k]].d);
                    // fflush(stdout);
                    for (; k < qn && qry[qi[k]].b == i && qry[qi[k]].d == j; k ++) {
                        qry[qi[k]].ans = max4(
                            fo[i][j],
                            max(fu[i][j], fv[i][j]),
                            fu[i][j] + aw[i][j] - av[j],
                            fv[i][j] + aw[i][j] - au[i]
                        );
                    }
                }
            }
            // printf("qa=%d,qc=%d  qn=%d,k=%d\n", qa, qc, qn, k);
            // fflush(stdout);
            // for (int i: qi) {
            //     printf("    qry={%d,%d, %d,%d}\n", qry[i].a, qry[i].b, qry[i].c, qry[i].d);
            // }
            // fflush(stdout);
            assert(k == qn);
        }
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", qry[i].ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}