#include <cstdio>
#include <cstring>

using namespace std;

const int MAX_LEN = 100 + 5;

char a[MAX_LEN];
int cnt[26];

bool is_prime(int x) {
    if (x < 2) {
        return false;
    }
    for (int i = 2; i * i <= x; i ++) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    scanf("%s", a);
    int A = strlen(a);
    for (int i = 0; i < A; i ++) {
        cnt[a[i] - 'a'] ++;
    }
    int maxc = -999999999;
    int minc = 999999999;
    for (int i = 0; i < 26; i ++) {
        if (cnt[i] > 0) {
            maxc = maxc < cnt[i] ? cnt[i] : maxc;
            minc = minc > cnt[i] ? cnt[i] : minc;
        }
    }
    if (is_prime(maxc - minc)) {
        printf("Lucky Word\n%d\n", maxc-minc);
    } else {
        printf("No Answer\n0\n");
    }
    return 0;
}