#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300 + 5;
const int MAX_E = 100000 + 5;

int N, E, ans;
int fath[MAX_N];
struct Edge {
    int x, y, z;
} e[MAX_E];

int get_fath(int i) {
    return i == fath[i] ? i : fath[i] = get_fath(fath[i]);
}
int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        int z;
        scanf("%d", &z);
        e[++ E] = (Edge) {i, N + 1, z};
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            int z;
            scanf("%d", &z);
            if (i < j) {
                e[++ E] = (Edge) {i, j, z};
            }
        }
    }
    sort(e + 1, e + 1 + E, [] (const Edge &a, const Edge &b) {
        return a.z < b.z;
    });
    for (int i = 1; i <= N + 1; i ++) {
        fath[i] = i;
    }
    for (int i = 1; i <= E; i ++) {
        int x = get_fath(e[i].x);
        int y = get_fath(e[i].y);
        if (x != y) {
            ans += e[i].z;
            fath[x] = y;
        }
    }
    printf("%d\n", ans);
    return 0;
}