#include <bits/stdc++.h>

using namespace std;

void answer_1(int a) {
    printf("%d %d %d %d\n", a, a * 5, a * 7, a * 11);
}

void answer_2(int a) {
    printf("%d %d %d %d\n", a, a * 11, a * 19, a * 29);
}

int main() {
    int x;
    scanf("%d", &x);
    if (x % 29 == 0) answer_2(x / 29);
    if (x % 19 == 0) answer_2(x / 19);
    if (x % 11 == 0) answer_1(x / 11);
    if (x % 11 == 0) answer_2(x / 11);
    if (x % 7 == 0) answer_1(x / 7);
    if (x % 5 == 0) answer_1(x / 5);
    answer_1(x);
    answer_2(x);
    return 0;
}