#include <bits/stdc++.h>
#define x first
#define y second
#define pb push_back
#define sq(x) ((x)*(x))
using namespace std;
typedef double DO;
typedef long long INT;
typedef vector<int> VI;
typedef pair<int, int> pii;
typedef pair<pii, int> pi3;
 
const int inf=0x3f3f3f3f,mod=1000000007;
const INT INF=0x3f3f3f3f3f3f3f3fLL;
const DO pi=acosl(-1.),eps=1e-9;
 
inline int power(int a, int b, int m=mod, int ans=1) {
  for(; b; b>>=1, a=1LL*a*a%m) if (b&1) ans=1LL*ans*a%m;
  return ans;
}
 
const int NN = 1<<22, MM = 22;
int cnt[NN];
int a[NN];
int B[30];
 
void add(int a, int b=0, int ok=0) {
  if(!ok && cnt[a|b]>1) return;
  if(ok == 0) cnt[a|b]++;
  if(a) {
    int i = __builtin_ctz(a);
    add(a^B[i], b);
    add(a^B[i], b|B[i], 1);
  }
}
 
int solve(int n) {
  int r=(1<<MM)-1^n, t=0;
  for(int i=MM; i--; ) if(r&B[i]) {
    if(cnt[t|B[i]]>1) t|=B[i];
  }
  return n|t;
}
 
#define INPUT_LEN 1000
#define gets my_gets
char gchar() {static char tbuf1[INPUT_LEN],*tmp_st=tbuf1,*tmp_ed=tbuf1;if(tmp_st==tmp_ed){int len=fread(tbuf1,1,INPUT_LEN,stdin);if (len==0)return -1;tmp_ed=tbuf1+len;tmp_st=tbuf1;}return*(tmp_st++);}
inline bool gn(int &x) {char c, sg=0;while (c=gchar(),(c>'9'||c<'0')&&c!='-'&&c!=-1);if (c==-1) return 0;for((c=='-'?sg=1,c=gchar():0),x=0;c>='0'&&c<='9';c=gchar())x=(x<<1)+(x<<3)+c-'0';if (sg) x=-x;return 1;}
 
int main() {
  for(int i=0; i<MM; i++) B[i]=1<<i;
  int n;
  gn(n);
//  scanf("%d", &n);
  for(int i=1; i<=n; i++) gn(a[i]);//scanf("%d", a+i);
  add(a[n-1]);
  add(a[n]);
  int ans=0;
  for(int i=n-2; i; i--) {
    ans=max(ans, solve(a[i]));
    add(a[i]);
  }
  cout<<ans<<endl;
  return 0;
}