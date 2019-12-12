//Author: LOJ Laura

#include <stdio.h>
#include <bits/stdc++.h>
//#pragma GCC target("avx,avx2,sse4.2")
#define rep(q, a, b) for (int q = a, q##_end_ = b; q <= q##_end_; ++q)
#define dep(q, a, b) for (int q = a, q##_end_ = b; q >= q##_end_; --q)
#define mem(a, b) memset(a, b, sizeof a)
#define debug(a) cerr << #a << ' ' << a << "___" << endl
using namespace std;
// char buf[10000000], *p1 = buf, *p2 = buf;
#define Getchar() getchar()  // p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 10000000, stdin), p1 == p2) ? EOF : *p1++
void in(int &r) {
    static char c;
    r = 0;
    bool flag(0);
    while (c = Getchar(), c < 48) (c=='-')&&(flag=1);
        ;
    do
        r = (r << 1) + (r << 3) + (c ^ 48);
    while (c = Getchar(), c > 47);
    flag&&(r=-r);
}
const int mn=100005;
int A[mn],n,B[mn],C[mn],mp[mn];
int mark[mn];
struct segment_tree{
	int maxv[mn<<2],ans;
	int maintain(int l,int r){
		if(l==-1)return r;
		if(r==-1)return l;
		return max(l,r);
	}
	void build(int o,int l,int r){
		if(l==r)maxv[o]=A[l];
		else{
			int mid=l+r>>1;
			build(o<<1,l,mid);
			build(o<<1|1,mid+1,r);
			maxv[o]=maintain(maxv[o<<1],maxv[o<<1|1]);
		}
	}
	int y_1,y_2;
	int query(int o,int l,int r){
		if(y_1<=l&&r<=y_2)return maxv[o];
		else{
			int mid=l+r>>1;
			if(y_2<=mid)return query(o<<1,l,mid);
			else if(y_1>mid)return query(o<<1|1,mid+1,r);
			return maintain(query(o<<1,l,mid),query(o<<1|1,mid+1,r));
		}
	}
	int query(int l,int r){
		if(l>r)return -1;
		y_1=l,y_2=r;
		return query(1,1,n);
	}
	void dele(int o,int l,int r){
		if(l==r)maxv[o]=-1;
		else{
			int mid=l+r>>1;
			if(y_1<=mid)dele(o<<1,l,mid);
			else dele(o<<1|1,mid+1,r);
			maxv[o]=maintain(maxv[o<<1],maxv[o<<1|1]);
		}
	}
	void dele(int x){
		y_1=x,dele(1,1,n);
	}
}an;
struct segment_tree1{
	int minv[mn<<2],ans;
	int maintain(int l,int r){
		if(l==-1)return r;
		if(r==-1)return l;
		return min(l,r);
	}
	void build(int o,int l,int r){
		if(l==r)minv[o]=mp[l];
		else{
			int mid=l+r>>1;
			build(o<<1,l,mid);
			build(o<<1|1,mid+1,r);
			minv[o]=maintain(minv[o<<1],minv[o<<1|1]);
		}
	}
	int y_1,y_2;
	int query(int o,int l,int r){
		if(y_1<=l&&r<=y_2)return minv[o];
		else{
			int mid=l+r>>1;
			if(y_2<=mid)return query(o<<1,l,mid);
			else if(y_1>mid)return query(o<<1|1,mid+1,r);
			return maintain(query(o<<1,l,mid),query(o<<1|1,mid+1,r));
		}
	}
	int query(int l,int r){
		if(l>r)return -1;
		y_1=l,y_2=r;
		return query(1,1,n);
	}
	void dele(int o,int l,int r){
		if(l==r)minv[o]=-1;
		else{
			int mid=l+r>>1;
			if(y_1<=mid)dele(o<<1,l,mid);
			else dele(o<<1|1,mid+1,r);
			minv[o]=maintain(minv[o<<1],minv[o<<1|1]);
		}
	}
	void dele(int x){
		y_1=x,dele(1,1,n);
	}
}te;
void dfs(int x){
//	cout<<x<<"??"<<endl;
	an.dele(x);
	te.dele(A[x]);
	while(1){
		int now=an.query(x+1,C[A[x]]);
//		cout<<x<<' '<<now<<' '<<mp[now]<<"??"<<endl;
		if(now!=-1&&now>A[x])mark[mp[now]]=3-mark[x],dfs(mp[now]);
		else break;
	}
	while(1){
		int now=te.query(B[x]+1,A[x]-1);
//		cout<<x<<' '<<now<<"!!"<<endl;
		if(now!=-1&&now<x)mark[now]=3-mark[x],dfs(now);
		else break;
	}
}
struct BIT{
	int c[mn];
	void add(int x){
		while(x<=n)++c[x],x+=x&-x;
	}
	int ask(int x){
		int ans=0;
		while(x)ans+=c[x],x&=x-1;
		return ans;
	}
	int ask(int l,int r){
		if(l>r)return 0;
		return ask(r)-ask(l-1);
	}
}ans[3];
int main(){
	in(n);
	rep(q,1,n)in(A[q]),mp[A[q]]=q;
	B[n]=A[n];
	dep(q,n-1,1)B[q]=min(B[q+1],A[q]);
	int now=1;
	rep(q,1,n){
		while(now<=n&&B[now]<q)++now;
		C[q]=now-1;
	}
//	rep(q,1,n)cout<<A[q]<<' '<<B[q]<<' '<<C[q]<<endl;
	an.build(1,1,n);
	te.build(1,1,n);
	rep(q,1,n)if(!mark[q])mark[q]=1,dfs(q);
	rep(q,1,n){
		if(ans[mark[q]].ask(B[q]+1,A[q]-1)){
			puts("NIE");
			return 0;
		}
		ans[mark[q]].add(A[q]);
	}
	puts("TAK");
	rep(q,1,n)printf("%d ",mark[q]);
	return 0;
}