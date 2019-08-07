#include <cstdio>
#include <cstring>

const int MAX_LEN = 100 + 5;
const int Z = 26;
const int MAX_Z = Z + 5;
const int INF = 999999999;

char w[MAX_LEN];
int cnt[MAX_Z];

bool isPrime(int t) {
    if (t < 2 || (t > 2 && (~ t & 1))) {
        return false;
    }
    for (int i = 3; i * i <= t; i += 2) {
        if (t % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    scanf("%s", w + 1);
    int len = strlen(w + 1);
    for (int i = 1; i <= len; i ++) {
        cnt[w[i] - 'a'] ++;
    }
    int cMin = INF;
    int cMax = - INF;
    for (int i = 0; i < Z; i ++) {
        if (cnt[i] != 0 && cMin > cnt[i]) {
            cMin = cnt[i];
        }
        if (cnt[i] != 0 && cMax < cnt[i]) {
            cMax = cnt[i];
        }
    }
    if (isPrime(cMax - cMin)) {
        printf("Lucky Word\n");
        printf("%d\n", cMax - cMin);
    } else {
        printf("No Answer\n");
        printf("0\n");
    }
    return 0;
}