#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int subtask, seed;
int N, p[MAX_N];
int deg[MAX_N];
struct Edge {
    int x, y;
} e[MAX_N];

void gen_prise() {
    if (subtask == 1) {
        if (seed % 10 == 1) {
            for (int i = 1; i <= N; i ++) p[i] = 1;
        } else {
            exit(0);
        }
    } else if (subtask == 4 || subtask == 7) {
        if (seed % 10 == 1) {
            for (int i = 1; i <= N; i ++) p[i] = rand() % 2;
        } else if (seed % 10 == 2) {
            for (int i = 1; i <= N; i ++) p[i] = rand() % 20 > 0;
        } else if (seed % 10 == 3) {
            for (int i = 1; i <= N; i ++) p[i] = rand() % 20 == 0;
        } else {
            exit(0);
        }
    } else {
        int P = 1e9;
        if (seed % 10 == 1) {
            for (int i = 1; i <= N; i ++) {
                p[i] = (rand() << 15 ^ rand()) % (P + 1);
            }
        } else if (seed % 10 == 2) {
            for (int i = 1, k; i <= N; i ++) {
                p[i] = (rand() << 15 ^ rand()) % (P + 1);
                for (k = 0; rand() % 4 == 0; k ++);
                p[i] >>= k;
            }
        } else if (seed % 10 == 3) {
            for (int i = 1, k; i <= N; i ++) {
                p[i] = (rand() << 15 ^ rand()) % (P + 1);
                for (k = 10; rand() % 4 == 0; k --);
                p[i] >>= k;
            }
        } else {
            exit(0);
        }
    }
}

void gen_chain() {
    for (int i = 2; i <= N; i ++) {
        int x = i;
        int y = i - 1;
        e[i - 1] = (Edge) {x, y};
    }
}
void gen_star() {
    for (int i = 2; i <= N; i ++) {
        int x = i;
        int y = 1;
        e[i - 1] = (Edge) {x, y};
    }
}
void gen_binary() {
    for (int i = 2; i <= N; i ++) {
        int x = i;
        int y = i >> 1;
        e[i - 1] = (Edge) {x, y};
    }
}
void gen_random() {
    for (int i = 2; i <= N; i ++) {
        int x = i; 
        int y = (rand() << 15 ^ rand()) % (i - 1) + 1;
        e[i - 1] = (Edge) {x, y};
    }
}
void gen_thin() {
    for (int i = 2; i <= N; i ++) {
        int x = i;
        int y = i - 1 - rand() % 10;
        y = max(y, 1);
        e[i - 1] = (Edge) {x, y};
    }
}
void gen_manychain(int len = 5) {
    for (int i = 2; i <= N; i ++) {
        int x = i;
        int y = x - 1;
        if ((rand() << 15 ^ rand()) % len == 0) y = 1;
        e[i - 1] = (Edge) {x, y};
    }
}
void gen_mix() {
    for (int i = 2; i <= N; i ++) {
        int x = i;
        int y = i >> 1;
        if (i > N * 0.25) y = i - 1;
        if (i > N * 0.50) y = rand() % 5 + 1;
        if (i > N * 0.75) y = (rand() << 15 ^ rand()) % (i - 1) + 1;
        e[i - 1] = (Edge) {x, y};
    }
}
void gen_deg_10(int ty) {
    if (ty != 1 && ty != 2) exit(0);
    for (int i = 2, j = 1; i <= N; i ++) {
        if (ty == 1) {
            while (deg[j] >= 10 || rand() % 30 == 0) {
                j = (rand() << 15 ^ rand()) % (i - 1) + 1;
            }
        } else if (ty == 2) {
            while (deg[j] >= 10 || rand() % 30 == 0) {
                j = max(1, i - 1 - rand() % 40);
            }
        }
        int x = i, y = j;
        e[i - 1] = (Edge) {x, y};
        deg[x] ++, deg[y] ++;
    }
}
void gen_deg_odd() {
    if (N & 1) exit(0);
    e[1] = (Edge) {1, 2};
    deg[1] = deg[2] = 1;
    for (int i = 3; i <= N; i += 2) {
        int j = max(1, i - 1 - rand() % 10);
        if (i > N * 0.3) j = rand() % 5 + 1;
        if (i > N * 0.6) j = (rand() >> 15 ^ rand()) % (i - 1) + 1;
        e[i - 1] = (Edge) {i, j};
        e[i] = (Edge) {i + 1, j};
        deg[i] = deg[i + 1] = 1, deg[j] += 2;
    }
}
void gen_tree() {
    int s = seed / 10;

    if (subtask == 1) {
        if (s == 1) return gen_chain();
        if (s == 2) return gen_star();
        if (s == 3) return gen_mix();
    }
    if (subtask == 2 || subtask == 4 || subtask == 5 || subtask == 6) {
        if (s == 1) return gen_chain();
        if (s == 2) return gen_star();
        if (s == 3) return gen_random();
        if (s == 4) return gen_manychain();
    }
    if (subtask == 3) {
        if (s == 1) return gen_chain();
        if (s == 2) return gen_binary();
        if (s == 3) return gen_thin();
        if (s == 4) return gen_deg_10(1);
        if (s == 5) return gen_deg_10(2);
    }
    if (subtask == 7 || subtask == 10) {
        if (s == 1) return gen_chain();
        if (s == 2) return gen_star();
        if (s == 3) return gen_random();
        if (s == 4) return gen_binary();
        if (s == 5) return gen_thin();
        if (s == 6) return gen_deg_10(2);
        if (s == 7) return gen_manychain(50);
        if (s == 8) return gen_manychain(5000);
        if (s == 9) return gen_mix();
    }
    if (subtask == 8) {
        if (s == 1) return gen_chain();
        if (s == 2) return gen_manychain(5);
        if (s == 3) return gen_manychain(50);
        if (s == 4) return gen_manychain(500);
        if (s == 5) return gen_manychain(5000);
    }
    if (subtask == 9) {
        if (s == 1) return gen_deg_odd();
        if (s == 2) return gen_deg_odd();
    }
    exit(0);
}

void gen_write() {
    static int v[MAX_N];
    for (int i = 1; i <= N; i ++) v[i] = i;
    if (seed / 100 == 1) {
        if (subtask == 8) {
            random_shuffle(v + 2, v + N + 1);
            random_shuffle(v + 2, v + N + 1);
            random_shuffle(v + 2, v + N + 1);
            random_shuffle(v + 2, v + N + 1);
            random_shuffle(v + 2, v + N + 1);
        } else {
            random_shuffle(v + 1, v + N + 1);
            random_shuffle(v + 1, v + N + 1);
            random_shuffle(v + 1, v + N + 1);
            random_shuffle(v + 1, v + N + 1);
            random_shuffle(v + 1, v + N + 1);
        }
        for (int i = 1; i < N; i ++) {
            if (rand() % 2) swap(e[i].x, e[i].y);
        }
        random_shuffle(e + 1, e + N);
        random_shuffle(e + 1, e + N);
        random_shuffle(e + 1, e + N);
        random_shuffle(e + 1, e + N);
        random_shuffle(e + 1, e + N);
    }
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", p[v[i]], i < N ? ' ' : '\n');
    }
    for (int i = 1; i < N; i ++) {
        printf("%d %d\n", v[e[i].x], v[e[i].y]);
    }
}

int main(int argc, char* argv[]) {
    subtask = atoi(argv[1]);
    N = atoi(argv[2]);
    seed = atoi(argv[3]);

    srand((seed * 1024 ^ N ^ subtask * 1234567) % 19260817);
    for (int i = 1; i < 1e8 * subtask; i += rand());

    gen_prise();
    gen_tree();
    gen_write();
    return 0;
}