#include<bits/stdc++.h>   
using namespace std;   
int n,m,nn,xx,t[30000005],ls[30000005],rs[30000005],tot;   
vector<int>num[300005];  
int size[300005];  
int Getadd(int &x,int l,int r,int N,int lim){   
    if(!x){   
        x=++tot;t[x]=(r>lim)?(l>lim?0:lim-l+1):r-l+1;   
    }  
    int mid=(l+r)>>1;  
    if(l==r)return l;  
    if(N<=((ls[x]!=0)?t[ls[x]]:(mid>lim)?(l>lim?0:lim-l+1):mid-l+1))return Getadd(ls[x],l,mid,N,lim);  
    else return Getadd(rs[x],mid+1,r,N-((ls[x]!=0)?t[ls[x]]:(mid>lim)?(l>lim?0:lim-l+1):mid-l+1),lim);  
}  
void Del(int &x,int l,int r,int k,int lim){   
    if(!x){   
        x=++tot;t[x]=(r>lim)?(l>lim?0:lim-l+1):r-l+1;   
    }  
    t[x]--;   
    if(l==r)return;   
    int mid=(l+r)>>1;  
    if(k>=l&&k<=mid)Del(ls[x],l,mid,k,lim);   
    if(k>=mid+1&&k<=r)Del(rs[x],mid+1,r,k,lim);   
}   
void Add(int &x,int l,int r,int k,int lim){   
    if(!x){  
        x=++tot;t[x]=(r>lim)?(l>lim?0:lim-l+1):r-l+1;  
    }  
    t[x]++;   
    if(l==r)return;   
    int mid=(l+r)>>1;  
    if(k>=l&&k<=mid)Add(ls[x],l,mid,k,lim);   
    if(k>=mid+1&&k<=r)Add(rs[x],mid+1,r,k,lim);  
}
int main()   
{   
    int i,j,x,y,s,ans,ans1,p,q,qq;   
    scanf("%d%d%d",&n,&m,&qq);   
    for(i=1;i<=n;i++){  
    t[i]=m-1;size[i]=m-1;  
    }  
    t[n+1]=n;size[n+1]=n;
    tot=n+1;
    for(i=1;i<=qq;i++){  
        scanf("%d%d",&x,&y);  
        nn=n+1;
        if(y==m){  
            p=Getadd(nn,1,n+qq,x,n);//找出第x个人的位置 
            //cout<<p<<endl;
            if(p>n)ans=num[nn][p-n-1];else ans=m*p;//找出第x个人的编号  
            printf("%d\n",ans); 
            Del(nn,1,n+qq,p,n);//删除第x个人  
            size[nn]++;Add(nn,1,n+qq,size[nn],n);//在线段树末尾插入一个人  
            num[nn].push_back(ans);//ans即为线段树末尾的人的编号  
        }  
        else{  
            p=Getadd(x,1,m-1+qq,y,m-1);//找出横树上第y个人的位置  
            q=Getadd(nn,1,n+qq,x,n);//找出纵树上第x个人的位置 
            //cout<<p<<endl;
            if(p>m-1)ans=num[x][p-m];else ans=p+m*(x-1); //找出横树上第y个人的编号  
            if(q>n)ans1=num[nn][q-n-1];else ans1=m*q;//找出纵树上第x个人的编号  
            //cout<<ans1<<endl;
            printf("%d\n",ans); 
            Del(x,1,m-1+qq,p,m-1);//删除横树上第y个人  
            size[x]++;Add(x,1,m-1+qq,size[x],m-1);num[x].push_back(ans1);//在横树末尾插入一个人，ans1即为横树末尾人的编号  
			Del(nn,1,n+qq,q,n);//删除纵树上第x个人  
            size[nn]++;Add(nn,1,n+qq,size[nn],n);num[nn].push_back(ans);//在纵树末尾插入一个人，ans即为他的编号  
				//for(j=0;j<num[x].size();j++)cout<<num[x][j]<<" ";
				//cout<<endl;
        }  
    }  
    return 0;  
}