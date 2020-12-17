#include <cstdio>
#include <iostream>

inline int rint () {
	int x = 0, f = 1; char s = getchar ();
	for ( ; s < '0' || '9' < s; s = getchar () ) f = s == '-' ? -f : f;
	for ( ; '0' <= s && s <= '9'; s = getchar () ) x = x * 10 + ( s ^ '0' );
	return x * f;
}

template<typename Tp>
inline void wint ( Tp x ) {
	if ( x < 0 ) putchar ( '-' ), x = -x;
	if ( 9 < x ) wint ( x / 10 );
	putchar ( x % 10 ^ '0' );
}

const int MAXN = 1e5;
int X, n, r[MAXN + 5];

int main(int argc, char* argv[])
{
    if (argc == 3) {
        freopen(argv[1], "r", stdin);
        freopen(argv[2], "wb", stdout);
    }
	X = rint (), n = rint ();
	for ( int i = 1; i <= n; ++ i ) r[i] = rint ();
	int ubound = X, lbound = 0, cur = 0, tid = 1, side = -1;
	for ( int q = rint (), t, a; q --; ) {
		t = rint (), a = rint ();
		for ( ; tid <= n && r[tid] <= t; side *= -1, ++ tid ) {
			lbound = std::min ( X, std::max ( 0, lbound + side * ( r[tid] - r[tid - 1] ) ) );
			ubound = std::min ( X, std::max ( 0, ubound + side * ( r[tid] - r[tid - 1] ) ) );
			cur += side * ( r[tid] - r[tid - 1] );
		}
		int clb = std::min ( X, std::max ( 0, lbound + side * ( t - r[tid - 1] ) ) );
		int cub = std::min ( X, std::max ( 0, ubound + side * ( t - r[tid - 1] ) ) );
		int sum = cur + side * ( t - r[tid - 1] );
		wint ( std::min ( cub, std::max ( clb, sum + a ) ) ), putchar ( '\n' );
	}
	return 0;
}