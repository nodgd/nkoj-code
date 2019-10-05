#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

typedef long long i64;


void run1() {
    static int N;
    static i64 ans;
    static int a[MAX_N];
    static bool used[MAX_N];
    function<void(int)> dfs = [&] (int i) {
        if (i > N) {
            if (abs(a[1] - a[N]) != 1 && abs(a[1] - a[N]) != N - 1) {
                ans ++;
            }
        }
        int t = i > 1 ? a[i - 1] : N + 2;
        for (int j = 1; j <= N; j ++) {
            if (!used[j] && abs(j - t) != 1 && abs(j - t) != N - 1) {
                used[j] = true;
                a[i] = j;
                dfs(i + 1);
                used[j] = false;
            }
        }
    };
    for (N = 0; N <= 13; N ++) {
        if (N <= 1) {
            ans = 1;
        } else {
            for (int i = 1; i <= N; i ++) {
                used[i] = false;
            }
            ans = 0;
            dfs(1);
        }
        printf("ans[%d] = %lld;\n", N, ans);
    }
}

void run2() {
    static int ans[MAX_N];
    //首尾算相邻，但1,n不算差为1
    // ans[0] = 1;
    // ans[1] = 1;
    // ans[2] = 0;
    // ans[3] = 0;
    // ans[4] = 0;
    // ans[5] = 10;
    // ans[6] = 60;
    // ans[7] = 462;
    // ans[8] = 3920;
    // ans[9] = 36954;
    // ans[10] = 382740;
    // ans[11] = 4327510;
    // ans[12] = 53088888;
    // ans[13] = 702756210;
    //queue2
    // ans[0]=1;
    // ans[1]=1;
    // ans[2]=0;
    // ans[3]=0;
    // ans[4]=2;
    // ans[5]=14;
    // ans[6]=90;
    // ans[7]=646;
    // ans[8]=5242;
    // ans[9]=47622;
    // ans[10]=479306;
    // ans[11]=5296790;
    // ans[12]=63779034;
    // ans[13]=831283558;
    //首尾算相邻，1,n算差1
    ans[0] = 1;
    ans[1] = 1;
    ans[2] = 0;
    ans[3] = 0;
    ans[4] = 0;
    ans[5] = 8;
    ans[6] = 30;
    ans[7] = 276;
    ans[8] = 2478;
    ans[9] = 24848;
    ans[10] = 269334;
    ans[11] = 3158620;
    ans[12] = 39917966;
    ans[13] = 541589688;

    int n = 13, r = 1;

    static i64 f[MAX_N][MAX_N];
    static int a[MAX_N], b[MAX_N];
    bool ans_flag = false;
    for (int i = 0; i <= n; i ++) {
        f[0][i] = ans[i];
    }
    function<void(int)> dfs = [&] (int k) {
        if (k > r) {
            for (int i = r; i <= n; i ++) {
                if (f[r][i]) {
                    return;
                }
            }
            printf("r = %d: ", r);
            for (int i = 1; i <= r; i ++) {
                printf("(%d n + %d),", a[i], b[i]);
            }
            printf("\n");
            ans_flag = true;
            return;
        }
        for (int aa = -2; aa <= 2; aa ++) {
            for (int bb = -6; bb <= 6; bb ++) {
                a[k] = aa;
                b[k] = bb;
                for (int i = k; i <= n; i ++) {
                    f[k][i] = f[k - 1][i] + (aa * i + bb) * f[0][i - k];
                }
                dfs(k + 1);
                if (ans_flag) {
                    return;
                }
            }
        }
    };
    for (r = 1; r <= 5; r ++) {
        dfs(1);
        if (ans_flag) {
            break;
        }
    }
    


}

int main() {
    // run1();
    run2();

    return 0;
}
