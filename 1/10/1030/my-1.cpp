#include <cstdio>
#include <cstring>
#include <algorithm>
#include <functional>

typedef long long int64;

const int MAX_K = 1000 + 5;
const int MAX_LEN = 20 + 5;

int K;
int64 a[MAX_K];

int main() {
    static char buffer[MAX_LEN];
    static char format[MAX_LEN];
    while (scanf("%lld", &a[0]) == 1) {
        sprintf(buffer, "%lld", a[0]);
        int len = strlen(buffer);
        sprintf(format, "%%0%dlld", len);
        for (int K = 1; ; K ++) {
            sprintf(buffer, format, a[K - 1]);
            int64 aMax, aMin;
            std::sort(buffer, buffer + len);
            sscanf(buffer, "%lld", &aMin);
            std::sort(buffer, buffer + len, std::greater < int > ());
            sscanf(buffer, "%lld", &aMax);
            a[K] = aMax - aMin;
            int i;
            for (i = 0; i < K; i ++) {
                if (a[K] == a[i]) {
                    break;
                }
            }
            if (i < K) {
                for (int j = i; j < K; j ++) {
                    printf("%lld", a[j]);
                    if (j + 1 < K) {
                        printf(" ");
                    }
                }
                printf("\n");
                break;
            }
        }
    }
    return 0;
}