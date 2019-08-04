#include <cstdio>
#include <ctime>

using namespace std;

const int MAX_N = 20000 + 5;
const int P = 1000000007;

int f[MAX_N];

int main() {
    int N;
    //scanf("%d", &N);
    N = 20000;
    f[0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = N; j >= i; j --) {
            f[j] = (f[j] + f[j - i]) % P;
        }
    }
    printf("%d\n", f[N]);
    printf("time = %d\n", clock());
    return 0;
}