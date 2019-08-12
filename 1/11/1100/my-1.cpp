#include <iostream>

using namespace std;

const int MAX_N = 10000 + 5;

int n;
int m;
int p[MAX_N];

int main() {
    cin >> n;
    m = 0;
    for (int i = 1, a; i <= n; i ++) {
        cin >> a;
        bool flag = a >= 2;
        for (int j = 2; j * j <= a && flag; j ++) {
            if (a % j == 0) {
                flag = false;
            }
        }
        if (flag) {
            p[++ m] = a;
        }
    }
    for (int i = 1; i <= m - 1; i ++) {
        bool flag = false;
        for (int j = 1; j <= m - i; j ++) {
            if (p[j] < p[j + 1]) {
                int t = p[j];
                p[j] = p[j + 1];
                p[j + 1] = t;
                flag = true;
            }
        }
        if (!flag) {
            break;
        }
    }
    for (int i = 1; i <= m; i ++) {
        cout << p[i] << " ";
    }
    cout << endl;
    return 0;
}