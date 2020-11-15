#include<bits/stdc++.h>
#define N 500005
#define A t[p].ls
#define B t[p].rs
using namespace std;
inline int read(){
	int x=0,f=1;char s=getchar();
	while(s<'0'||s>'9'){if(s=='-')f=-1;s=getchar();}
	while(s>='0'&&s<='9'){x=(x<<3)+(x<<1)+s-'0';s=getchar();}
	return x*f;
}
int a[N],n;
int tot;
struct seg{
	int ls,rs,sum;
}t[110000000];
inline int add(){
	t[++tot].ls=0,t[tot].rs=0,t[tot].sum=0;
	return tot;
}
inline void up(int p){
	t[p].sum=t[A].sum+t[B].sum;
}
int change(int p,int q,int l,int r,int to,int val){
	t[p]=t[q];
	if(l==r){
		t[p].sum+=val;
		return p;
	}
	int mid=(l+r)>>1;
	if(to<=mid)A=change(add(),t[q].ls,l,mid,to,val);
	else B=change(add(),t[q].rs,mid+1,r,to,val);
	up(p);
	return p;
}
int quer(int q,int p,int l,int r,int to){
	if(to<=l)return t[p].sum-t[q].sum;
	int mid=(l+r)>>1;
	int sum=quer(t[q].rs,t[p].rs,mid+1,r,to);
	if(to<=mid)sum+=quer(t[q].ls,t[p].ls,l,mid,to);
	return sum;
}
int nex[N][31];
struct node{
	int l,r,val,ad,b;
	inline node(int i=0,int j=0,int k=0,int h=0,int z=0){
		l=i,r=j,val=k,ad=h,b=z;
	}
}q[N*30*2];
bool cmp1(node a,node b){
    if(a.val==b.val){
	    if(a.l==b.l)return a.r>b.r;
	    return a.l<b.l;
	}
	return a.val<b.val;
}
//bool cmp2(node a,node b){if(a.l==b.l)return a.r>b.r;return a.l<b.l;}
bool cmp2(node a,node b){if(a.b==b.b)return a.l<b.l;return a.b<b.b;}
bool cmp3(node a,node b){if(a.b==b.b)return a.r<b.r;return a.b<b.b;}
int root[N],qt;
inline void test(int p){
	cout<<q[p].l<<" "<<q[p].r<<" "<<q[p].val<<" "<<q[p].ad<<" "<<q[p].b<<endl;
}
inline void qad(int i,int j,int k,int h,int z){
	q[++qt].l=i,q[qt].r=j,q[qt].val=k,q[qt].ad=h,q[qt].b=z;
}
int main(){
//	freopen("nowcoder3.in","r",stdin);
//	freopen("nowcoder.out","w",stdout);
	n=read();int op=read();
	for(int i=1;i<=n;++i)a[i]=read();
	for(int j=0;j<=30;++j){
		nex[n+1][j]=n+1;
		for(int i=n;i;--i){
			if((a[i]>>j)&1)nex[i][j]=nex[i+1][j];
			else nex[i][j]=i;
		}
	}
	for(int i=1;i<=n;++i){
		int val=(1ll<<31)-1,k=i,minn=n+1;
		for(int j=0;j<=30;++j){
			if(!((a[i]>>j)&1))val-=(1<<j);
			else minn=min(minn,nex[i][j]);
		}
		//cout<<i<<":"<<val<<endl;
		k=minn;
		qad(i,i,val,1,0);
		while(k!=n+1&&val){
			minn=n+1;
			
			for(int j=0;j<=30;++j){
				if((val>>j)&1)if(!((a[k]>>j)&1))val-=1<<j;
				if((val>>j)&1)minn=min(minn,nex[k][j]);
			}//cout<<k<<" "<<val<<endl;
			qad(i,k,val,1,0);
			k=minn;
			//cout<<i<<" "<<k<<" "<<val<<" "<<qt<<endl;
		}
		//cout<<endl;
	}
	//cout<<qt<<endl;
	sort(q+1,q+1+qt,cmp1);
	int pre=qt;
	//cout<<endl;
	for(int i=1,j;i<=pre;i=j+1){
		for(j=i;j+1<=qt&&(q[j+1].val==q[i].val);++j);
		int min_r=n+1;
		for(int k=j;k>=i;--k){
			if(q[k].r>=min_r)q[k].b=1;
			min_r=min(min_r,q[k].r);
		}
		sort(q+i,q+j+1,cmp2);
		for(int k=i+1;k<=j;++k){
			if(q[k].b)break;
			qad(q[k-1].l,q[k].r,q[k].val,-1,0);
			//test(qt);
		}
		//for(int k=i;k<=j;++k)test(k);
		//cout<<endl;
			
	}//cout<<1<<endl;
	
	sort(q+1,q+1+qt,cmp3);
	//cout<<qt<<endl;
	tot=-1;add();
	//cout<<qt<<endl;
	//cout<<endl;
	for(int i=1,j=1;i<=n;++i){
		if(q[j].b)break;
		//cout<<i<<":"<<endl;
		while(j<=qt&&q[j].r<=i&&q[j].b==0){
			if(root[i]){
			    root[i]=change(add(),root[i],1,n,q[j].l,q[j].ad);
			}else{
				root[i]=change(add(),root[i-1],1,n,q[j].l,q[j].ad);
			}
			//cout<<q[j].l<<" "<<q[j].r<<" "<<q[j].ad<<" "<<q[j].val<<endl;
			++j;
		}
		//cout<<i<<endl;
	}
	//cout<<1<<endl;
	int t=read(),la=0;
	//cout<<qt<<endl;
	//return 0;
	while(t--){
		int l=read(),r=read();
		if(op==0)la=0;
		l=(l^la)%n+1,r=(r^la)%n+1;
		if(l>r)swap(l,r);
		la=quer(root[l-1],root[r],1,n,l);
		//cout<<root[l-1]<<" "<<root[r]<<endl;
		printf("%d\n",la);
	}
	//node now(1,1,1,1,1);cout<<now.l<<" "<<now.r<<endl;
    fprintf(stderr, "qt=%d, tot=%d clock=%d\n", qt, tot, clock());
	while(1);
	return 0;
}