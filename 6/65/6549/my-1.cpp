#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

void answer_1(long long a) {
    printf("%lld %lld %lld %lld\n", a, a * 5, a * 7, a * 11);
}

void answer_2(long long a) {
    printf("%lld %lld %lld %lld\n", a, a * 11, a * 19, a * 29);
}

int main() {
    long long T, x;
    scanf("%lld", &T);
    while (T --) {
        scanf("%lld", &x);
        printf("4\n");
        if (x % 29 == 0) answer_2(x / 29);
        if (x % 19 == 0) answer_2(x / 19);
        if (x % 11 == 0) answer_1(x / 11);
        if (x % 11 == 0) answer_2(x / 11);
        if (x % 7 == 0) answer_1(x / 7);
        if (x % 5 == 0) answer_1(x / 5);
        answer_1(x);
        answer_2(x);
    }
    return 0;
}