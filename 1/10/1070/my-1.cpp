#include <cstdio>

using namespace std;

int A;
int B;
int C;
int vis[21 * 21];
int visC;

void dfs(int a, int b, int c) {
    if (vis[a * 21 + b]) {
        return;
    }
    vis[a * 21 + b] = true;
    //printf("dfs(%d, %d, %d)\n", a, b, c);
    if (a == 0) {
        visC |= 1 << c;
    }
    if (a < A) {
        if (b > 0) {
            if (A - a >= b) {
                dfs(a + b, 0, c);
            } else {
                dfs(A, a + b - A, c);
            }
        }
        if (c > 0) {
            if (A - a >= c) {
                dfs(a + c, b, 0);
            } else {
                dfs(A, b, a + c - A);
            }
        }
    }
    if (b < B) {
        if (a > 0) {
            if (B - b >= a) {
                dfs(0, a + b, c);
            } else {
                dfs(a + b - B, B, c);
            }
        }
        if (c > 0) {
            if (B - b >= c) {
                dfs(a, b + c, 0);
            } else {
                dfs(a, B, b + c - B);
            }
        }
    }
    if (c < C) {
        if (a > 0) {
            if (C - c >= a) {
                dfs(0, b, a + c);
            } else {
                dfs(a + c - C, b, C);
            }
        }
        if (b > 0) {
            if (C - c >= b) {
                dfs(a, 0, b + c);
            } else {
                dfs(a, b + c - C, C);
            }
        }
    }
}


int main() {
    scanf("%d%d%d", &A, &B, &C);
    visC = 0;
    dfs(0, 0, C);
    for (int i = 0; i <= C; i ++) {
        if (visC >> i & 1) {
            printf("%d ", i);
        }
    }
    printf("\n");
    return 0;
}