#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;
const int MAX_N = 100000 + 5;
int N, M, Q, Z;
int fath[MAX_N];

void gen1() {
    FILE *f = fopen("1.in", "w");
    N = 100000;
    M = 100000;
    Q = 100000;
    Z = 26;
    
    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = i - 1;
        if (i > N * 0.75) j = Rand() % (i - 1) + 1;
        char c = Rand() % Z + 'a';
        if (Rand() % 10) c = Rand() % 2 + 'a';
        fath[i] = j;
        fprintf(f, "%d %d %c\n", i, j, c);
    }
    for (int i = 1; i <= M; i ++) {
        int z = Z;
        if (Rand() % 10) z = 2;
        for (int j = 1; j <= 1; j ++) {
            char c = Rand() % z + 'a';
            fprintf(f, "%c", c);
        }
        fprintf(f, "\n");
    }
    for (int i = 1; i <= Q; i ++) {
        int u, v, l, r;
        if (Rand() % 10) {
            u = Rand() % (N - 1) + 2;
            v = fath[u];
            if (Rand() & 1) swap(u, v);
        } else {
            do {
                u = Rand() % N + 1;
                v = Rand() % N + 1;
            } while (u == v);
        }
        l = Rand() % M + 1;
        r = Rand() % M + 1;
        if (l > r) swap(l, r);
        assert(1 <= u && u <= N && 1 <= v && v <= N && u != v && 1 <= l && l <= r && r <= M);
        fprintf(f, "%d %d %d %d\n", u, v, l, r);
    }
    fclose(f);
    system("my-1.exe < 1.in > 1.out");
}

void gen2() {
    FILE *f = fopen("2.in", "w");
    N = 100000;
    M = 10000;
    Q = 100000;
    Z = 26;
    
    static vector<int> e[MAX_N];
    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = i - 1;
        if (i > N * 0.50) j = Rand() % 3 + 1;
        if (i > N * 0.75) j = Rand() % (i - 1) + 1;
        char c = Rand() % Z + 'a';
        if (Rand() % 50) c = Rand() % 2 + 'a';
        fath[i] = j;
        fprintf(f, "%d %d %c\n", i, j, c);
        e[i].push_back(j);
        e[j].push_back(i);
    }
    vector<int> m(M, 1);
    for (int i = M + 1; i <= 1e5; i ++) {
        int j = Rand() % M;
        if (Rand() % 2) j = Rand() % 4;
        m[j] ++;
    }
    shuffle(m.begin(), m.end(), Rand);
    for (int i = 1; i <= M; i ++) {
        int z = Z;
        if (Rand() % 10) z = 2;
        for (int j = 1; j <= m[i - 1]; j ++) {
            char c = Rand() % z + 'a';
            fprintf(f, "%c", c);
        }
        fprintf(f, "\n");
    }
    for (int i = 1; i <= Q; i ++) {
        int u, v, l, r;
        if (Rand() % 10) {
            u = Rand() % N + 1;
            int t = 0;
            v = u;
            for (int d = 0; d == 0 || Rand() % 5; d ++) {
                if (e[v].size() == 1 && t) break;
                while (1) {
                    int j = Rand() % (int)e[v].size();
                    if (e[v][j] == t) continue;
                    t = v;
                    v = e[v][j];
                    break;
                }
            }
            if (Rand() & 1) swap(u, v);
        } else {
            do {
                u = Rand() % N + 1;
                v = Rand() % N + 1;
            } while (u == v);
        }
        l = Rand() % M + 1;
        r = Rand() % M + 1;
        if (l > r) swap(l, r);
        assert(1 <= u && u <= N && 1 <= v && v <= N && u != v && 1 <= l && l <= r && r <= M);
        fprintf(f, "%d %d %d %d\n", u, v, l, r);
    }
    fclose(f);
    system("my-1.exe < 2.in > 2.out");
}
void gen3() {
    FILE *f = fopen("3.in", "w");
    N = 100000;
    M = 100;
    Q = 100000;
    Z = 26;
    
    static vector<int> e[MAX_N];
    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 2; i <= N; i ++) {
        int j = i - 1;
        if (Rand() % 1000 == 0) j = Rand() % (i - 1) + 1;
        char c = Rand() % Z + 'a';
        if (Rand() % 1000) c = Rand() % 1 + 'a';
        fath[i] = j;
        fprintf(f, "%d %d %c\n", i, j, c);
        e[i].push_back(j);
        e[j].push_back(i);
    }
    vector<int> m(M, 1);
    for (int i = M + 1; i <= 1e5; i ++) {
        int j = Rand() % M;
        if (Rand() % 2) j = Rand() % 4;
        m[j] ++;
    }
    shuffle(m.begin(), m.end(), Rand);
    for (int i = 1; i <= M; i ++) {
        int z = Z;
        if (Rand() % 20) z = 1;
        for (int j = 1; j <= m[i - 1]; j ++) {
            char c = Rand() % z + 'a';
            fprintf(f, "%c", c);
        }
        fprintf(f, "\n");
    }
    for (int i = 1; i <= Q; i ++) {
        int u, v, l, r;
        if (Rand() % 10) {
            do {
                u = Rand() % N + 1;
                int d = Rand() % 100 + 1;
                for (v = u; d; d --, v = fath[v]);
            } while (!v);
            if (Rand() & 1) swap(u, v);
        } else {
            do {
                u = Rand() % N + 1;
                v = Rand() % N + 1;
            } while (u == v);
        }
        l = Rand() % M + 1;
        r = Rand() % M + 1;
        if (l > r) swap(l, r);
        assert(1 <= u && u <= N && 1 <= v && v <= N && u != v && 1 <= l && l <= r && r <= M);
        fprintf(f, "%d %d %d %d\n", u, v, l, r);
    }
    fclose(f);
    system("my-1.exe < 3.in > 3.out");
}
void gen4() {
    FILE *f = fopen("4.in", "w");
    N = 100000;
    M = 10000;
    Q = 100000;
    Z = 26;
    
    static vector<int> e[MAX_N];
    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 2; i <= N; i ++) {
        int j = i - 1;
        if (i % 300 == 1) j = ((i + 299) / 300 >> 1) * 300 - Rand() % 300;
        char c = Rand() % Z + 'a';
        if (Rand() % 1000) c = Rand() % 1 + 'a';
        fath[i] = j;
        fprintf(f, "%d %d %c\n", i, j, c);
        e[i].push_back(j);
        e[j].push_back(i);
    }
    vector<int> m(M, 1);
    for (int i = M + 1; i <= 1e5; i ++) {
        int j = Rand() % M;
        if (Rand() % 2) j = Rand() % 4;
        m[j] ++;
    }
    shuffle(m.begin(), m.end(), Rand);
    for (int i = 1; i <= M; i ++) {
        int z = Z;
        if (Rand() % 20) z = 1;
        for (int j = 1; j <= m[i - 1]; j ++) {
            char c = Rand() % z + 'a';
            fprintf(f, "%c", c);
        }
        fprintf(f, "\n");
    }
    for (int i = 1; i <= Q; i ++) {
        int u, v, l, r;
        if (Rand() % 10) {
            u = Rand() % N + 1;
            int t = 0;
            v = u;
            for (int d = 0; d == 0 || Rand() % 5; d ++) {
                if (e[v].size() == 1 && t) break;
                while (1) {
                    int j = Rand() % (int)e[v].size();
                    if (e[v][j] == t) continue;
                    t = v;
                    v = e[v][j];
                    break;
                }
            }
            if (Rand() & 1) swap(u, v);
        } else {
            do {
                u = Rand() % N + 1;
                v = Rand() % N + 1;
            } while (u == v);
        }
        l = Rand() % M + 1;
        r = Rand() % M + 1;
        if (l > r) swap(l, r);
        assert(1 <= u && u <= N && 1 <= v && v <= N && u != v && 1 <= l && l <= r && r <= M);
        fprintf(f, "%d %d %d %d\n", u, v, l, r);
    }
    fclose(f);
    system("my-1.exe < 4.in > 4.out");
}
void gen5() {
    FILE *f = fopen("5.in", "w");
    N = 100000;
    M = 10000;
    Q = 100000;
    Z = 26;
    
    static vector<int> e[MAX_N];
    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 2; i <= N; i ++) {
        int j = Rand() % (i - 1) + 1;
        char c = Rand() % Z + 'a';
        fprintf(f, "%d %d %c\n", i, j, c);
        e[i].push_back(j);
        e[j].push_back(i);
    }
    vector<int> m(M, 1);
    for (int i = M + 1; i <= 1e5; i ++) {
        int j = Rand() % M;
        if (Rand() % 2) j = Rand() % 4;
        m[j] ++;
    }
    shuffle(m.begin(), m.end(), Rand);
    for (int i = 1; i <= M; i ++) {
        int z = Z;
        for (int j = 1; j <= m[i - 1]; j ++) {
            char c = Rand() % z + 'a';
            fprintf(f, "%c", c);
        }
        fprintf(f, "\n");
    }
    for (int i = 1; i <= Q; i ++) {
        int u, v, l, r;
        if (Rand() % 10) {
            u = Rand() % N + 1;
            int t = 0;
            v = u;
            for (int d = 0; d == 0 || Rand() % 5; d ++) {
                if (e[v].size() == 1 && t) break;
                while (1) {
                    int j = Rand() % (int)e[v].size();
                    if (e[v][j] == t) continue;
                    t = v;
                    v = e[v][j];
                    break;
                }
            }
            if (Rand() & 1) swap(u, v);
        } else {
            do {
                u = Rand() % N + 1;
                v = Rand() % N + 1;
            } while (u == v);
        }
        l = Rand() % M + 1;
        r = Rand() % M + 1;
        if (l > r) swap(l, r);
        assert(1 <= u && u <= N && 1 <= v && v <= N && u != v && 1 <= l && l <= r && r <= M);
        fprintf(f, "%d %d %d %d\n", u, v, l, r);
    }
    fclose(f);
    system("my-1.exe < 5.in > 5.out");
}

int main() {
    Rand.seed(9174);
    gen1();
    gen2();
    gen3();
    gen4();
    gen5();
    return 0;
}