#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9629);
int pid;
char fn[100];

const int MAX_N = 1000 + 5;
const int MAX_M = 2000 + 5;

int N, M, A, B;
vector<pair<int,int>> e;

void gen_write() {
    static int p[MAX_N], q[MAX_N];
    for (int i = 1; i <= N; i ++) {
        p[i] = q[i] = i;
    }
    shuffle(p + 1, p + 1 + N, Rand);
    shuffle(q + 1, q + 1 + N, Rand);
    if (pid == 8) {
        for (int i = 1; i <= N; i ++) {
            p[q[i]] = N + 1 - i;
        }
    }

    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d %d %d\n", N, M, q[A], q[B]);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", p[i], i < N ? ' ' : '\n');
    }
    fprintf(stderr, "e.size=%d, M=%d\n", (int)e.size(), M);
    assert(e.size() == M);
    
    shuffle(e.begin(), e.end(), Rand);
    for (int i = 0; i < M; i ++) {
        int x = e[i].first, y = e[i].second;
        x = q[x], y = q[y];
        if (Rand() & 1) {
            swap(x, y);
        }
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);
    e.clear();
}

void gen_good(int N_, int M_) {
    N = N_, M = M_;
    A = 1, B = N;

    function<void(int,int,vector<int>)> gen_conq = [&] (int a, int b, vector<int> v) {
        vector<int> v1, v2;
        if (v.size() == 0) {
            e.push_back(make_pair(a, b));
        } else if ((Rand() & 1) && v.size() >= 2) {
            for (int x: v) {
                (Rand() & 1 ? v1 : v2).push_back(x);
            }
            gen_conq(a, b, v1);
            gen_conq(a, b, v2);
        } else {
            int k = Rand() % v.size();
            for (int i = 0; i < k; i ++) {
                v1.push_back(v[i]);
            }
            for (int i = k + 1; i < v.size(); i ++) {
                v2.push_back(v[i]);
            }
            gen_conq(a, v[k], v1);
            gen_conq(v[k], b, v2);
        }
    };

    vector<int> v;
    for (int i = 2; i <= N - 1; i ++) {
        v.push_back(i);
    }
    e.clear();
    gen_conq(1, N, v);

    while (e.size() < M) {
        int x, y;
        do {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
        } while (x >= y);
        e.push_back(make_pair(x, y));
    }
    gen_write();
}
void gen_line(int N_, int M_) {
    N = N_;
    M = N - 1;
    A = 1, B = N;

    e.clear();
    for (int i = 2; i <= N; i ++) {
        e.push_back(make_pair(i - 1, i));
    }
    gen_write();
}
void gen_star(int N_, int M_) {
    N = N_;
    M = N - 2 << 1;
    A = 1, B = N;

    for (int i = 2; i <= N - 1; i ++) {
        e.push_back(make_pair(1, i));
        e.push_back(make_pair(i, N));
    }
    gen_write();
}
void gen_bad(int N_, int M_) {
    N = N_, M = M_;
    do {
        A = Rand() % N + 1;
        B = Rand() % N + 1;
    } while (A == B);
    set<pair<int,int>> es;
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (i < N) {
            x = i + 1;
            y = Rand() % (x - 1) + 1;
        } else {
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (x == y || es.count(make_pair(x, y)));
        }
        e.push_back(make_pair(x, y));
        es.insert(make_pair(x, y));
        es.insert(make_pair(y, x));
    }
    gen_write();
}


int main() {
    gen_good(10, 20);
    gen_line(1000, 999);
    gen_star(1000, 1996);
    for (int i = 1; i <= 5; i ++) {
        gen_good(1000, 2000);
    }
    for (int i = 1; i <= 2; i ++) {
        gen_bad(1000, 2000);
    }
    return 0;
}