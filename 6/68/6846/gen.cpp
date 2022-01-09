#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 100000 + 5;

mt19937_64 Rand;
int T, N;
i64 P, B, C, s1, s2;
i64 a[MAX_N];
int V;
i64 v[MAX_N];
int fa[MAX_N];

namespace akioi {
    typedef long long ll;
    ll p, w;
    ll mul(ll x,ll y)
    {
        ll res=0;
        for(;y;y>>=1,x=(x+x)%p)
            if(y&1)res=(res+x)%p;
        return res;
    }
    ll Pow(ll x,ll y)
    {
        ll res=1;
        for(;y;y>>=1,x=mul(x,x))
            if(y&1)res=mul(res,x);
        return res;
    }
    struct Complex
    {
        ll x,y;
        Complex(){}
        Complex(ll _x,ll _y):x(_x),y(_y){}
    };
    inline Complex operator * (const Complex &a,const Complex &b)
    {
        return Complex((mul(a.x,b.x)+mul(mul(a.y,b.y),w))%p,(mul(a.x,b.y)+mul(a.y,b.x))%p);
    }
    inline Complex Pow(Complex &a,ll b)
    {
        Complex res=Complex(1,0);
        for(;b;b>>=1,a=a*a)
            if(b&1)res=res*a;
        return res;
    }
    ll find(ll n)
    {
        if(!n)return 0;
        ll a;
        while(1)
        {
            a=rand()%p;
            w=(mul(a,a)-n+p)%p;
            if(Pow(w,(p-1)/2)==p-1)break;
        }
        Complex res=Complex(a,1);
        res=Pow(res,(p+1)/2);
        return res.x;
    }
    bool check(ll P, ll A, ll B) {
        p = P;
        ll det=(mul(A,A)-B*4%p+p)%p;
        if(Pow(det,(p-1)/2)!=p-1)
        {
            det=find(det);
            s1=mul((-A+det+p)%p,Pow(2,p-2));
            s2=mul((-A-det+p+p)%p,Pow(2,p-2));
            return 1;
        } else {
            return 0;
        }
    }
}

bool is_prime(i64 p) {
    if (p < 2 || p > 2 && (~p & 1)) {
        return 0;
    }
    for (i64 i = 3; i * i <= p; i += 2) {
        if (p % i == 0) {
            return 0;
        }
    }
    return 1;
}
i64 gen_prime() {
    i64 X = 1e16;
    if (T == 1) X = 1e5;
    if (T == 2) return 998244353;
    if (T == 3) return 1000000007;
    if (T == 4) X = 1e12;
    if (T == 11) return 19491001;
    while (1) {
        i64 p = X - Rand() % (X / 10);
        if (is_prime(p)) {
            return p;
        }
    }
}

int main() {
    Rand.seed(6846);
    for (T = 1; T <= 11; T ++) {
        N = T == 5 ? 5000 : 100000;
        P = gen_prime();
        while (1) {
            B = Rand() % P;
            C = Rand() % (P - 1) + 1;
            if (akioi::check(P, B, C) ^ (T == 9)) break;
        }
        printf("T=%d, P=%lld, B=%lld,C=%lld\n", T, P, B, C);
        V = 0;
        if (T != 9) {
            for (int i = 1; i <= 100; i ++) {
                i64 x = Rand() % (P - 1) + 1;
                x *= i > 1;
                i64 y1 = akioi::mul(x, s1);
                i64 y2 = akioi::mul(x, s2);
                v[++ V] = x;
                v[++ V] = y1;
                v[++ V] = y2;
            }
        } else {
            v[++ V] = 0;
        }
        if (T == 5 || T == 7) V = 21;
        for (int i = 1; i <= N; i ++) {
            if (Rand() % 5 == 0) {
                a[i] = Rand() % P;
            } else {
                a[i] = v[Rand() % V + 1];
            }
            if (T == 8) {
                a[i] = v[Rand() % 100 + 1];
            }
        }
        for (int i = 2; i <= N; i ++) {
            if (T == 6) {
                fa[i] = i - 1;
            } else if (T == 7) {
                fa[i] = i >> 1;
            } else {
                fa[i] = 
                i <= N * 0.25 ? i >> 1 :
                i <= N * 0.50 ? i - 1 :
                i <= N * 0.75 ? i - 1 - Rand() % 10 :
                Rand() % (i - 1) + 1;
            }
        }

        static char fn[100];
        sprintf(fn, "data/%d.in", T);
        FILE *f = fopen(fn, "wb");
        fprintf(f, "%d %lld %lld %lld\n", N, P, B, C);
        for (int i = 1; i <= N; i ++) {
            assert(0 <= a[i] && a[i] < P);
            fprintf(f, "%lld%c", a[i], i < N ? ' ' : '\n');
        }
        for (int i = 2; i <= N; i ++) {
            fprintf(f, "%d%c", fa[i], i < N ? ' ' : '\n');
        }
        fclose(f);
    }
    return 0;
}