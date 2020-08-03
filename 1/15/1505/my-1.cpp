#include <bits/stdc++.h>

using namespace std;

int N, L;
int ha[105];
char s[105][10005];

void get_smallest(char s0[]) {
    static char t[20005];
    for (int i = 1; i <= L; i ++) {
        t[i + L] = t[i] = s0[i];
    }
    int i = 1, j = 2, k = 0;
    while (i <= L && j <= L && k <= L) {
        for (; k <= L && t[i + k] == t[j + k]; k ++);
        if (t[i + k] > t[j + k]) {
            swap(i, j);
        }
        if (k < L) {
            j += (j += k + 1) == i;
            k = 0;
        }
    }
    for (j = 1; j <= L; j ++) {
        s0[j] = t[i + j - 1];
    }
}

int main() {
    scanf("%d%d", &N, &L);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", s[i] + 1);
    }
    for (int i = 1; i <= N; i ++) {
        get_smallest(s[i]);
        for (int j = 1; j <= L; j ++) {
            ha[i] = (ha[i] * 233ll + (s[i][j] - '0' + 1)) % (453 << 21 | 1);
        }
    }
    sort(ha + 1, ha + 1 + N);
    int ans = unique(ha + 1, ha + 1 + N) - ha - 1;
    printf("%d\n", ans);
    return 0;
}