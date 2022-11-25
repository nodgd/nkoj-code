#include <cstdio>
inline int read(){
    int x=0,f=1;
    char ch=getchar();
    while(ch<'0' || ch>'9'){
        if(ch=='-'){
            f=-1;
        }
        ch=getchar();
    }
    while(ch>='0' && ch<='9'){
        x=(x<<1)+(x<<3)+(ch^48);
        ch=getchar();
    }
    return x*f;
}
int three[5]={-1,2,3,2},n,a[100001];
bool f;
inline bool Prime(int n){
    if(n==1){
        return false;
    }
	else{
        for(int i=2;i*i<=n;++i){
            if(n%i==0){
                return false;
            }
        }
    }
    return true;
}
int main(){
	n=read();
	if(n>3)
	   {
		   return !printf("Impossible\n");}
	for(int i=1;i<=n;++i){
		a[i]=read();
	}
	if(n==1){
		if(a[1]==0){
			return !printf("2\n");
		}
		if(Prime(a[1])){
			return !printf("%lld\n",a[1]);
		}
		return !printf("Impossible\n");
	}
	if(n==2){
		if(a[1] && a[2]){
			if(Prime(a[1]) && Prime(a[2]) && Prime(a[1]+a[2])){
				return !printf("%lld %lld\n",a[1],a[2]);
			}
			return !printf("Impossible\n");
		}
		if(!a[1] && !a[2]){
			return !printf("2 3\n");
		}
		if(a[1]){
			if(a[1]==2){
				return !printf("2 3\n");
			}
			if(Prime(a[1]) && Prime(a[1]+2)){
				return !printf("%lld 2\n",a[1]);
			}
			return !printf("Impossible\n");
		}
			if(a[2]==2){
				return !printf("3 2\n");
			}
			if(Prime(a[2]) && Prime(a[2]+2)){
				return !printf("2 %lld\n",a[2]);
			}
				return !printf("Impossible\n");
	}
	if(n==3){
		f=false;
		for(int i=1;i<=3;++i){
			if(a[i]){
				if(a[i]!=three[i]){
					f=true;
				}
			}
		}
		return !printf(f?"Impossible\n":"2 3 2\n");
	}
	return 0;
}