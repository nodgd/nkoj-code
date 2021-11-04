#include<iostream>
#include<cstring>
#include<assert.h>
FILE *fp;
const int N=4e5+5;
void xxx(int x){if(!x)putchar('0'),exit(0);}
int n,t[N],a[N],cnt;char s[N];
int Abs(int x){return x<0?-x:x;}
long long ans=0;
int main(int argc, char* argv[]){
    assert(argc==3);
	assert((fp=freopen(argv[1],"r",stdin))!=NULL);
	scanf("%d",&n);n=n*2;
	for(int i=1;i<=n;i++)scanf("%d",a+i);
	assert((fp=freopen(argv[2],"r",stdin))!=NULL);
	assert(scanf("%s",s+1)==1);
    assert((int)strlen(s+1)==n);
    for(int i=1;i<=n;i++){
        xxx(s[i]=='('||s[i]==')');
        if(s[i]==')')xxx(cnt),ans+=Abs(a[i]-a[t[cnt]]),cnt--;
        else t[++cnt]=i;
    }
    printf("long long ans = %lld;\n",ans);
    return 0;
}
