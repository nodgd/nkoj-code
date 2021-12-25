#include <bits/stdc++.h>
#include <ext/rope>

using namespace std;
using namespace __gnu_cxx;

typedef long long i64;
typedef __int128_t i128;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int() {
    i64 x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

int main() {
    rope<int> sg(100, 1);
    sg = sg.substr(5) + sg.substr(0, 5);
    sg.push_back(sg.size());
    cout << sg[5];


    // for (int T = read_int(); T --; ) {
    //     i64 A = read_int(), B = read_int(), C = read_int();
    //     int N = read_int() - 1, sg = 0;
    //     i64 L = read_int(), R = read_int();
    //     vector<int> p;
    //     for (int i = 0; i < N; i ++) p.push_back(read_int());
    //     sort(p.begin(), p.end(), greater<i64>());
    //     int ym = ((i128)A * max(R, p[0]) + B) / C, y;
    //     vector<i64> x(1, 0);
    //     vector<rope<int>> f({rope<int>({0})});
    //     for (; (y = min(((i128)A * x.back() + B) / C, (i128)x.back())) <= ym; ) {
    //         i64 xr = 
    //         i64 xr[y] = ((i128)C * (y + 1) - B - 1) / A;
    //         f[y].append(f[y].size());
    //         for (; x.size() && x.back() <= xr; x.pop_back()) {
    //             int t = f.at((x.back() - (xt - f.size() + 1)) % f.size());
    //             printf("sg[%lld]=%d\n", x.back(), t);
    //             sg ^= f.at((x.back() - (xt - f.size() + 1)) % f.size());
    //         }
    //         int k = (xr - xt) % f.size();
    //         f[y + 1] = f[y].substr(k) + f[y].substr(0, k);
    //     }
    // 
    // }
    return 0;
}