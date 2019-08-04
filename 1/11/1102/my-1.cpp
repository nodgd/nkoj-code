#include <iostream>

using namespace std;

const int MAX_N = 100 + 5;
const int MAX_M = 100000 + 5;

int n, x[MAX_N], y[MAX_N];
int m;
bool is_prime[MAX_M];
int prime[MAX_M];
int prime_count;

int main() {
    cin >> n;
    m = 10;
    for (int i = 1; i <= n; i ++) {
        cin >> x[i] >> y[i];
        m = m < y[i] ? y[i] : m;
    }
    for (int i = 2; i <= m; i ++) {
        is_prime[i] = true;
    }
    for (int i = 2; i <= m; i ++) {
        if (is_prime[i]) {
            prime[++ prime_count] = i;
        }
        for (int j = 1; j <= prime_count && i * prime[j] <= m; j ++) {
            is_prime[i * prime[j]] = false;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
    for (int i = 1; i <= n; i ++) {
        for (int j = x[i]; j <= y[i]; j ++) {
            if (is_prime[j]) {
                cout << j << " ";
            }
        }
        cout << endl;
    }
    return 0;
}