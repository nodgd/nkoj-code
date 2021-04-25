#include<bits/stdc++.h>
int _[300002],__[102],___[40002];
int main(){
	int n,m;
	scanf("%d%d",&n,&m);
	int g=std::__gcd(n,m);
	for(int i=0;i<n;i++)scanf("%d",&_[i]);
	for(int i=0;i<m;i++)scanf("%d",&__[i]);
	for(int i=0,j;i<n;i++)scanf("%d",&j),_[i]=j-_[i];
	int l=0,r=30002;
	while(l<r){
		int t=l+r>>1,f=1;
		for(int i=0;i<g&&f;i++){
			memset(___,0,sizeof(___));___[0]=1;
			for(int j=i;j<m;j+=g)for(int k=0;k<__[j];k++)for(int l=0,ll=-40000,lll=(40000-k)/__[j];l<=lll;l++)___[l*__[j]+k]&&(ll=l),___[l*__[j]+k]=l<=ll+t;
			for(int j=i;j<n&&f;j+=g)f&=___[_[j]];
		}
		f?(r=t):(l=t+1);
	}printf("%d\n",l<=30000?l:-1);
	fprintf(stderr, "clock=%d\n", clock());
}
