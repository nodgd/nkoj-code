#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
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

using namespace std;

const int MAX_N = 500000 + 5;

int N;
int al[MAX_N], ar[MAX_N];
int bl[MAX_N], br[MAX_N];
// int LG, bl[MAX_N][22], br[MAX_N][22];
int f[MAX_N];

void init_falling() {
    map<int,int*> mp;
    for (int i = N; i >= 1; mp[al[i]] = &bl[i], mp[ar[i]] = &br[i], i --) {
        for (auto it = mp.lower_bound(al[i]); it != mp.end() && it->first < ar[i]; *(it->second) = i, it = mp.erase(it));
    }
    // for (LG = 0; 1 << LG + 1 <= N; LG ++);
    // for (int i = 1; i <= N; i ++) {
    //     for (int j = 1; j <= LG; j ++) {
    //         bl[i][j] = bl[bl[i][j - 1]][j - 1];
    //         br[i][j] = br[br[i][j - 1]][j - 1];
    //     }
    // }
}
void init_dp() {
    unordered_map<pair<int,int>, int> go;
    for (int i = 1; i <= N; i ++) {
        int il = bl[i], ir = br[i];
        f[il] ++, f[ir] ++;
        for (; il && ir && !go.count(make_pair(il, ir)); ) {
            il > ir ? il = br[il] : ir = bl[ir]
        }
        f[il = ir ? il : 0] --;
        go[make_pair(bl[i], br[i])] = il;
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        al[i] = read_int();
        ar[i] = read_int();
    }
    al[0] = 0, ar[0] = N * 2 + 1;
    
    init_falling();
    init_metting();
    for (int i = N; i >= 1; i --) {
        f[i] ++;
        f[bl[i]] += f[i];
        f[br[i]] += f[i];
    }

    



}