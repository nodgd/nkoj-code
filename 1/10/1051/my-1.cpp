#include <cstdio>
int A,B,a[505],b[505],f[505];
void _getnum(int &xx)
{
    char tt=getchar();
    while(tt<'0'||tt>'9')tt=getchar();
    for(xx=0;tt>='0'&&tt<='9';tt=getchar())xx=xx*10+(tt-'0');
}
char o[35];
void _putnum(int xx)
{
    if(xx==0){putchar('0');return;}
    int i;
    for(i=0;xx!=0;i++,xx/=10)o[i]=xx%10+'0';
    for(i--;i>=0;i--)putchar(o[i]);
}
int main()
{
    int i,j;
    _getnum(A);_getnum(B);
    for(i=1;i<=A;i++)_getnum(a[i]);
    for(i=1;i<=B;i++)_getnum(b[i]);
    for(i=1;i<=A;i++)
    {
        for(j=B;j>=1;j--)if(a[i]==b[j]&&f[j]<f[j-1]+1)f[j]=f[j-1]+1;
        for(j=1;j<=B;j++)if(f[j]<f[j-1])f[j]=f[j-1];
    }
    for(i=1,j=0;i<=B;i++)if(j<f[i])j=f[i];
    _putnum(j);
    return 0;
}