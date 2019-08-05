#include <iostream>

using namespace std;

const int MAX_N = 100000 + 5;

int N;
long long T;
long long x[MAX_N];

int main() {
    cin >> N >> T;
    for (int i = 1; i <= N; i ++) {
        int p, v;
        cin >> p >> v;
        x[i] = p + T * v;
    }
    int ans = 1;
    long long y = x[N];
    for (int i = N - 1; i >= 1; i --) {
        if (y > x[i]) {
            y = x[i];
            ans ++;
        }
    }
    cout << ans << endl;
    return 0;
}