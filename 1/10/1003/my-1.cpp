#include <iostream>
using namespace std;
const int MAX_N = 5000 + 5;
int n, ma[MAX_N], ch[MAX_N];
int main() {
    cin >> n;
    for (int i = 1; i <= n; i ++) {
        cin >> ma[i];
    }
    for (int i = 1; i <= n; i ++) {
        cin >> ch[i];
    }
    for (int i = 2; i <= n; i ++) {
        int m = ma[i], c = ch[i], j;
        for (j = i - 1; j >= 1 && (ma[j] < m || (ma[j] == m && ch[j] < c)); j --) {
            ma[j + 1] = ma[j];
            ch[j + 1] = ch[j];
        }
        ma[j + 1] = m;
        ch[j + 1] = c;
    }
    for (int i = 1; i <= n; i ++) {
        cout << ma[i] << " " << ch[i] << endl;
    }
    return 0;
}