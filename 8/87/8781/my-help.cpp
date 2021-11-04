#include <bits/stdc++.h>

using namespace std;

typedef unsigned int u32;

u32 a1, b1, a2, b2, a3, b3, a4, b4, t;

u32 random(u32 s) {
    printf("%10u  ", s);
    s += s >> a1 & b1;
    printf("%10u  ", s);
    s += s << a2 & b2;
    printf("%10u  ", s);
    s ^= s >> a3 & b3;
    printf("%10u\n", s);
    s ^= s << a4 | b4;
    return s;
}

int main() {
    scanf("%u%u%u%u%u%u%u%u", &a1, &b1, &a2, &b2, &a3, &b3, &a4, &b4);
    u32 s = 56789;
    s = random(s);
    printf("%u\n", s);
    return 0;
}