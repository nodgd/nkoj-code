#include <bits/stdc++.h>

using namespace std;

typedef unsigned int u32;

// s ^= s << a | b;
u32 backward4(u32 a, u32 b, u32 t) {
    u32 s = 0;
    for (int i = 0; i <= 31; i ++) {
        s |= ((s << a | b) ^ t) & 1u << i;
    }
    assert((s ^ (s << a | b)) == t);
    return s;
}
// s ^= s >> a & b;
u32 backward3(u32 a, u32 b, u32 t) {
    u32 s = 0;
    for (int i = 31; i >= 0; i --) {
        s |= ((s >> a & b) ^ t) & 1u << i;
    }
    assert((s ^ (s >> a & b)) == t);
    return s;
}
// s += s << a & b;
u32 backward2(u32 a, u32 b, u32 t) {
    u32 s = 0;
    for (int i = 0; i <= 31; i ++) {
        s |= t - (s << a & b) & 1u << i;
    }
    assert(s + (s << a & b) == t);
    return s;
}
// s += s >> a & b;
u32 backward1(u32 a, u32 b, u32 t) {
    static u32 f[1 << 17];
    memset(f, -1, sizeof(f));
    for (u32 s0 = 0; s0 < 1u << 16; s0 ++) {
        f[s0 + (s0 >> a & b)] = s0;
    }
    for (u32 s1 = 0; s1 < 1u << 16; s1 ++) {
        u32 t0 = t - (s1 << 16) - (s1 << 16 >> a & b);
        if (0 <= t0 && t0 < 1u << 17 && ~f[t0]) {
            u32 s = s1 << 16 | f[t0];
            if (s + (s >> a & b) == t) {
                return s;
            }
        } 
    }
    return 0;
}

int main() {
    u32 a1, b1, a2, b2, a3, b3, a4, b4, s;
    scanf("%u%u%u%u%u%u%u%u%u", &a1, &b1, &a2, &b2, &a3, &b3, &a4, &b4, &s);
    s = backward4(a4, b4, s);
    s = backward3(a3, b3, s);
    s = backward2(a2, b2, s);
    s = backward1(a1, b1, s);
    printf("%u\n", s);
    return 0;
}