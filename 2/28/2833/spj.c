//我不知道结果输出到哪个文件里，所以输出文件重定向可能要改
//只能判有解，无解没考虑
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#define gc getchar()
#define Q (1 << 18)
int Max(int a, int b)
{
    return a > b ? a : b;
}
void GG()
{
    puts("0.00");
    exit(0);
}
void AC()
{
    puts("1.00");
    exit(0);
}
int v[123];
typedef struct
{
    int l, r;
} dt;
dt a[Q], b[Q];
int cmp(const void *a, const void *b)
{
    return (*(dt *)a).l != (*(dt *)b).l ? ((*(dt *)a).l > (*(dt *)b).l ? 1 : -1) : ((*(dt *)a).r < (*(dt *)b).r ? 1 : -1);
}
int pl[Q], pr[Q];
char op[Q];
int stl[Q], str[Q];
int qwq[Q << 1], tot, qwqwq[Q << 1];
int he[Q], ne[Q], ty[Q], cnt;
#define addedge(x, y) ne[++cnt] = he[x], he[x] = cnt, ty[cnt] = y
int He[Q], Ne[Q], Ty[Q], Cnt;
#define Addedge(x, y) Ne[++Cnt] = He[x], He[x] = Cnt, Ty[Cnt] = y
int qaq;
void Ch(dt *a, int n)
{
    qsort(a, n, sizeof(dt), cmp);
    int i;
    memset(he, 0, sizeof(he));
    memset(He, 0, sizeof(He));
    memset(ne, 0, sizeof(ne));
    memset(Ne, 0, sizeof(Ne));
    memset(ty, 0, sizeof(ty));
    memset(Ty, 0, sizeof(Ty));
    cnt = Cnt = 0;
    for (i = 0; i < n; ++i)
    {
        addedge(a[i].l, i);
        Addedge(a[i].r, i);
        //        printf("(%d,%d),",a[i].l,a[i].r);
    }
    tot = 0;
    for (i = 1; i <= qaq; ++i)
    {
        int j, si = 0;
        for (j = He[i]; j; j = Ne[j])
            qwqwq[++si] = Ty[j];
        for (j = 1; j <= si; j++)
            if (qwq[tot] != qwqwq[j] || tot == 0)
                GG();
            else
                tot--;
        si = 0;
        for (j = he[i]; j; j = ne[j])
            qwqwq[++si] = ty[j];
        for (j = si; j; j--)
            qwq[++tot] = qwqwq[j];
    }
    return;
}
int main()
{
    int n;
    freopen("INPUT.TXT", "r", stdin);
    // freopen("out.txt","w",stdout);
    scanf("%d%d", &qaq, &n);
    int i;
    for (i = 1; i <= qaq; i++)
        scanf("%d%d", &pl[i], &pr[i]);
    freopen("OUTPUT.TXT", "r", stdin);
    int ta = 0, tb = 0;
    for (i = 1; i <= n; i++)
    {
        if (scanf("%s", op + 1) == -1 || strlen(op + 1) != 1 || (op[1] != 'N' && op[1] != 'S'))
            GG();
        if (op[1] == 'N' && pl[i] != pr[i])
            a[ta++] = (dt){pl[i], pr[i]};
        if (op[1] == 'S' && pl[i] != pr[i])
            b[tb++] = (dt){pl[i], pr[i]};
    }
    Ch(a, ta), Ch(b, tb);
    AC();
    return 0;
}