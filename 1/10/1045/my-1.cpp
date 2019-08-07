#include <cstdio>
#include <utility>
#include <algorithm>

const int MAX_N = 200 + 5;
const int MAX_T = 40000 + 5;
const int INF = 999999999;

int N;
std::pair < int, int > a[MAX_N];
int sa[MAX_N];
int f[MAX_N][MAX_T];

template < typename Type > inline Type getMax(const Type & num1, const Type & num2) {
    return num1 < num2 ? num2 : num1;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        int A, B;
        scanf("%d%d", &A, &B);
        a[i].first = - B;
        a[i].second = - A;
    }
    std::sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        int A = - a[i].second;
        sa[i] = sa[i - 1] + A;
    }
    for (int i = 1; i <= N; i ++) {
        int A = - a[i].second;
        int B = - a[i].first;
        for (int t1 = 0; t1 <= sa[i]; t1 ++) {
            int t2 = sa[i] - t1;
            int tmpf = INF;
            if (t1 >= A) {
                int tmp = getMax(f[i - 1][t1 - A], t1 + B);
                if (tmpf > tmp) {
                    tmpf = tmp;
                }
            }
            if (t2 >= A) {
                int tmp = getMax(f[i - 1][t1], t2 + B);
                if (tmpf > tmp) {
                    tmpf = tmp;
                }
            }
            f[i][t1] = tmpf;
        }
    }
    int ans = INF;
    for (int t1 = 0; t1 <= sa[N]; t1 ++) {
        if (ans > f[N][t1]) {
            ans = f[N][t1];
        }
    }
    printf("%d\n", ans);
    return 0;
}