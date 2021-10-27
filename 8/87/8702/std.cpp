#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 5;

int row[N], col[N];
int s[N][N];

int main(int argc, char* argv[]) {
    if (argc == 3) {
        freopen(argv[1], "r", stdin);
        freopen(argv[2], "wb", stdout);
    }
    int n, m, k;
    scanf("%d%d%d", &n, &m, &k);
    while(k--) {
        int x, y;
        scanf("%d%d", &x, &y);
        s[x][y] = 1;
        row[x] = y;
        col[y] = x;
    }
    long long sum = 0, tot = 0, sx = 0, sy = 0;
    for(int i = 1; i <= n; ++i) {
        for(int j = 1; j <= m; ++j) {
            if(s[i][j] == 0) {
                sx += i;
                ++tot;
                sum += tot*i - sx;
            }
        }
    }
    tot = 0;
    for(int j = 1; j <= m; ++j) {
        for(int i = 1; i <= n; ++i) {
            if(s[i][j] == 0) {
                sy += j;
                ++tot;
                sum += tot*j - sy;
            }
        }
    }
    sum *= 2;
    int pre = 0, L = 0, R = 0;
    for(int i = 1; i <= n; ++i) {
        if(row[i] == 0) {
            pre = L = R = 0;
            continue;
        }
        if(row[i] > pre) {
            L += row[i] - 1;
            R = m - row[i];
        }else {
            L = row[i] - 1;
            R += m - row[i];
        }
        sum += 4 * L * R;
        pre = row[i];
    }
    pre = L = R = 0;
    for(int i = 1; i <= m; ++i) {
        if(col[i] == 0) {
            pre = L = R = 0;
            continue;
        }
        if(col[i] > pre) {
            L += col[i] - 1;
            R = n - col[i];
        }else {
            L = col[i] - 1;
            R += n - col[i];
        }
        sum += 4 * L * R;
        pre = col[i];
    }
    // long long cnt = tot*tot;
    // long long g = __gcd(sum, cnt);
    // printf("%lld/%lld\n", sum/g, cnt/g);
    printf("%lld\n", sum);
    return 0 ;
}
