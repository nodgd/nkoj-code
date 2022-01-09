#include <cstdio>
#include <iostream>
#include <cstring>
const int N=1010,P=1e4+10;
using namespace std;
int n,p;
int a[N],b[N],c[N],ans;
int f[N][P];
int Q[P],head,tail;
int main() {
    int T;
    for (cin>>T; T; T--) {
        cin>>n>>p;
        for (int i=1; i<=n; i++) scanf("%d",&a[i]);
        for (int i=1; i<=n; i++) scanf("%d",&b[i]);
        for (int i=1; i<=n; i++) scanf("%d",&c[i]);
        memset(f,127,sizeof f); f[0][0]=0; 
        for (int i=1; i<=n; i++) {
            head=1; int rd=0; tail=0;
            for (int j=0; j<=p; j++) {
                for (; rd<=j-a[i]; ++rd) {
                    while (head<=tail && f[i-1][ Q[tail] ]>=f[i-1][rd]) --tail;
                    Q[++tail]=rd;
                }
                while (head<=tail && Q[head]<j-b[i]) ++head;
                f[i][j]=f[i-1][j];
                if (head<=tail) f[i][j]=min(f[i][j],f[i-1][Q[head]]+c[i]);
            }
        }

        if (f[n][p]==f[n+1][0]) printf("IMPOSSIBLE!!!\n"); else 
        printf("%d\n",f[n][p]);
    }
}