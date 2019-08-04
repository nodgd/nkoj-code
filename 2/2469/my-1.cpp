#include <iostream>

using namespace std;

const int MAX_N = 100000000 + 5;
const int MAX_P = 10000000 + 5;

int n;
bool is_prime[MAX_N];
int prime[MAX_P];
int prime_count;

int main() {
    cin >> n;
    for (int i = 2; i <= n; i ++) {
        is_prime[i] = true;
    }
    prime_count = 0;
    for (int i = 2; i <= n; i ++) {
        if (is_prime[i]) {
            prime[++ prime_count] = i;
        }
        for (int j = 1; j <= prime_count && i * prime[j] <= n; j ++) {
            is_prime[i * prime[j]] = 0;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
    cout << prime_count << endl;
    return 0;
}