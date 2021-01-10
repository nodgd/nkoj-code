#include<bits/stdc++.h>
#define int long long
#define R register
#define CN const
#define rint R int
#define cint CN int
#define sib 1048576
char buf[sib],*p1,*p2;
#define uc (p1==p2&&(p2=(p1=buf)+fread(buf,1,sib,stdin),p1==p2)?0:*p1++)
char pbuf[sib],*pp=pbuf;
inline void ph(const char s) {
	if(pp-pbuf==sib)fwrite(pbuf,1,sib,stdout),pp=pbuf;
	*pp++=s;
}
//#define uc getchar()
//#define ph putchar
#define ps ph(' ')
#define pe ph('\n')
using namespace std;
cint inf=1e9+7;
cint mix=3e6+5;
inline int in();
inline void out(rint x);
bool np[mix];
int prime[mix], pi[mix];
int getprime() {
    int cnt = 0;
    np[0] = np[1] = true;
    pi[0] = pi[1] = 0;
    for(int i = 2; i < mix; ++i) {
        if(!np[i]) prime[++cnt] = i;
        pi[i] = cnt;
        for(int j = 1; j <= cnt && i * prime[j] < mix; ++j) {
            np[i * prime[j]] = true;
            if(i % prime[j] == 0)   break;
        }
    }
    return cnt;
}
int M = 7;
int PM = 2 * 3 * 5 * 7 * 11 * 13 * 17;
int phi[2 * 3 * 5 * 7 * 11 * 13 * 17+1][8], sz[8];
void init() {
    getprime();
    sz[0] = 1;
    for(int i = 0; i <= PM; ++i)  phi[i][0] = i;
    for(int i = 1; i <= M; ++i) {
        sz[i] = prime[i] * sz[i - 1];
        for(int j = 1; j <= PM; ++j) {
            phi[j][i] = phi[j][i - 1] - phi[j / prime[i]][i - 1];
        }
    }
}
int sqrt2(int x) {
    int r = (int)sqrt(x - 0.1);
    while(r * r <= x)   ++r;
    return r - 1;
}
int sqrt3(int x) {
    int r = (int)cbrt(x - 0.1);
    while(r * r * r <= x)   ++r;
    return r - 1;
}
int getphi(int x, int s) {
    if(s == 0)  return x;
    if(s <= M)  return phi[x % sz[s]][s] + (x / sz[s]) * phi[sz[s]][s];
    if(x <= prime[s]*prime[s])   return pi[x] - s + 1;
    if(x <= prime[s]*prime[s]*prime[s] && x < mix) {
        int s2x = pi[sqrt2(x)];
        int ans = pi[x] - (s2x + s - 2) * (s2x - s + 1) / 2;
        for(int i = s + 1; i <= s2x; ++i) {
            ans += pi[x / prime[i]];
        }
        return ans;
    }
    return getphi(x, s - 1) - getphi(x / prime[s], s - 1);
}
int getpi(int x) {
    if(x < mix)   return pi[x];
    int ans = getphi(x, pi[sqrt3(x)]) + pi[sqrt3(x)] - 1;
    for(int i = pi[sqrt3(x)] + 1, ed = pi[sqrt2(x)]; i <= ed; ++i) {
        ans -= getpi(x / prime[i]) - i + 1;
    }
    return ans;
}
int lehmer_pi(int x) {
    if(x < mix)   return pi[x];
    int a =lehmer_pi(sqrt2(sqrt2(x)));
    int b = (int)lehmer_pi(sqrt2(x));
    int c = (int)lehmer_pi(sqrt3(x));
    int sum = getphi(x, a) +(b + a - 2) * (b - a + 1) / 2;
    for (int i = a + 1; i <= b; i++) {
        int w = x / prime[i];
        sum -= lehmer_pi(w);
        if (i > c) continue;
        int lim = lehmer_pi(sqrt2(w));
        for (int j = i; j <= lim; j++) {
            sum -= lehmer_pi(w / prime[j]) - (j - 1);
        }
    }
    return sum;
}
#undef int
int main() {
#define int long long
	int n=in(),q=sqrt3(n)+1;
	PM=1,M=0;
	if(PM<q)PM*=2,++M;
	if(PM<q)PM*=3,++M;
	if(PM<q)PM*=5,++M;
	if(PM<q)PM*=7,++M;
	if(PM<q)PM*=11,++M;
	if(PM<q)PM*=13,++M;
	if(PM<q)PM*=17,++M;
    init();
    out(lehmer_pi(n)),pe;
	fwrite(pbuf,1,pp-pbuf,stdout);
}
inline int in() {
	rint x=0;
	R bool f=0;
	R char s=uc;
	while((s<'0'||'9'<s)&&s!='-')s=uc;
	if(s=='-')f=1,s=uc;
	while('0'<=s&&s<='9')(x*=10)+=s^48,s=uc;
	return f?-x:x;
}
inline void out(rint x) {
	if(x<0)ph('-'),x=-x;
	rint y=x/10;
	if(y)out(y);
	ph((x-y*10)^48);
}