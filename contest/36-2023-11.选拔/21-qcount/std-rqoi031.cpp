// O((logn)^4)
#include<stdio.h>
#include<algorithm>
#include<iostream>
typedef unsigned int uint;
typedef unsigned long long ull;
#define N 200
#define MOD 998244353u
constexpr uint plus(const uint &x,const uint &y) {
    if(x+y>=MOD) {
        return x+y-MOD;
    }
    return x+y;
}
constexpr uint minus(const uint &x,const uint &y) {
    if(x<y) {
        return x-y+MOD;
    }
    return x-y;
}
class poly {
    private:
    uint coef[N*N+5];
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
            coef[i]=plus(coef[i],x.coefficient(i));
        }
        return *this;
    }
    friend constexpr poly operator*(const poly &x,const poly &y) {
        if(__builtin_expect(x.size()==0||y.size()==0,0)) {
            return poly(0);
        }
        poly z(x.size()+y.size()-1);
        for(uint i=0;i<x.size();i++) {
            for(uint j=0;j<y.size();j++) {
                z[i+j]=(z[i+j]+(ull)x[i]*y[j])%MOD;
            }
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
char s[N+5];
uint v[N+5];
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
                rem[j+1]=plus(rem[j],rt[j+1]);
            }
            rem.resize(std::max(rt.size(),rem.size()+1));
            rem[i+1]=minus(rem[i+1],1);
            rem[1]=plus(rem[1],1);
        }
        for(uint j=lt.size()-1;~j;j--) {
            lt[j+i+1]=plus(lt[j+i+1],lt[j]);
        }
        lt.resize(lt.size()+i+1);
        for(uint j=rt.size()-1;~j;j--) {
            rt[j+1]=plus(rt[j+1],rt[j]);
        }
        rt.resize(rt.size()+1);
        rt[i+1]=minus(rt[i+1],1);
        rt[1]=plus(rt[1],1);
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