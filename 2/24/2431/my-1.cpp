#include <stdio.h>

using namespace std;

int main() {
    for (int i = 1; i < 100; i ++) {
        int k = i * i;
        if (1000 <= k && k <= 9999) {
            int a = k / 1000;
            int b = k / 100 % 10;
            int c = k / 10 % 10;
            int d = k % 10;
            if (a == b && c == d) {
                printf("%d\n", k);
            }
        }
    }
    return 0;
}