#include <cstdio>
#include <vector>
#include <ctime>
using namespace std;

const int BUFF_SIZE = 1 << 20;
char BUFF[BUFF_SIZE],*BB,*BE;
#define gc() (BB == BE ? (BE = (BB = BUFF) + fread(BUFF,1,BUFF_SIZE,stdin),BB == BE ? EOF : *BB++) : *BB++)
template<class T>
inline void read(T &x)
{
    x = 0;
    char ch = 0,w = 0;
    for(;ch < '0' || ch > '9';w |= ch == '-',ch = gc());
    for(;ch >= '0' && ch <= '9';x = (x << 3) + (x << 1) + (ch ^ '0'),ch = gc());
    w && (x = -x,1);
}
inline void read_s(char *s)
{
    char ch = 0;
    for(;ch < 'a' || ch > 'z';ch = gc());
    for(;ch >= 'a' && ch <= 'z';*s++ = ch,ch = gc());
    *s++ = 0;
}

const int N = 1e6;
int n,m,q,d,a[N + 5];
vector<int> vec[N + 5];
struct s_change
{
    int op,x,y;
} chg[N + 5];
int chg_tot;
struct node
{
    int sum;
    int ls,rs;
} seg[N * 70 + 10];
int rt1[N + 5],rt2[N + 5];
void insert(int x,int k,int &p,int tl,int tr,int per = 0)
{
    static int tot = 0;
    per ? (seg[++tot] = seg[p],p = tot) : (!p && (p = ++tot)),seg[p].sum += k;
    if(tl == tr)
        return ;
    int mid = tl + tr >> 1;
    x <= mid ? insert(x,k,seg[p].ls,tl,mid,per) : insert(x,k,seg[p].rs,mid + 1,tr,per);
}
int query(int l,int r,int p,int q,int tl,int tr)
{
    if(l > r)
        return 0;
    if((!p && !q) || (l <= tl && tr <= r))
        return seg[p].sum + seg[q].sum;
    int mid = tl + tr >> 1;
    int ret = 0;
    l <= mid && (ret += query(l,r,seg[p].ls,seg[q].ls,tl,mid));
    r > mid && (ret += query(l,r,seg[p].rs,seg[q].rs,mid + 1,tr));
    return ret;
}
int query_l(int x,int s,int p,int q,int tl,int tr)
{
    if(tl == tr)
        return tl;
    int mid = tl + tr >> 1;
    int sum = s + seg[seg[p].rs].sum + seg[seg[q].rs].sum;
    if(mid + 1 > x || sum == x - mid)
        return query_l(x,sum,seg[p].ls,seg[q].ls,tl,mid);
    return query_l(x,s,seg[p].rs,seg[q].rs,mid + 1,tr);
}
int query_r(int x,int s,int p,int q,int tl,int tr)
{
    if(tl == tr)
        return tl;
    int mid = tl + tr >> 1;
    int sum = s + seg[seg[p].ls].sum + seg[seg[q].ls].sum;
    if(mid < x || sum == mid - x + 1)
        return query_r(x,sum,seg[p].rs,seg[q].rs,mid + 1,tr);
    return query_r(x,s,seg[p].ls,seg[q].ls,tl,mid);
}
int main()
{
    read(n),read(m);
    for(register int i = 1;i <= n;++i)
        read(a[i]),vec[a[i]].push_back(i);
    for(register int i = m;rt1[i] = rt1[i + 1],i;--i)
        for(register vector<int>::iterator it = vec[i].begin();it != vec[i].end();++it)
            insert(*it,1,rt1[i],1,n,1);
    char op[8];
    int x,y;
    for(read(q);q;--q)
    {
        read_s(op);
        if(op[0] == 'l' || op[0] == 'r')
        {
            d = op[0] == 'r';
            for(register int i = 1;i <= chg_tot;++i)
                chg[i].op ?
                    (insert(chg[i].x,-1,rt2[chg[i].y],1,n),insert(chg[i].x, 1,rt2[++a[chg[i].x]],1,n))
                :
                    (insert(chg[i].x, 1,rt2[chg[i].y],1,n),insert(chg[i].x,-1,rt2[a[chg[i].x]--],1,n));
            chg_tot = 0;
        }
        else
        {
            read(x),read(y),d && (y = m - y + 1);
            if(op[0] == 'a')
                insert(x, 1,rt2[y],1,n),chg[++chg_tot] = (s_change){1,x,y};
            else if(op[0] == 'd')
                insert(x,-1,rt2[y],1,n),chg[++chg_tot] = (s_change){0,x,y};
            else if(op[1] == 'u')
                printf("%d\n",query(1,x,rt1[y],rt2[y],1,n) == x         ? x         : x - query_l(x,-query(x + 1,n,rt1[y],rt2[y],1,n),rt1[y],rt2[y],1,n)    );
            else
                printf("%d\n",query(x,n,rt1[y],rt2[y],1,n) == n - x + 1 ? n - x + 1 :     query_r(x,-query(1,x - 1,rt1[y],rt2[y],1,n),rt1[y],rt2[y],1,n) - x);
        }
    }
    fprintf(stderr, "std2 clock=%d\n", clock());
}