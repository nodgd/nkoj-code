#include <cstdio>

using namespace std;

const int MAX_M = 100 + 5;

int M, K;
int a[MAX_M];
int start_page[MAX_M];

bool check(int x) {
    int y = 0, c = 1;
    for (int i = 1; i <= M && c <= K; i ++) {
        if (y + a[i] <= x) {
            y += a[i];
        } else {
            c ++; 
            y = a[i];
        }
    }
    return c <= K;
}

int main() {
    scanf("%d%d", &M, &K);
    int l = 0, r = 0;
    for (int i = 1; i <= M; i ++) {
        scanf("%d", &a[i]);
        l = l < a[i] ? a[i] : l;
        r += a[i];
    }
    while (l < r) {
        int mid = l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    int ans = l;
    int k = K, y = 0;
    for (int i = M; i >= 1; i --) {
        if (y + a[i] <= ans) {
            y += a[i];
        } else {
            y = a[i];
            start_page[k] = i + 1;
            k --;
        }
    }
    for (; k >= 1; k --) {
        start_page[k] = 1;
    }
    start_page[K + 1] = M + 1;
    for (int i = 1; i <= K; i ++) {
        printf("%d %d\n", start_page[i], start_page[i + 1] - 1);
    }
    return 0;
}