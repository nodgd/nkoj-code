#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}


#include <cstdio>
#include <cstdlib>
#define mid ((l+r)>>1)
using namespace std;
const int maxm=1000015;
int x[maxm],y[maxm],ans[maxm],N,M,MX,MY;  //把一开始的N个点和M个操作放到一起比较方便
int p[maxm],c[maxm],pt[maxm];   //p[]存点的编号，分治的时候就不用交换点的坐标了
bool xy[maxm];    //true表示这是提问，false表示添点
char o[35];
inline void _getnum(int &xx)
{
    xx = read_int();
    // char tt=getchar();
    // while(tt<'0'||tt>'9')tt=getchar();
    // for(xx=0;tt>='0'&&tt<='9';tt=getchar())xx=xx*10+(tt-'0');
}
inline void _putnum(int xx)
{
    printf("%d\n", xx);
    // if(xx==0){putchar('0');return;}
    // int i;
    // for(i=0;xx!=0;i++,xx/=10)o[i]=xx%10+'0';
    // for(i--;i>=0;i--)putchar(o[i]);
}
void _qst(int l,int r)
{
    int i,j,m,t;
    i=l;j=r;
    m=p[(i+j)>>1];
    while(i<=j)
    {
        while(x[p[i]]<x[m]||(x[p[i]]==x[m]&&y[p[i]]<y[m])||(x[p[i]]==x[m]&&y[p[i]]==y[m]&&p[i]<m))i++;
        while(x[p[j]]>x[m]||(x[p[j]]==x[m]&&y[p[j]]>y[m])||(x[p[j]]==x[m]&&y[p[j]]==y[m]&&p[j]>m))j--;   //双关键子快排+第三关键字为编号，让其成为稳定的排序算法
        if(i<=j)
        {
            t=p[i];p[i]=p[j];p[j]=t;
            i++;j--;
        }
    }
    if(i<r)_qst(i,r);
    if(l<j)_qst(l,j);
}
void _solve(int l,int r)   //时间在[l,r]范围内的操作进行分治
{
    int i,j,ii,jj,t;
    if(l<mid)_solve(l,mid);
    if(mid+1<r)_solve(mid+1,r);   //递归处理左右半个区间
    ii=l;jj=mid+1;   //像归并排序一样两个变量开始向右扫
    for(i=l;i<=r;i++)
    {
        if(ii<=mid&&(jj>r||x[p[ii]]<=x[p[jj]]))   //像归并排序一样判断是该取左边的还是取右边的
        {
            pt[i]=p[ii++];   //像归并排序一样复制到一个新的数组中
            if(xy[pt[i]]==false)
            {
                t=x[pt[i]]+y[pt[i]];
                for(j=y[pt[i]];j<=MY;j+=(j&(-j)))if(c[j]<t)c[j]=t;   //把x+y插入到y的位置
            }
        }
        else 
        {
            pt[i]=p[jj++];  //像归并排序一样复制到一个新的数组中
            if(xy[pt[i]]==true)
            {
                t=-999999999;
                for(j=y[pt[i]];j>=1;j-=(j&(-j)))if(t<c[j])t=c[j];   //求一个前缀最大值
                t=x[pt[i]]+y[pt[i]]-t;   //用t取更新答案
                if(ans[pt[i]]>t)ans[pt[i]]=t;
            }
        }
    }
    for(i=l;i<=r;i++)
    {
        p[i]=pt[i];   //复制回来
        if(p[i]<=mid&&xy[p[i]]==false)
            for(j=y[p[i]];j<=MY;j+=(j&(-j)))c[j]=-999999999;   //在刚才插入过的地方删除一下
    }
}
inline void _work()
{
    int i,j,k=N+M,t;
    for(i=1;i<=N;i++)p[i]=i;
    for(j=i;j<=k;j++)if(xy[j]==true)p[i++]=j;  //提取出一开始的N个点和所有的提问，跑一次树状数组的算法
    _qst(1,k=i-1);    //排序，注意一定要稳定的排序算法！！！！！！！！我被这个坑过。
    for(i=1;i<=MY;i++)c[i]=-999999999;  //这是树状数组
    for(i=1;i<=k;i++)
    {
        if(xy[p[i]]==true)
        {
            t=-999999999;
            for(j=y[p[i]];j>=1;j-=(j&(-j)))if(t<c[j])t=c[j];   //如果是提问就求一个之前的点中x+y最大值
            t=x[p[i]]+y[p[i]]-t;  //用t去更新答案
            if(ans[p[i]]>t)ans[p[i]]=t;
        }
        else 
        {
            t=x[p[i]]+y[p[i]];
            for(j=y[p[i]];j<=MY;j+=(j&(-j)))if(c[j]<t)c[j]=t;   //如果是添点就把值x+y插入到y的位置
        }
    }
    for(i=N+1,k=N+M;i<=k;i++)p[i]=i;  //对后面的M个操作进行分治
    for(i=1;i<=MY;i++)c[i]=-999999999;
    _solve(N+1,k);
}
int main()
{
    int i,j,k;
    char tt;
    _getnum(N);_getnum(M);
    for(i=1;i<=N;i++)
    {
        _getnum(x[i]);x[i]++;
        _getnum(y[i]);y[i]++;  //坐标有0，树状数组时不允许有0的存在的
        if(MX<x[i])MX=x[i];  //记录一个坐标的最大范围
        if(MY<y[i])MY=y[i];
    }
    k=N+M;
    for(j=i;i<=k;i++)
    {
        tt=getchar();
        while(tt!='1'&&tt!='2')tt=getchar();
        _getnum(x[i]);x[i]++;
        _getnum(y[i]);y[i]++;
        if(MX<x[i])MX=x[i];
        if(MY<y[i])MY=y[i];
        if(tt=='2')xy[i]=true;
        ans[i]=999999999;   //给ans赋初值，之后会不停的更新。
    }
    MX++;MY++;   //因为要翻转坐标，我们的范围也需要+1，不然翻转之后就有些点坐标为0了。
    _work();
    for(i=1;i<=k;i++)y[i]=MY-y[i];
    _work();
    for(i=1;i<=k;i++)x[i]=MX-x[i];    //进行四次求解，每次都翻转一下，然后只考虑左下角
    _work();
    for(i=1;i<=k;i++)y[i]=MY-y[i];
    _work();
    for(i=N+1;i<=k;i++)if(xy[i]==true)_putnum(ans[i]),putchar('\n');
    return 0;
}