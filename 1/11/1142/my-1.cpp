#include <iostream>

using namespace std;

const int MAX_L = 10000 + 5;

int L, M;
int tree[MAX_L];

int main() {
    cin >> L >> M;
    for (int j = 0; j <= L; j ++) {
        tree[j] = 1;
    }
    for (int i = 1; i <= M; i ++) {
        int l, r;
        cin >> l >> r;
        for (int j = l; j <= r; j ++) {
            tree[j] = 0;
        }
    }
    int ans = 0;
    for (int j = 0; j <= L; j ++) {
        ans += tree[j];
    }
    cout << ans << endl;
    return 0;
}