#include <iostream>

using namespace std;

const int MAX_N = 5000 + 5;

int n;
int L[MAX_N], W[MAX_N];
bool did[MAX_N];

int main() {
    cin >> n;
    for (int i = 1; i <= n; i ++) {
        cin >> L[i] >> W[i];
    }
    //插入排序：按L从大到小，L相等时按W从大到小
    for (int i = 2; i <= n; i ++) {
        int l = L[i], w = W[i], j;
        for (j = i - 1; j >= 1 && (L[j] < l || (L[j] == l && W[j] < w)); j --) {
            L[j + 1] = L[j];
            W[j + 1] = W[j];
        }
        L[j + 1] = l;
        W[j + 1] = w;
    }
    //贪心处理木棍
    int ans = 0;
    for (int i = 1; i <= n; i ++) {
        if (!did[i]) {
            ans ++;
            did[i] = true;
            int w = W[i];
            for (int j = i + 1; j <= n; j ++) {
                if (!did[j] && w >= W[j]) {
                    did[j] = true;
                    w = W[j];
                }
            }
        }
    }
    cout << ans << endl;
    return 0;
}