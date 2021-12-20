#include <cstdio>
#pragma GCC optimize("Ofast,no-stack-protector,unroll-loops,fast-math")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4.1,sse4.2,avx,popcnt,tune=native")
#include <immintrin.h>
#include <emmintrin.h>
#include <algorithm>
#include <ctime>
using namespace std;

////////////////////////////////////////////////////////////////

typedef unsigned int u32;
typedef __m128i u128;
u32 run_core_g4s8(u32 N_) {
    static u32 N = 1u, Ans = 1u;
    u32 n = N_ - N & ~31u;
    u32 m = n >> 2u;
	u128 y0 = _mm_set_epi32(1u, 1u, 1u, 1u);
	u128 y1 = _mm_set_epi32(1u, 1u, 1u, 1u);
	u128 y2 = _mm_set_epi32(1u, 1u, 1u, 1u);
	u128 y3 = _mm_set_epi32(1u, 1u, 1u, 1u);
	u128 x0 = _mm_set_epi32(N + m * 3u + 2u, N + m * 2u + 2u, N + m * 1u + 2u, N + m * 0u + 2u);
	u128 x1 = _mm_set_epi32(N + m * 3u + 4u, N + m * 2u + 4u, N + m * 1u + 4u, N + m * 0u + 4u);
	u128 x2 = _mm_set_epi32(N + m * 3u + 6u, N + m * 2u + 6u, N + m * 1u + 6u, N + m * 0u + 6u);
	u128 x3 = _mm_set_epi32(N + m * 3u + 8u, N + m * 2u + 8u, N + m * 1u + 8u, N + m * 0u + 8u);
	u128 dx = _mm_set_epi32(8u, 8u, 8u, 8u);
	for (u32 i = 0; i < m; i += 8u) {
		y0 = _mm_mullo_epi32(y0, x0), x0 = _mm_add_epi32(x0, dx);
		y1 = _mm_mullo_epi32(y1, x1), x1 = _mm_add_epi32(x1, dx);
		y2 = _mm_mullo_epi32(y2, x2), x2 = _mm_add_epi32(x2, dx);
		y3 = _mm_mullo_epi32(y3, x3), x3 = _mm_add_epi32(x3, dx);
	}
	y0 = _mm_mullo_epi32(y0, y1);
	y2 = _mm_mullo_epi32(y2, y3);
	y0 = _mm_mullo_epi32(y0, y2);
	Ans *= ((u32*)&y0)[0];
	Ans *= ((u32*)&y0)[1];
	Ans *= ((u32*)&y0)[2];
	Ans *= ((u32*)&y0)[3];
    for (N += n; N != N_; N += 2, Ans *= N);
    return Ans;
}

////////////////////////////////////////////////////////////////

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline u32 read_u32() {
    u32 x = 0;
    char ch = read_char();
    for (; ch < '0' || ch > '9'; ch = read_char());
    for (; ch >= '0' && ch <= '9'; ch = read_char()) x = x * 10 + (ch - '0');
    return x;
}
char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout), wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) write_flush();
}
inline void write_u32(u32 x) {
    if (x == 0) write_char('0');
    static char b[32], i;
    for (i = 1; x; x /= 10, i ++) b[i] = x % 10 + '0';
    for (i --; i; i --) write_char(b[i]);
}

////////////////////////////////////////////////////////////////

const int MAX_Q = 100000 + 5;

int Q;
u32 ans[MAX_Q];
pair<u32,int> n[MAX_Q];

u32 get_inv(u32 a) {
    u32 b = 0x7fffffff, c = 1u;
    for (; b; b >>= 1) {
        if (b & 1) c *= a;
        a *= a;
    }
    return c;
}

int main() {
    Q = read_u32();
    for (int i = 1; i <= Q; i ++) {
        u32 t = read_u32();
        if (t <= 0x7fffffffu) {
            n[i] = make_pair(t, i);
        } else if (t == 0xffffffffu) {
            n[i] = make_pair(1, i);
        } else {
            n[i] = make_pair(-t - 2, -i);
        }
    }
    sort(n + 1, n + 1 + Q);
    for (int i = 1; i <= Q; i ++) {
        u32 f = n[i].first;
        int s = n[i].second;
        u32 t = run_core_g4s8(f);
        if (s < 0) t = get_inv(f & 2 ? t : -t);
        ans[s > 0 ? s : -s] = t;
    }
    for (int i = 1; i <= Q; i ++) {
        write_u32(ans[i]), write_char('\n');
    }
    write_flush();
    fprintf(stderr, "clock=%u\n", (u32)clock());
    return 0;
}