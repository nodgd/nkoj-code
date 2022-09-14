#include <bits/stdc++.h>
using ull = unsigned long long;

const ull R = 998244353;
const ull N = 1000000007;

const ull X = 4915446; // N'
const ull Y = 320946142; // R ^ 2 mod N
const ull Z = 996491785301655553; // R ^ -1 mod (2 ^ 64)

ull reduce(ull T) { return (T + T % R * X % R * N) * Z; }

ull f(ull A, ull B)
{
	A = reduce(A * Y);
	B = reduce(B * Y);
	ull C = A * B;
	C = reduce(C);
	C = reduce(C);
	C = reduce(C * Y);
	C = reduce(C);
	return C;
}

int main()
{
	auto add = [&](auto a, auto b, auto c) { std::cout << "add " << a << " " << b << " " << c << "\n"; };
	auto mul = [&](auto a, auto b, auto c) { std::cout << "mul " << a << " " << b << " " << c << "\n"; };
	auto rem = [&](auto a, auto b) { std::cout << "rem " << a << " " << b << "\n"; };
	
	auto work = [&](auto V)
	{
		rem("O", V); // O = T % R
		mul("O", "O", X);  // O = T % R * X
		rem("O", "O"); // O = T % R * X % R
		mul("O", "O", N); // O = T % R * X % R * N
		add(V, V, "O"); // V = T + T % R * X % R * N
		mul(V, V, Z); // V = (T + T % R * X % R * N) * Z
	};
	
	std::cout << 6 * 6 + 4 << "\n";
	
	mul("A", "A", Y); work("A");
	mul("B", "B", Y); work("B");
	mul("C", "A", "B");
	work("C");
	work("C");
	mul("C", "C", Y); work("C");
	work("C");
}