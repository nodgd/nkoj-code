#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 80000 + 5;

int N, M;
int a[MAX_N];

int get_pos(int s) {
    for (int i = 1; i <= N; i ++) {
        if (a[i] == s) {
            return i;
        }
    }
    fprintf(stderr, "get_pos error\n");
    return -1;
}
void rotate(int s, int t) {
    int tmp = a[s], d = s < t ? 1 : -1;
    for (int i = s; i != t; i += d) {
        a[i] = a[i + d];
    }
    a[t] = tmp;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d" ,&a[i]);
    }
    for (; M --; ) {
        char op[20];
        int u, v;
        scanf("%s%d", op, &u);
        if (op[0] == 'T') {
            rotate(get_pos(u), 1);
        } else if (op[0] == 'B') {
            rotate(get_pos(u), N);
        } else if (op[0] == 'I') {
            int p = get_pos(u);
            scanf("%d", &v);
            rotate(p, p + v);
        } else if (op[0] == 'A') {
            int p = get_pos(u);
            printf("%d\n", p - 1);
        } else {
            printf("%d\n", a[u]);
        }
    }
    return 0;
}