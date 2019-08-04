#include <iostream>

using namespace std;

const int MAX_N = 10000000 + 5;
const int MAX_P = 1000000 + 5;
const int MAX_T = 100000 + 5;

int N;
bool is_prime[MAX_N];
int prime[MAX_P];
int prime_count;
int ans_cnt[MAX_N];
long long ans_sum[MAX_N];

int T, n[MAX_T];

int main() {
    cin >> T;
    N = 10;
    for (int i = 1; i <= T; i ++) {
        cin >> n[i];
        N = N < n[i] ? n[i] : N;
    }
    for (int i = 2; i <= N; i ++) {
        is_prime[i] = true;
    }
    prime_count = 0;
    for (int i = 2; i <= N; i ++) {
        if (is_prime[i]) {
            prime[++ prime_count] = i;
        }
        for (int j = 1; j <= prime_count && i * prime[j] <= N; j ++) {
            is_prime[i * prime[j]] = false;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
    ans_cnt[1] = 1;
    ans_sum[1] = 1;
    for (int i = 2; i <= N; i ++) {
        ans_cnt[i] = ans_cnt[i - 1] + (is_prime[i] ? 1 : 0);
        ans_sum[i] = ans_sum[i - 1] + (is_prime[i] ? i : 0);
    }
    for (int i = 1; i <= T; i ++) {
        cout << ans_cnt[n[i]] << " " << ans_sum[n[i]] << endl;
    }
    return 0;
}