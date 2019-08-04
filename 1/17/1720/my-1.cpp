#include <iostream>
using namespace std;
int main() {
    int m;
    cin >> m;
    if (m % 2 == 0) {
        m --;
    }
    while (m >= 3) {
        int flag = 1;
        for (int i = 2; i * i <= m ; i ++) {
            if (m % i == 0) {
                flag = 0;
                break;
            }
        }
        if (flag) {
            for (int i = 2; i * i <= m - 2; i ++) {
                if ((m - 2) % i == 0) {
                    flag = 0;
                    break;
                }
            }
            if (flag) {
                break;
            }
        }
        m -= 2;
    }
    cout << m - 2 << " " << m << endl;
    return 0;
}