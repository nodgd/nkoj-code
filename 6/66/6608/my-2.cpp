#include <bits/stdc++.h>

using namespace std;

unsigned int x = 19260817, y;	//y是读入的种子
inline unsigned int get() {
    x ^= y >> 11;
    y ^= x >> 15 << 17;
    x ^= (y & 0xabcdef) + 20200308;
    return x ^ ~y;
}
void permu(int n, unsigned int a[]) {	//n是读入的矩阵大小
    for (unsigned int i = 0; i < n * n; i ++) {
        unsigned int j = get() & i;
        a[i] = a[j];
        a[j] = i;
    }
}

const int MAX_N = 6666 + 5;
const int MAX_N2 = 6666 * 6666 + 5;

unsigned int n;
unsigned int a[MAX_N2];
unsigned short pos[MAX_N2][2];
unsigned short cr[MAX_N], cc[MAX_N];

int main() {
    scanf("%u%u", &n, &y);
    permu(n, a);
    fprintf(stderr, "clock=%u\n", clock());
    for (int i = 0, k = 0; i < n; i ++) {
        for (int j = 0; j < n; j ++, k ++) {
            pos[a[k]][0] = i;
            pos[a[k]][1] = j;
        }
    }
    unsigned int ans = 0;
    for (int i = 0; i < n * n; i ++) {
        ans += ++ cr[pos[i][0]] + ++ cc[pos[i][1]] == n + 1;
    }
    printf("%u\n", ans);
    fprintf(stderr, "clock=%u\n", clock());
    return 0;
}