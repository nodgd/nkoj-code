#include <bits/stdc++.h>

using namespace std;

#define C *(s=s==t?t=r+fread(r,1,99999,stdin),r:s)++
#define I(v) {for(;c<48;c=C);for(v=0;47<c;c=C)v=v*10+c-48;}
char r[99999],*s=r,*t=r,c;

typedef unsigned long long u64;
typedef unsigned int u32;

const int MAX_N = 100000 + 64 + 5;
int N, Q, M;
pair<int, int> q[MAX_N];
char ans[MAX_N];

int main() {
    I(N);
    for (int i = 1; i <= 64; i ++) {
        if (q[i].first == 0) {
            q[i].first = 0x7fffffff;
        }
        q[i].second = i;
    }
    for (int i = 1, x, y; i <= N; i ++) {
        I(x); I(y);
        x = x < y ? y : x;
        q[y].first = min(q[y].first, x - 1);
    }
    I(Q);
    Q += 64;
    for (int i = 65; i <= Q; i ++) {
        I(q[i].first);
        M = max(M, q[i].first);
        q[i].second = i;
    }
    Q ++;
    q[Q].first = M;
    q[Q].second = 0x40000000;
    sort(q + 1, q + 1 + Q);
    
    {
        register u64 S = 0, T = 0;
        register pair<int, int>* k = q;
        register int i = 0;
        Q ++;
        while (++ k != q + Q) {
            if (!(k->second & 0x40000000)) {
                register u32 j = k->first - i >> 4;
                while (j --) {
                    S = S << 1 | (bool)(~S & T);
                    S = S << 1 | (bool)(~S & T);
                    S = S << 1 | (bool)(~S & T);
                    S = S << 1 | (bool)(~S & T);
                    S = S << 1 | (bool)(~S & T);
                    S = S << 1 | (bool)(~S & T);
                    S = S << 1 | (bool)(~S & T);
                    S = S << 1 | (bool)(~S & T);
                    
                    S = S << 1 | (bool)(~S & T);
                    S = S << 1 | (bool)(~S & T);
                    S = S << 1 | (bool)(~S & T);
                    S = S << 1 | (bool)(~S & T);
                    S = S << 1 | (bool)(~S & T);
                    S = S << 1 | (bool)(~S & T);
                    S = S << 1 | (bool)(~S & T);
                    S = S << 1 | (bool)(~S & T);
                }
                j = k->first - i & 15;
                while (j --) {
                    S = S << 1 | (bool)(~S & T);
                }
                if (k->second > 64) {
                    ans[k->second] = '0' + (S & 1);
                } else {
                    T |= 1ull << k->second - 1;
                }
                i = k->first;
            } else {
                break;
            }
        }
    }
    printf("%s\n", ans + 65);
    return 0;
}