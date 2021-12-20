#include <bits/stdc++.h>
using namespace std;
typedef unsigned int u32;
int main() {
    u32 n = (1u << 10) - 1;
    u32 ans = 1;
    for (u32 i = 1; i < n;) {
        printf("%10u    %10s\n", i, bitset<10>(ans).to_string().c_str());
        i += 2, ans = ans * i & n;
    }
}