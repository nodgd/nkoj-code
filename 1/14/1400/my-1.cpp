#include <cstdio>
#include <algorithm>

using namespace std;

const int MAX_N = 500 + 5;

int N, M;
pair<int, int> a[MAX_N];
int n, b[MAX_N];

int main() {
    scanf("%d%d", &M, &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i].first);
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i].second);
    }
    sort(a + 1, a + 1 + N);
    n = 0;
    for (int i = 1, tim = 0; i <= N; i ++) {
        if (tim < a[i].first) {
            tim ++;
            b[++ n] = a[i].second;
        } else {
            nth_element(b + 1, b + 1, b + 1 + n);
            if (b[1] < a[i].second) {
                M -= b[1];
                b[1] = a[i].second;
            } else {
                M -= a[i].second;
            }
        }
    }
    M = M < 0 ? 0 : M;
    printf("%d\n", M);
    return 0;
}