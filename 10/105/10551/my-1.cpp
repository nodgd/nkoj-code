#include<cstdio>
__int64 n,c,s,i=1;
char a[200005];
main() {
scanf("%d%s",&n,a+1);
for(n=n*2+2;i<n;i++)a[i]<49?c++,s+=i:0;
printf(c<2||s%n?"Momizi":"Aya");
}
