#include <bits/stdc++.h>

using namespace std;

namespace STD {
    typedef long long LL;
    LL gcd(LL a,LL b)
    {
        if (!b) return a;
        else return gcd(b,a%b);
    }
    void sim(LL &a,LL &b)
    {
        LL d=gcd(a,b);a/=d;b/=d;
    }
    void solve(LL a,LL b,LL c,LL d,LL &p,LL &q)
    {
        sim(a,b);sim(c,d);
        LL x=a/b+1,y=c/d+(c%d>0)-1;
        if (x<=y) p=x,q=1;
        else if (!a) p=1,q=d/c+1;
        else if (a<=b&&c<=d) solve(d,c,b,a,p,q),swap(p,q);
        else solve(a%b,b,c-d*(a/b),d,p,q),p+=q*(a/b);
    }
}

int main() {
    srand(time(0));
    for (int T = 1; T <= 10; T ++) {
        string fn = "data/data" + to_string(T) + ".in";
        freopen(fn.c_str(), "w", stdout);

        int N = 500;
        int ANS = T <= 2 ? 500 :
                  T <= 4 ? 100000 :
                  INT_MAX;
        printf("%d\n", N);
        while (N --) {
            int a, b, c, d;
            long long p, q;
            do {
                if (rand() % 10 == 0) {
                    a = (rand() << 15 | rand()) % (ANS / 3) + 1;
                    b = (rand() << 15 | rand()) % (ANS / 3) + 1;
                    c = (rand() << 15 | rand()) % (ANS / 3) + 1;
                    d = (rand() << 15 | rand()) % (ANS / 3) + 1;
                } else {
                    a = (rand() << 15 | rand()) % (ANS / 3) + 1;
                    b = (rand() << 15 | rand()) % (ANS / 3) + 1;
                    if (rand() % 2) {
                        b = a + 1 + rand() % 5;
                        if (rand() % 2) swap(a, b);
                    }
                    c = rand() % 5 + 1;
                    d = b + c, c += a;
                }
                if (1ll * b * c == 1ll * d * a) continue;
                if (1ll * b * c <= 1ll * d * a) swap(a, c), swap(b, d);
                STD::solve(a, b, c, d, p, q);
                if (p <= ANS && q <= ANS) break;
            } while (1);
            printf("%d %d %d %d\n", a, b, c, d);
        }
        fclose(stdin);
    }
    return 0;
}