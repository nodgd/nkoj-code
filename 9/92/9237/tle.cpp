#include<stdio.h>
#include<algorithm>
#include<ctime>
#define R register int
#define N 50000
inline void Swap(int&x,int&y){
	int t=x;
	x=y;
	y=t;
}
inline int Abs(const int x,const int y){
	return x<y?y-x:x-y;
}
int a[N],b[N],pos[N],c[N],id[N];
int main(){
	// freopen("drive.in","r",stdin);
	// freopen("drive.out","w",stdout);
	int n,q,x,y;
	scanf("%d",&n);
	for(R i=0;i!=n;i++){
		scanf("%d",c+i);
		id[i]=i;
	}
	std::sort(id,id+n,[](int x,int y){return c[x]<c[y];});
	for(R i=0;i!=n;i++){
		a[i]=c[id[i]];
		pos[id[i]]=i;
		scanf("%d",b+i);
	}
	std::sort(b,b+n);
	long long ans=0;
	for(R i=0;i!=n;i++){
		ans+=Abs(a[i],b[i]);
	}
	printf("%lld",ans);
	scanf("%d",&q);
	for(R i=0;i!=q;i++){
		scanf("%d%d",&x,&y);
		x=pos[x-1];
		ans-=Abs(a[x],b[x]);
		a[x]=y;
		while(x!=0&&a[x]<a[x-1]){
			ans-=Abs(a[x-1],b[x-1])-Abs(a[x-1],b[x]);
			Swap(a[x],a[x-1]);
			Swap(id[x],id[x-1]);
			Swap(pos[id[x]],pos[id[x-1]]);
			x--;
		}
		while(x!=n-1&&a[x]>a[x+1]){
			ans-=Abs(a[x+1],b[x+1])-Abs(a[x+1],b[x]);
			Swap(a[x],a[x+1]);
			Swap(id[x],id[x+1]);
			Swap(pos[id[x]],pos[id[x+1]]);
			x++;
		}
		ans+=Abs(a[x],b[x]);
		printf("\n%lld",ans);
	}
    fprintf(stderr, "clock=%d\n", clock());
	return 0;
}
