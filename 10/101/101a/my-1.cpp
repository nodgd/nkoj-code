// 多测是因为原题https://www.codechef.com/problems/UNQMODE?tab=statement

#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int T, N, A, M;
int a[MAX_N], av[MAX_N], cnt1[MAX_N], cnt2[MAX_N];
long long ans;

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d", &N);
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &a[i]);
            av[i] = a[i];
        }
        sort(av + 1, av + 1 + N);
        A = unique(av + 1, av + 1 + N) - av - 1;
        for (int i = 1; i <= A; i ++) {
            cnt1[i] = 0;
        }
        for (int i = 1; i <= N; i ++) {
            a[i] = lower_bound(av + 1, av + 1 + A, a[i]) - av;
            M = max(M, ++ cnt1[a[i]]);
        }
        ans = N;
        for (int k = 2; k <= M; k ++) {
            for (int i = 1; i <= A; i ++) {
                cnt1[i] = 0, cnt2[i] = 0;
            }
            int l1 = 1, l2 = 1, c = 0;
            for (int r = 1; r <= N; r ++) {
                cnt1[a[r]] ++, cnt2[a[r]] ++;
                if (cnt1[a[r]] > k) {
                    for (; l1 < r && cnt1[a[r]] > k; l1 ++) {
                        cnt1[a[l1]] --;
                    }
                } else if (cnt1[a[r]] == k && ++ c == 2) {
                    for (; l1 < r && c == 2; l1 ++) {
                        c -= cnt1[a[l1]] == k;
                        cnt1[a[l1]] --;
                    }
                }
                for (; l2 < r && cnt2[a[r]] == k; l2 ++) {
                    cnt2[a[l2]] --;
                }
                if (c == 1) {
                    ans += l2 - l1;
                }
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}