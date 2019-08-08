#include<bits/stdc++.h>  
using namespace std;  
#define ll long long  
const int maxn=61;  
int n,q,R,C;  
ll a[maxn],x,y,m;  
char s[maxn];  
void getans(ll x,ll y){  
    int cntr=0,cntc=0;ll dep=1;  
    for(int i=1;i<=n;i++){  
        if(s[i]=='u'||s[i]=='d') cntr++;  
        else cntc++;  
        if(s[i]=='u'&&x>a[R-cntr]) dep=a[i]+1-dep,x=a[R-cntr+1]+1-x;  
        if(s[i]=='d'){ 
            if(x<=a[R-cntr]) dep=a[i]+1-dep,x=a[R-cntr]+1-x; 
            else x-=a[R-cntr]; 
        }   
        if(s[i]=='l'&&y>a[C-cntc]) dep=a[i]+1-dep,y=a[C-cntc+1]+1-y;  
        if(s[i]=='r'){ 
            if(y<=a[C-cntc]) dep=a[i]+1-dep,y=a[C-cntc]+1-y; 
            else y-=a[C-cntc]; 
        }  
    }  
    if(dep+m<=a[n]) printf("no\n",dep);  
    else printf("yes\n",dep);  
}  
int main(){  
    scanf("%d%lld%d",&n,&m,&q);  
    a[0]=1; for(int i=1;i<=n;i++) a[i]=a[i-1]*2;  
    scanf("%s",s+1);  
    for(int i=1;i<=n;i++){  
        if(s[i]=='u'||s[i]=='d') R++;  
        else C++;  
    }  
    for(int i=1;i<=q;i++){  
        scanf("%lld%lld",&x,&y);  
        getans(x+1,y+1);  
    }  
    return 0;  
}