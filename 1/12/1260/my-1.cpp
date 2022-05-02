#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;
const int MAX_M = 20000 + 5;

int N, M;
struct Edge {
    int x, y, z;
} e[MAX_M];
int fath[MAX_N], ans;

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].z);
    }
    sort(e + 1, e + 1 + M, [] (const Edge &a, const Edge &b) {
        return a.z < b.z;
    });
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    for (int i = 1; i <= M; i ++) {
        int x = get_fath(e[i].x);
        int y = get_fath(e[i].y);
        if (x != y) {
            fath[x] = y;
            ans = e[i].z;
        }
    }
    printf("%d\n", ans);
    return 0;
}