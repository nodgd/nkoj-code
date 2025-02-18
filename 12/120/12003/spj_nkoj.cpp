#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, fin), rp = rb, *rp ++) : *rp ++;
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

const int MAX_N = 300000 + 5;

int N, M, K, fath[MAX_N];
struct Edge {
    int x, y;
    bool operator < (const Edge &t) const {
        return x < t.x || x == t.x && y < t.y;
    }
    bool operator == (const Edge &t) const {
        return x == t.x && y == t.y;
    }
} em[MAX_N], ek[MAX_N], e[MAX_N];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    N = read_int(), M = read_int(), K = read_int();
    for (int i = 1; i <= M; i ++) {
        em[i].x = read_int(), em[i].y = read_int();
    }
    for (int i = 1; i <= K; i ++) {
        ek[i].x = read_int(), ek[i].y = read_int();
    }
    sort(em + 1, em + 1 + M);
    sort(ek + 1, ek + 1 + K);

    for (int i = 1; i < N; i ++) {
        if (fscanf(fout, "%d%d", &e[i].x, &e[i].y) != 2 ||
            e[i].x < 0 || e[i].x >= N || e[i].y < 0 || e[i].y >= N || e[i].x == e[i].y) {
            quitf(0, "invalid output, read failed");
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    sort(e + 1, e + N);

    for (int i = 0; i < N; i ++) {
        fath[i] = i;
    }
    for (int i = 1; i < N; i ++) {
        if (fath[e[i].x] != e[i].x) {
            quitf(0, "wrong answer, multiply out edge");
        }
        if (get_fath(e[i].y) == e[i].x) {
            quitf(0, "wrong answer, exists circle");
        }
        fath[e[i].x] = e[i].y;
    }

    for (int j = 1, i = 1; j <= M; j ++) {
        for (; i < N && e[i] < em[j]; i ++);
        if (em[j] < e[i]) {
            quitf(0, "wrong answer, loss some required edge");
        }
    }
    for (int j = 1, i = 1; j <= K; j ++) {
        for (; i < N && e[i] < ek[j]; i ++);
        if (e[i] == ek[j]) {
            quitf(0, "wrong answer, include some illegal edge");
        }
    }
    quitf(1, "ok");
    return 0;
}