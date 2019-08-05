#include <cstdio>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M;
int s[MAX_N];

bool binary_search(int x) {
    int l = 0, r = N;
    while (l < r) {
        int m = (l + r) / 2;
        if (s[m] < x) {
            l = m + 1;
        } else {
            r = m;
        }
    }
    return s[l] == x;
}

int main() {
    scanf("%d%d", &N, &M);
    s[0] = 0;
    for (int i = 1; i <= N; i ++) {
        int a;
        scanf("%d", &a);
        s[i] = s[i - 1] + a;
    }
    int ans = 0;
    for (int i = 1; i <= N; i ++) {
        if (s[i] >= M && binary_search(s[i] - M)) {
            ans ++;
        }
    }
    printf("%d\n", ans);
    return 0;
}