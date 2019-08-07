#include <cstdio>
#include <algorithm>

using namespace std;

const int MAX_N = 50000 + 5;

int L, N, M;
int d[MAX_N];

bool check(int x) {
    int last_d = 0, count = 0;
    for (int i = 1; i <= N && count <= M; i ++) {
        if (d[i] - last_d < x) {
            count ++;
        } else {
            last_d = d[i];
        }
    }
    return count <= M;
}

int main() {
    scanf("%d%d%d", &L, &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &d[i]);
    }
    d[0] = 0;
    d[++ N] = L;
    sort(d, d + 1 + N);
    int l = 0, r = L;
    while (l < r) {
        int mid = l + r + 1 >> 1;
        if (check(mid)) {
            l = mid;
        } else {
            r = mid - 1;
        }
    }
    printf("%d\n", l);
    return 0;
}