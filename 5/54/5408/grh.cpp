#include <stdio.h> 
#include <algorithm> 
#include <queue> 
#include <cstring> 

using namespace std; 

const int mod=1e8+7; 
struct Object{ 
    int vle,_k; 
    Object(int a,int b) 
    { 
        vle=a,_k=b; 
    } 
}; 
deque <Object> dq; 
int n,tot,w[105],v[105],c[105],f[50005],g[50005],cpy[50005],ans,num; 

int main() 
{ 
    freopen("datax.in","r",stdin); 
    scanf("%d%d",&n,&tot); 
    for (int i=1;i<=n;i++) { 
        scanf("%d%d%d",&v[i],&c[i],&w[i]); 
    } 
    for (int i=1;i<=tot;i++) { 
        f[i]=-1e7; 
    } 
    g[0]=1; 
    for (int i=1;i<=n;i++) { 
        for (int j=0;j<v[i];j++) { 
            dq.clear();int sj=0; 
            for (int k=0;k*v[i]<=tot-j;k++) { 
                cpy[j+k*v[i]]=g[j+k*v[i]]; 
            } 
            for (int k=0;k*v[i]<=tot-j;k++) { 
                int temp=f[j+k*v[i]]-k*w[i]; 
                int aaa=-1e8; 
                if (!dq.empty()) aaa=dq.front().vle; 
                while (!dq.empty() and dq.front()._k<k-c[i]) 
                { 
                    sj=(sj-cpy[dq.front()._k*v[i]+j]+mod)%mod; 
                    dq.pop_front(); 
                } 
                if (!dq.empty() and dq.front().vle!=aaa) { 
                    aaa=dq.front().vle; 
                    int ttt=dq.size(); 
                    sj=0; 
                    for (int aa=0;aa<ttt and dq[aa].vle==aaa;aa++) { 
                        sj+=cpy[dq.front()._k*v[i]+j]; 
                        sj%=mod; 
                    } 
                } 
                while (!dq.empty() and dq.back().vle<temp) dq.pop_back(); 
                if (dq.empty()) { 
                    sj=cpy[j+k*v[i]]; 
                } 
                else if (dq.front().vle==temp) { 
                    sj=(sj+cpy[j+k*v[i]])%mod; 
                } 
                dq.push_back(Object(temp,k)); 
                f[j+k*v[i]]=dq.front().vle+k*w[i]; 
                g[j+k*v[i]]=sj%mod; 
            } 
        } 
    } 
    for (int i=1;i<=tot;i++) { 
        if (ans<f[i]) { 
            ans=f[i]; 
            num=g[i]; 
        } 
        else 
        if (ans==f[i]) { 
            num+=g[i]; 
            num%=mod; 
        } 
    } 
    printf("%d\n%d\n",ans,num); 
    return 0; 
}