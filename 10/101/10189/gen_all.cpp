#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1019bb);
int sid, pid;
char fn[100];

const int MAX_N = 50 + 5;

int T, N, M;
int a[MAX_N][MAX_N], b[MAX_N][MAX_N], c[MAX_N];
vector<string> A;
set<int> sa;

int get_hash() {
    const int P = 1000000007;
    int res = 0;
    for (int i = 1; i <= N; i ++) {
        int tmp = 0;
        for (int j = 1; j <= M; j ++) {
            tmp = (91ll * tmp + a[i][j]) % P;
        }
        res = (101ll * res + tmp) % P;
    }
    return res;
}
void pop_all() {
    if (A.empty()) return;
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", (int)A.size());
    for (int i = 0; i < (int)A.size(); i ++) {
        fprintf(f, "%s", A[i].c_str());
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
    A.clear();
}
void push_one() {
    int h = get_hash();
    if (sa.count(h)) return;
    if (A.size() == 100) {
        pop_all();
    }
    string s = to_string(N) + " " + to_string(M) + "\n";
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            s += to_string(a[i][j]) + (j < M ? " " : "\n");
        }
    }
    A.push_back(s);
}

void gen_small_2() {
    M = 2;
    for (N = 1; N <= 4; N ++) {
        for (int i = 1; i <= M; i ++) {
            for (int j = 1; j <= N; j ++) {
                b[i][j] = j;
            }
        }
        do {
            do {
                for (int i = 1; i <= N; i ++) {
                    for (int j = 1; j <= M; j ++) {
                        a[i][j] = b[j][i];
                    }
                }
                push_one();
            } while (next_permutation(b[2] + 1, b[2] + 1 + N));
        } while (next_permutation(b[1] + 1, b[1] + 1 + N));
    }
    pop_all();
}
void gen_small_3() {
    M = 3;
    for (N = 1; N <= 3; N ++) {
        for (int i = 1; i <= M; i ++) {
            for (int j = 1; j <= N; j ++) {
                b[i][j] = j;
            }
        }
        do {
            do {
                do {
                    for (int i = 1; i <= N; i ++) {
                        for (int j = 1; j <= M; j ++) {
                            a[i][j] = b[j][i];
                        }
                    }
                    push_one();
                } while (next_permutation(b[3] + 1, b[3] + 1 + N));
            } while (next_permutation(b[2] + 1, b[2] + 1 + N));
        } while (next_permutation(b[1] + 1, b[1] + 1 + N));
    }
    pop_all();
}
void gen_big() {
    for (int tid = 0; tid < 100; tid ++) {
        N = 50, M = 50;
        if (tid / 10 == 0) N -= Rand() % 10 + 1;
        if (tid / 10 == 1) M -= Rand() % 10 + 1;
        if (tid / 10 == 2) N = 1;
        if (tid / 10 == 3) M = 1;

        if (tid == 99) {
            for (int i = 1; i <= N; i ++) {
                for (int j = 1; j <= M; j ++) {
                    a[i][j] = i;
                }
            }
        } else if (tid == 98) {
            for (int i = 1; i <= N; i ++) {
                for (int j = 1; j <= M; j ++) {
                    a[i][j] = N + 1 - i;
                }
            }
        } else if (tid == 97) {
            for (int i = 1; i <= N; i ++) {
                for (int j = 1; j <= M; j ++) {
                    a[i][j] = (i + j - 2) % N + 1;
                }
            }
        } else if (tid % 10 < 2 && N >= 2 && M >= 2) {
            for (int i = 1; i <= N; i ++) {
                for (int j = 1; j <= M; j ++) {
                    a[i][j] = i;
                }
            }
            for (int i = 1; i <= 1e5; i ++) {
                int x1, y1, x2, y2;
                do {
                    x1 = Rand() % N + 1;
                    x2 = Rand() % N + 1;
                } while (x1 == x2);
                do {
                    y1 = Rand() % M + 1;
                    y2 = Rand() % M + 1;
                } while (y1 == y2);
                swap(a[x1][y1], a[x2][y1]);
                swap(a[x1][y2], a[x2][y2]);
            }
        } else if (tid % 10 < 4 && N >= 2 && M >= 2) {
            for (int i = 1; i <= N; i ++) {
                for (int j = 1; j <= M; j ++) {
                    a[i][j] = i;
                }
            }
            for (int j = 1; j < M; j ++) {
                for (int i = 1; i <= N; i ++) {
                    c[i] = i;
                }
                shuffle(c + 1, c + 1 + N, Rand);
                for (int i = 1; i <= N; i ++) {
                    for (; c[i] != i; swap(c[i], c[c[i]])) {
                        int x1, y1, x2, y2;
                        x1 = i, x2 = c[i];
                        y1 = j, y2 = M;
                        swap(a[x1][y1], a[x2][y1]);
                        swap(a[x1][y2], a[x2][y2]);
                    }
                }
            }
        } else if (tid % 10 < 6 && N >= 2 && M >= 2) {
            for (int i = 1; i <= N; i ++) {
                for (int j = 1; j <= M; j ++) {
                    a[i][j] = i;
                }
            }
            for (int i = 1; i <= N; i ++) {
                c[i] = i;
            }
            for (int j = 1; j < M; j ++) {
                int jj = tid % 10 == 4 ? j : Rand() % N + 1;
                for (int i = 1; i <= N; i ++) {
                    c[i] = (i + jj - 1) % N + 1;
                }
                for (int i = 1; i <= N; i ++) {
                    for (; c[i] != i; swap(c[i], c[c[i]])) {
                        int x1, y1, x2, y2;
                        x1 = i, x2 = c[i];
                        y1 = j, y2 = M;
                        swap(a[x1][y1], a[x2][y1]);
                        swap(a[x1][y2], a[x2][y2]);
                    }
                }
            }
        } else {
            for (int i = 1; i <= N; i ++) {
                c[i] = i;
            }
            for (int j = 1; j <= M; j ++) {
                shuffle(c + 1, c + 1 + N, Rand);
                for (int i = 1; i <= N; i ++) {
                    a[i][j] = c[i];
                }
            }
        }
        push_one();
    }
    pop_all();
}

int main() {
    sid = 1, pid = 0;
    gen_small_2();

    sid = 2, pid = 0;
    gen_small_3();

    sid = 3, pid = 0;
    gen_big();

    return 0;
}