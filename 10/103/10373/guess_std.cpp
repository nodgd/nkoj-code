#include <bits/stdc++.h>
#include "guess.h"

using namespace std;

typedef long long i64;
typedef __int128_t i128;

i128 __lcm(i128 a, i128 b) {
    return a / __gcd(a, b) * b;
}

void guess(int subtask_id, int N) {
    vector<int> A(N);

    // a[1]~a[4]: 10 ask
    i64 lcm_abc = ask_lcm(1, 2, 3);
    i64 lcm_abd = ask_lcm(1, 2, 4);
    i64 lcm_acd = ask_lcm(1, 3, 4);
    i64 lcm_bcd = ask_lcm(2, 3, 4);
    // printf("! %lld %lld %lld %lld\n", lcm_abc, lcm_abd, lcm_acd, lcm_bcd);

    i64 gcd_ab = ask_gcd(1, 2);
    i64 gcd_ac = ask_gcd(1, 3);
    i64 gcd_ad = ask_gcd(1, 4);
    i64 gcd_bc = ask_gcd(2, 3);
    i64 gcd_bd = ask_gcd(2, 4);
    i64 gcd_cd = ask_gcd(3, 4);
    // printf("! %lld %lld %lld %lld %lld %lld\n", gcd_ab, gcd_ac, gcd_ad, gcd_bc, gcd_bd, gcd_cd);

    i64 gcd_abc = __gcd(gcd_ab, gcd_ac);
    i64 gcd_abd = __gcd(gcd_ab, gcd_ad);
    i64 gcd_acd = __gcd(gcd_ac, gcd_ad);
    i64 gcd_bcd = __gcd(gcd_bc, gcd_bd);
    // printf("! %lld %lld %lld %lld\n", gcd_abc, gcd_abd, gcd_acd, gcd_bcd);

    i64 abc = lcm_abc / gcd_abc * gcd_ab * gcd_ac * gcd_bc;
    i64 abd = lcm_abd / gcd_abd * gcd_ab * gcd_ad * gcd_bd;
    i64 acd = lcm_acd / gcd_acd * gcd_ac * gcd_ad * gcd_cd;
    i64 bcd = lcm_bcd / gcd_bcd * gcd_bc * gcd_bd * gcd_cd;
    // printf("! %lld %lld %lld %lld\n", abc, abd, acd, bcd);

    i128 abcd = __lcm(abc, abd) * gcd_cd;
    A[0] = abcd / bcd;
    A[1] = abcd / acd;
    A[2] = abcd / abd;
    A[3] = abcd / abc;
    // printf("! %d %d %d %d\n", A[0], A[1], A[2], A[3]);

    // a[i]: 3 ask
    for (int i = 5; i <= N; i ++) {
        i64 x = A[0], y = A[1];
        i64 gcd_xy = __gcd(x, y);
        i64 gcd_xi = ask_gcd(1, i);
        i64 gcd_yi = ask_gcd(2, i);
        i64 gcd_xyi = __gcd(gcd_xy, gcd_xi);
        i64 lcm_xyi = ask_lcm(1, 2, i);
        i64 xyi = lcm_xyi / gcd_xyi * gcd_xy * gcd_xi * gcd_yi;
        A[i - 1] = xyi / (x * y);
        // printf("! a[%d]=%d\n", i, A[i - 1]);
    }
    answer(A);
}