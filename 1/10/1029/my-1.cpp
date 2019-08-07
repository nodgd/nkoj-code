#include <cstdio>

int A, B;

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
    scanf("%d%d", &A, &B);
    //1 - 99
    if (A <= 5 && 5 <= B) {
        printf("%d\n", 5);
    }
    if (A <= 7 && 7 <= B) {
        printf("%d\n", 7);
    }
    if (A <= 11 && 11 <= B) {
        printf("%d\n", 11);
    }
    //100 - 999
    if (100 <= B && A <= 999) {
        for (int i1 = 1; i1 <= 9; i1 ++) {
            for (int i2 = 0; i2 <= 9; i2 ++) {
                int t = i1 * 101 + i2 * 10;
                if (isPrime(t) && A <= t && t <= B) {
                    printf("%d\n", t);
                }
            }
        }
    }
    //10000 - 99999
    if (10000 <= B && A <= 99999) {
        for (int i1 = 1; i1 <= 9; i1 ++) {
            for (int i2 = 0; i2 <= 9; i2 ++) {
                for (int i3 = 0; i3 <= 9; i3 ++) {
                    int t = i1 * 10001 + i2 * 1010 + i3 * 100;
                    if (isPrime(t) && A <= t && t <= B) {
                        printf("%d\n", t);
                    }
                }
            }
        }
    }
    //1000000 - 9999999
    if (1000000 <= B && A <= 9999999) {
        for (int i1 = 1; i1 <= 9; i1 ++) {
            for (int i2 = 0; i2 <= 9; i2 ++) {
                for (int i3 = 0; i3 <= 9; i3 ++) {
                    for (int i4 = 0; i4 <= 9; i4 ++) {
                        int t = i1 * 1000001 + i2 * 100010 + i3 * 10100 + i4 * 1000;
                        if (isPrime(t) && A <= t && t <= B) {
                            printf("%d\n", t);
                        }
                    }
                }
            }
        }
    }
    return 0;
}