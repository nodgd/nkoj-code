// O((logn)^3*loglogn)
#include<stdio.h>
#include<algorithm>
#include<iostream>
typedef unsigned int uint;
typedef unsigned long long ull;
namespace polynomial {
    inline uint getn(const uint n) {
        return 1u<<std::__lg(n-1)+1;
    }
    template<uint N,uint M>
    class allocator {
        private:
        uint a[M][N];
        uint *b[M];
        uint c;
        public:
        constexpr allocator():a{},b{},c(M) {
            for(uint i=0;i<M;i++) {
                b[i]=a[i];
            }
        }
        constexpr uint *allocate() {
            // assert(c);
            return b[--c];
        }
        constexpr void deallocate(uint *const x) {
            b[c++]=x;
        }
    };
    template<uint MOD>
    class residue {
        public:
        constexpr static uint plus(const uint &x,const uint &y) {
            if(x+y>=MOD) {
                return x+y-MOD;
            }
            return x+y;
        }
        constexpr static uint minus(const uint &x,const uint &y) {
            if(x<y) {
                return x-y+MOD;
            }
            return x-y;
        }
        constexpr static uint power(uint x,uint y) {
            uint s(1);
            while(y>0) {
                if(y&1) {
                    s=(ull)s*x%MOD;
                }
                x=(ull)x*x%MOD;
                y>>=1;
            }
            return s;
        }
    };
    template<>
    class residue<0> {
        public:
        constexpr static uint plus(const uint &x,const uint &y,const uint &MOD) {
            if(x+y>=MOD) {
                return x+y-MOD;
            }
            return x+y;
        }
        constexpr static uint minus(const uint &x,const uint &y,const uint &MOD) {
            if(x<y) {
                return x-y+MOD;
            }
            return x-y;
        }
        constexpr static uint power(uint x,uint y,const uint &MOD) {
            uint s(1);
            while(y>0) {
                if(y&1) {
                    s=(ull)s*x%MOD;
                }
                x=(ull)x*x%MOD;
                y>>=1;
            }
            return s;
        }
    };
    template<uint MOD,uint N>
    class binomial:public residue<MOD> {
        private:
        uint fac[N+5],ifac[N+5];
        public:
        using residue<MOD>::power;
        constexpr binomial() {
            fac[0]=1;
            for(int i=1;i<=N;i++) {
                fac[i]=(ull)fac[i-1]*i%MOD;
            }
            ifac[N]=power(fac[N],MOD-2);
            for(int i=N;i>=1;i--) {
                ifac[i-1]=(ull)ifac[i]*i%MOD;
            }
        }
        constexpr uint factorial(const int &n) const {
            return fac[n];
        }
        constexpr uint inverse_factorial(const int &n) const {
            return ifac[n];
        }
        constexpr uint binom(const int &n,const int &m) const {
            if(m<0||n<m) {
                return 0;
            }
            return (ull)fac[n]*ifac[m]%MOD*ifac[n-m]%MOD;
        }
    };
    template<uint MOD,uint N,uint M,allocator<1<<N,M> *A>
    class NTT:public residue<MOD> {
        static_assert(!(MOD-1&(1<<N)-1));
        private:
        uint w[1<<N|1];
        public:
        using residue<MOD>::plus;
        using residue<MOD>::minus;
        using residue<MOD>::power;
        constexpr NTT() {
            w[0]=1,w[1<<N]=power(3,MOD-1>>N+2);
            for(uint i=N;i;i--) {
                w[1<<i-1]=(ull)w[1<<i]*w[1<<i]%MOD;
            }
            for(uint i=1;i<1<<N;i++) {
                w[i]=(ull)w[i&i-1]*w[i&-i]%MOD;
            }
        }
        constexpr void DIF(uint *const f,const uint n) const {
            for(uint l=n>>1;l;l>>=1) {
                const uint *o(w);
                for(uint *i=f;i!=f+n;i+=l<<1) {
                    for(uint *j=i;j!=i+l;j++) {
                        const uint t((ull)*(j+l)**o%MOD);
                        *(j+l)=minus(*j,t),*j=plus(*j,t);
                    }
                    ++o;
                }
            }
        }
        constexpr void DIT(uint *const f,const uint n) const {
            for(uint l=1;l<n;l<<=1) {
                const uint *o(w);
                for(uint *i=f;i!=f+n;i+=l<<1) {
                    for(uint *j=i;j!=i+l;j++) {
                        const uint t(*(j+l));
                        *(j+l)=(ull)(*j-t+MOD)**o%MOD,*j=plus(*j,t);
                    }
                    ++o;
                }
            }
            std::reverse(f+1,f+n);
            const uint m(MOD-(MOD-1)/n);
            for(uint *i=f;i!=f+n;i++) {
                *i=(ull)*i*m%MOD;
            }
        }
        constexpr void multiply(uint *const f,const uint n,uint *const g,const uint m) const {
            const uint l(getn(n+m-1));
            DIF(f,l),DIF(g,l);
            for(uint i=0;i<l;i++) {
                f[i]=(ull)f[i]*g[i]%MOD;
            }
            DIT(f,l);
        }
        constexpr void _S_multiply(uint *const f,const uint n,const uint *const g,const uint m) const {
            const uint l(getn(n+m-1));
            uint *const h(A->allocate());
            std::copy(g,g+l,h);
            DIF(f,l),DIF(h,l);
            for(uint i=0;i<l;i++) {
                f[i]=(ull)f[i]*h[i]%MOD;
            }
            DIT(f,l);
            A->deallocate(h);
        }
        constexpr void _A_multiply(const uint *const f,const uint n,const uint *const g,const uint m,uint *const h) const {
            const uint l(getn(n+m-1));
            uint *const o(A->allocate());
            std::copy(f,f+l,h);
            std::copy(g,g+l,o);
            DIF(h,l),DIF(o,l);
            for(uint i=0;i<l;i++) {
                h[i]=(ull)h[i]*o[i]%MOD;
            }
            DIT(h,l);
            A->deallocate(o);
        }
        constexpr void multiply(uint *const f,uint *const g,const uint l) const {
            DIF(f,l),DIF(g,l);
            for(uint i=0;i<l;i++) {
                f[i]=(ull)f[i]*g[i]%MOD;
            }
            DIT(f,l);
        }
        constexpr void _S_multiply(uint *const f,const uint *const g,const uint l) const {
            uint *const h(A->allocate());
            std::copy(g,g+l,h);
            DIF(f,l),DIF(h,l);
            for(uint i=0;i<l;i++) {
                f[i]=(ull)f[i]*h[i]%MOD;
            }
            DIT(f,l);
            A->deallocate(h);
        }
        constexpr void _A_multiply(const uint *const f,const uint *const g,uint *const h,const uint l) const {
            uint *const o(A->allocate());
            std::copy(f,f+l,h);
            std::copy(g,g+l,o);
            DIF(h,l),DIF(o,l);
            for(uint i=0;i<l;i++) {
                h[i]=(ull)h[i]*o[i]%MOD;
            }
            DIT(h,l);
            A->deallocate(o);
        }
    };
    template<uint MOD,uint N,uint M,allocator<1<<N,M> *A>
    class MTT {
        private:
        NTT<469762049,N,M,A> a;
        NTT<998244353,N,M,A> b;
        NTT<1004535809,N,M,A> c;
        public:
        constexpr MTT():a(),b(),c() {}
        constexpr void _B_multiply(uint *const f,const uint n,const uint *const g,const uint m) const {
            uint *const h(A->allocate());
            std::fill(h,h+n+m-1,0);
            for(uint i=0;i<n;i++) {
                for(uint j=0;j<m;j++) {
                    h[i+j]=(h[i+j]+(ull)f[i]*g[j])%MOD;
                }
            }
            std::copy(h,h+n+m-1,f);
            A->deallocate(h);
        }
        inline void multiply(uint *const f,const uint n,uint *const g,const uint m) const {
            const uint l(getn(n+m-1));
            uint *const h(A->allocate());
            a._A_multiply(f,g,h,l);
            uint *const o(A->allocate());
            b._A_multiply(f,g,o,l);
            static ull t[1<<N];
            for(uint i=0;i<l;i++) {
                t[i]=h[i]+469762049ull*((o[i]-h[i]+998244353)*554580198ull%998244353);
            }
            A->deallocate(h);
            A->deallocate(o);
            c.multiply(f,g,l);
            for(uint i=0;i<l;i++) {
                f[i]=(t[i]+(469762049ull*998244353%MOD)*((f[i]-t[i]%1004535809+1004535809)*395249030ull%1004535809))%MOD;
            }
            A->deallocate(h);
        }
    };
    template<uint N,uint M,allocator<1<<N,M> *A>
    class MTT<0,N,M,A> {
        private:
        NTT<469762049,N,M,A> a;
        NTT<998244353,N,M,A> b;
        NTT<1004535809,N,M,A> c;
        public:
        int MOD;
        constexpr MTT():a(),b(),c(),MOD(0) {}
        constexpr MTT(const uint &__MOD):a(),b(),c(),MOD(__MOD) {}
        constexpr void set_modulus(const uint &__MOD) {
            MOD=__MOD;
        }
        constexpr void _B_multiply(uint *const f,const uint n,const uint *const g,const uint m) {
            uint *const h(A->allocate());
            std::fill(h,h+n+m-1,0);
            for(uint i=0;i<n;i++) {
                for(uint j=0;j<m;j++) {
                    h[i+j]=(h[i+j]+(ull)f[i]*g[j])%MOD;
                }
            }
            std::copy(h,h+n+m-1,f);
            A->deallocate(h);
        }
        inline void multiply(uint *const f,const uint n,uint *const g,const uint m) {
            const uint l(getn(n+m-1));
            uint *const h(A->allocate());
            a._A_multiply(f,g,h,l);
            uint *const o(A->allocate());
            b._A_multiply(f,g,o,l);
            static ull t[1<<N];
            for(uint i=0;i<l;i++) {
                t[i]=h[i]+469762049ull*((o[i]-h[i]+998244353)*554580198ull%998244353);
            }
            A->deallocate(h);
            A->deallocate(o);
            c.multiply(f,g,l);
            for(uint i=0;i<l;i++) {
                f[i]=(t[i]+(469762049ull*998244353%MOD)*((f[i]-t[i]%1004535809+1004535809)*395249030ull%1004535809))%MOD;
            }
            A->deallocate(h);
        }
    };
}
using namespace polynomial;
#define MOD 998244353u
#define MAXN 200u
#define MAXL (33-__builtin_clz(MAXN*MAXN))
#define MAXK (1<<MAXL)
#define MOD 998244353u
allocator<MAXK,1> alloc;
const NTT<MOD,MAXL,1,&alloc> ntt;
class poly {
    private:
    uint coef[MAXN*MAXN+5];
    uint len;
    public:
    constexpr poly():coef{},len(0) {}
    constexpr explicit poly(const uint &n):coef{},len(n) {}
    constexpr void clear() {
        __builtin_memset(coef,0,len*sizeof(uint));
        len=0;
    }
    constexpr uint size() const {
        return len;
    }
    constexpr void resize(const uint &n) {
        if(n<len) {
            __builtin_memset(coef+n,0,(len-n)*sizeof(uint));
        }
        len=n;
    }
    constexpr void shrink() {
        while(len&&!coef[len-1]) {
            --len;
        }
    }
    constexpr uint coefficient(const uint &n) const {
        return coef[n];
    }
    constexpr uint operator[](const uint &n) const {
        return coefficient(n);
    }
    constexpr uint &coefficient(const uint &n) {
        return coef[n];
    }
    constexpr uint &operator[](const uint &n) {
        return coefficient(n);
    }
    constexpr void set(const uint &n,const uint &x) {
        coef[n]=x;
    }
    constexpr poly &operator+=(const poly &x) {
        len=std::max(len,x.size());
        for(int i=0;i<len;i++) {
            coef[i]=residue<MOD>::plus(coef[i],x.coefficient(i));
        }
        return *this;
    }
    friend constexpr poly operator*(const poly &x,const poly &y) {
        if(__builtin_expect(x.size()==0||y.size()==0,0)) {
            return poly(0);
        }
        poly z(x.size()+y.size()-1);
        if((ull)x.len*y.len<=100000) {
            for(uint i=0;i<x.size();i++) {
                for(uint j=0;j<y.size();j++) {
                    z[i+j]=(z[i+j]+(ull)x[i]*y[j])%MOD;
                }
            }
        }
        else {
            ntt._A_multiply(x.coef,x.len,y.coef,y.len,z.coef);
        }
        return z;
    }
    friend constexpr poly operator*(const poly &x,const uint &y) {
        if(__builtin_expect(y==0,0)) {
            return poly(0);
        }
        poly z(x.size());
        for(uint i=0;i<x.size();i++) {
            z[i]=((ull)x[i]*y)%MOD;
        }
        return z;
    }
    friend constexpr poly operator*(const uint &x,const poly &y) {
        if(__builtin_expect(x==0,0)) {
            return poly(0);
        }
        poly z(y.size());
        for(uint i=0;i<y.size();i++) {
            z[i]=((ull)y[i]*x)%MOD;
        }
        return z;
    }
};
template<typename _CharT,typename _Traits>
inline std::basic_ostream<_CharT,_Traits> &operator<<(std::basic_ostream<_CharT,_Traits> &__out,const poly &__p) {
    if(__builtin_expect(__p.size()==0,0)) {
        return __out<<'0';
    }
    bool fl(false);
    for(uint i=0;i<__p.size();i++) {
        if(!__p[i]) {
            continue;
        }
        if(fl) {
            __out<<'+';
        }
        fl=true;
        if(__p[i]>1||i==0) {
            __out<<__p[i];
        }
        if(i) {
            __out<<'x';
            if(i>1) {
                __out<<'^'<<i;
            }
        }
    }
    return __out;
}
poly lt,rt,rem;
poly ans;
char s[MAXN+5];
uint v[MAXN+5];
int main() {
    scanf("%s",s);
    const int l(__builtin_strlen(s));
    std::reverse(s,s+l);
    int fl(1);
    for(int i=0;i<l-1;i++) {
        if(s[i]=='1') {
            fl=0;break;
        }
    }
    for(int i=l-1;i>=0;i--) {
        v[i]=v[i+1]<<1|(s[i]^48);
        v[i]-=v[i]>=MOD?MOD:0;
    }
    lt.resize(1),lt[0]=1;
    rt.resize(2),rt[1]=1;
    rem.resize(0);
    ans.resize(0);
    for(int i=0;i<l;i++) {
        if(__builtin_expect(i<l-1,1)) {
            ans+=lt*rt*v[i+1];
        }
        if(s[i]=='1') {
            ans+=lt*rem;
            for(uint j=rt.size()-1;~j;j--) {
                rem[j+1]=residue<MOD>::plus(rem[j],rt[j+1]);
            }
            rem.resize(std::max(rt.size(),rem.size()+1));
            rem[i+1]=residue<MOD>::minus(rem[i+1],1);
            rem[1]=residue<MOD>::plus(rem[1],1);
        }
        for(uint j=lt.size()-1;~j;j--) {
            lt[j+i+1]=residue<MOD>::plus(lt[j+i+1],lt[j]);
        }
        lt.resize(lt.size()+i+1);
        for(uint j=rt.size()-1;~j;j--) {
            rt[j+1]=residue<MOD>::plus(rt[j+1],rt[j]);
        }
        rt.resize(rt.size()+1);
        rt[i+1]=residue<MOD>::minus(rt[i+1],1);
        rt[1]=residue<MOD>::plus(rt[1],1);
    }
    ans+=rem;
    ans.shrink();
    const int len((l-fl)*(l-fl+1)>>1);
    for(uint i=1;i<=len;i++) {
        printf("%u ",ans[i]);
    }
    printf("\n");
    return 0;
}