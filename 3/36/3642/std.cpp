#include<bits/stdc++.h>
using namespace std;
typedef long long int ll;
ll mod = 1e9+7;
struct node{
	node *l, *r;
	ll s,m,e,val,lazy;
	node (ll _s,ll _e):s(_s),e(_e),m((_s+_e)/2),val(0),lazy(-1),l(NULL),r(NULL){
		if(s!=e){
			l = new node(s,m);
			r = new node(m+1,e);
		}
	}
	void propo(){
		if(lazy!=-1){
			l->lazy=lazy;
			r->lazy=lazy;
			l->val=(m-s+1)*lazy;
			r->val=(e-m)*lazy;
			l->val%=mod;
			r->val%=mod;
			lazy = -1;
		}
	}
	void update(ll x,ll y,ll v){
		if(s==x&&y==e){
			val=(e-s+1)*v;
			val%=mod;
			lazy=v;
		}else{
			propo();
			if(y<=m)l->update(x,y,v);
			else if(x>m)r->update(x,y,v);
			else{
				l->update(x,m,v);
				r->update(m+1,y,v);
			}
			val = (l->val+r->val)%mod;
		}
	}
	ll query(ll x,ll y){
		if(s==x&&y==e)return val;
		propo();
		if(y<=m)return l->query(x,y);
		else if(x>m)return r->query(x,y);
		else return (l->query(x,m)+r->query(m+1,y))%mod;
	}
} *root;
ll modpow(ll x,ll e){
	if(e==1)return x;
	ll res = modpow(x,e/2);
	res*=res;
	res%=mod;
	if(e%2){
		res*=x;
		res%=mod;
	}
	return res;
}
ll arr[200005],arr2[200005];
vector<ll> v;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	ll n,m,t,a,b,c,d,i,j,k,x,y,z,cnt = 0,cnt2 = 0,ans = 0,ans2=0,cur = 0,cur2=0,sum=0,sum2=0,maxn;
	string str="",str2,str3;
	cin>>t;
	while(t--){
		cin>>n;
		v.clear();
		for(i=0;i<n;i++){
			cin>>a;
			v.push_back(a);
		}
		root = new node(1,n);
		root->update(v[0],v[0],1);
		arr[0] = 1;
		for(i=1;i<n;i++){
			if(i>1){
//		cout<<"hi\n";
				a = root->query(1,n);
				if(v[i-1]<v[i]) root->update(v[i],n,0);
				else root->update(1,v[i],0);
				root->update(v[i-1],v[i-1],a);
			}
			arr[i] = root->query(1,n);
		}
		arr2[n-1] = 1;
		root->update(1,n,0);
		root->update(v[n-1],v[n-1],1);
		for(i=n-2;i>=0;i--){
			if(i<n-2){
				a = root->query(1,n);
				if(v[i+1]<v[i]) root->update(v[i],n,0);
				else root->update(1,v[i],0);
				root->update(v[i+1],v[i+1],a);
			}
			arr2[i] = root->query(1,n);
		}
		sum = 0;
		x = 1;
		y = 0;
		for(i=1;i<n-1;i++){
			if(i>1){
				x*=(n-2-y);
				x%=mod;
				x*=modpow(y,mod-2);
				x%=mod;
			}
//			cout<<x<<' ';
			a = x*arr[i];
			a%=mod;
			a*=arr2[i];
			a%=mod;
			sum+=a;
			sum%=mod;
			y++;
		}
		sum*=6;
		sum%=mod;
//		cout<<'\n';
//		for(i=0;i<n;i++)cout<<arr[i]<<' ';cout<<'\n';
//		for(i=0;i<n;i++)cout<<arr2[i]<<' ';cout<<'\n';
		cout<<sum<<'\n';
	}
}