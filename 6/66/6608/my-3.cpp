#include <bits/stdc++.h>

using namespace std;

typedef unsigned int u32;
typedef unsigned short u16;

void permu(int n, u32 a[]) {
}

const int MAX_N = 6666 + 5;
const int MAX_N2 = 6666 * 6666 + 5;

u32 a[MAX_N2];
u16 pos[MAX_N2][2];
u16 cr[MAX_N], cc[MAX_N];

int main() {
    u32 n;
    register u32 x = 19260817, y;
    scanf("%u%u", &n, &y);
    for (register u32 i = 0, n2 = n * n; i < n2; i ++) {
        x ^= y >> 11;
        y ^= x >> 15 << 17;
        x ^= (y & 0xabcdef) + 20200308;
        register u32 j = (x ^ ~y) & i;
        a[i] = a[j];
        a[j] = i;
    }
    fprintf(stderr, "clock=%u\n", clock());
    y = 0;
    for (u32 i = 0; i < n; i ++) {
        for (register u32 j = 0; j < n; j ++, y ++) {
            pos[a[y]][0] = i;
            pos[a[y]][1] = j;
        }
    }
    y = 0;
    for (register u32 i = 0, n2 = n * n; i < n2; i ++) {
        y += ++ cr[pos[i][0]] + ++ cc[pos[i][1]] == n + 1;
    }
    printf("%u\n", y);
    fprintf(stderr, "clock=%u\n", clock());
    return 0;
}