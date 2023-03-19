#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int T, N;
int cnt[233];
char s[MAX_N];

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%s", s + 1);
        N = strlen(s + 1);
        for (int i = 1; i <= N; i ++) {
            cnt[s[i] - 'a'] ++;
        }
        int l = 1, r = N, k = 0;
        for (; l <= r; ) {
            for (; k < 26 && !cnt[k]; k ++);
            if (l == r) {
                s[l] = 'a' + k;
                cnt[k] --;
                break;
            } else if (cnt[k] >= 2) {
                s[l ++] = 'a' + k;
                s[r --] = 'a' + k;
                cnt[k] -= 2;
            } else {
                char A = 'a' + k;
                cnt[k] --;
                for (; k < 26 && !cnt[k]; k ++);
                if (cnt[k] + 1 < r - l + 1) {
                    s[l ++] = 'a' + k;
                    cnt[k] --;
                    s[r --] = A;
                    for (int i = l; i <= r; i ++) {
                        for (; k < 26 && !cnt[k]; k ++);
                        s[i] = 'a' + k;
                        cnt[k] --;
                    }
                } else {
                    for (; l + 1 < r;) {
                        for (; k < 26 && !cnt[k]; k ++);
                        s[l ++] = 'a' + k;
                        s[r --] = 'a' + k;
                        cnt[k] -= 2; 
                    }
                    for (; k < 26 && !cnt[k]; k ++);
                    if (l < r) {
                        s[l] = 'a' + k;
                        s[r] = A;
                        cnt[k] --;
                    } else {
                        s[r] = A;
                    }
                }
                break;
            }
        }
        printf("%s\n", s + 1);
        for (int i = 0; i <= N + 1; i ++) {
            s[i] = 0;
        }
        for (int i = 0; i < 233; i ++) {
            cnt[i] = 0;
        }
    }
    return 0;
}