#include <bits/stdc++.h>

using namespace std;

int A, B, C;
int H, W;
char s[405][405];
const static char t[6][6] = {
    "+-+  ",
    "|.|/ ",
    "+-+.+",
    " /./|",
    "  +-+",
};

int main() {
    scanf("%d%d%d", &A, &B, &C);
    H = B + C << 1, W = A + B << 1;
    for (int i = 0; i <= H; i ++) {
        for (int j = 0; j <= W; j ++) {
            s[i][j] = '.';
        }
    }
    auto print_one = [] (int x, int y, int z) {
        int i0 = y + z << 1, j0 = x + y << 1;
        for (int i = 0; i < 5; i ++) {
            for (int j = 0; j < 5; j ++) {
                if (t[i][j] != ' ') {
                    s[i0 + i][j0 + j] = t[i][j];
                }
            }
        }
    };
    for (int x = 0; x < A; x ++) {
        for (int y = B - 1; y >= 0; y --) {
            for (int z = 0; z < C; z ++) {
                if (x == A - 1 || y == 0 || z == C - 1) {
                    print_one(x, y, z);
                }
            }
        }
    }
    for (int i = H; i >= 0; i --) {
        printf("%s\n", s[i]);
    }
    return 0;
}