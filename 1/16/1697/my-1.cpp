#include <iostream>

using namespace std;

const int MAX_W = 30000 + 5;

int w[MAX_W];

int main() {
    int x, y, z, a, b, c;
    cin >> x >> y >> z >> a >> b >> c;
    for (int i = -a; i <= a; i ++) {
        for (int j = -b; j <= b; j ++) {
            for (int k = 0; k <= c and k <= c; k ++) {
                int t = x * i + y * j + z * k;
                if (t < 0) {
                    t = -t;
                }
                w[t] = 1;
            }
        }
    }
    for (int i = 0; i <= x * a + y * b + c * z; i ++) {
        if (w[i]) {
            cout << i << endl;
        }
    }
    return 0;
}