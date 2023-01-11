#import<cstdio>
#define N 3000037
#define g(l,r)(h[r]-N-h[r-l]*p[l])%N
long long n,m,F,f,p[N],h[N],i;main(){for(*p=scanf("%d\n",&n);i<n;h[i]=(h[i-1]*2+getchar())%N)p[++i]=p[i]*2%N;for(i/=2;i;F=g(i,i)^g(i,n)|F>i+f?F:i+f,i--,f=f+2>++m?m:f+2)for(;f&&g(f,i+f)^g(f,n-i);f--);printf("%d",F);}