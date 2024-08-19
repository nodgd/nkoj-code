#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(11353);
int pid;
char fn[1000];

typedef unsigned long long u64;

namespace STD {
    int k;
    typedef long long ll;
    ll ksm(ll x,int y){
        ll res=1;
        for(;y;y>>=1,x=x*x)if(y&1)res=res*x;
        return res;
    }
    ll h0(ll x){
        return (x&1?1:x)^(x>>1&1);
    }
    ll h1(ll x){
        if(x<2)return 0;
        return h1(x-1>>1)^h0(x>>1);
    }
    ll s(ll r,ll d){
        if(d>=2*r+2)d%=2*r+2;
        if(d>r)return h0(r)^s(r,d-r-1);
        if(!(k&1))return h0(r)^h0(r-(d>>1)-1)^h1(r-1)^h1(r-(d+1>>1)-1);
        if(!d)return r;
        return r^h0(d-1);
    }
    ll S(ll x){
        if(!x)return 0;
        if(!(k&1))return h1(x);
        return h0(x)^((x&7)&&(x&7)<5?1:0);
    }
    ll calc(ll x){
        if(k==1)return h0(x);
        ll r=pow(x,1.0/k);
        while(ksm(r,k)>x)--r;
        while(ksm(r+1,k)<=x)++r;
        return S(r-1)^s(r,x-ksm(r,k));
    }
}

void gen_one(int sumN, int rngK, int powA, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int Kl = rngK / 10, Kr = rngK % 10;
    vector<int> n;
    while (sumN) {
        int N = min(Rand() % sumN, Rand() % sumN) + 1;
        if (pid == 4) N = 2;
        n.push_back(N);
        sumN -= N;
    }
    int T = n.size();

    fprintf(f, "%d %d\n", T, Kr);
    STD::k = Kr;
    for (int tid = 0; tid < T; tid ++) {
        int N = n[tid];
        int ans = Rand() % 7 > 0;
        fprintf(f, "%d\n", N);
        u64 sg = 0;
        u64 A = (1ull << powA) - 1;
        if (ans == 0 && Kr == 2 && powA == 60) A = (1ull << 36) - 1;
        for (int i = 1; i <= N; i ++) {
            u64 a = Rand() & A;
            if (i < N) {
                sg ^= STD::calc(a);
            } else if (ans == 0) {
                if (Kr == 1) {
                    for (u64 t = sg - 4; t <= sg + 4; t ++) {
                        if (STD::calc(t) == sg) {
                            a = t;
                            break;
                        }
                    }
                } else {
                    int rd = 0;
                    do {
                        a = Rand() % A;
                        if (++ rd > 1e7) break;
                    } while (sg != STD::calc(a));
                }
            }
            fprintf(f, "%llu%c", a, i < N ? ' ' : '\n');
        }
        fflush(f);
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);

    sprintf(fn, "data/%d.out", pid);
}

int main() {
    gen_one(1e5, 11, 60, "");
    gen_one(1e5, 25, 16, "");
    gen_one(1e5, 25, 22, "");
    gen_one(1e3, 23, 32, "");
    gen_one(1e3, 25, 32, "A");

    gen_one(1e5, 22, 60, "A");
    gen_one(1e5, 33, 60, "A");
    gen_one(1e3, 22, 32, "A");
    gen_one(1e3, 33, 32, "");
    gen_one(1e5, 15, 60, "");
}