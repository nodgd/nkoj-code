#include <iostream>
#include <cstdio>
#include <algorithm>

using std::sort;

const int M = 100005;
const int N = 20005;

int n, m, k, a_cnt;
int fa[N];

struct Aha{
    int s, t, val, flag;
}l[M], ans[M];//s,t两个端点, val路性质, flag,联通

inline bool cmp(Aha a, Aha b){
    return a.val < b.val;
}

int find(int x){
    return x == fa[x] ? x : fa[x] = find(fa[x]);
}//并茶几没有路径压缩的傻逼就是lmsh7

inline int read(){
    int x = 0, f = 1;
    char c = getchar();
    while(c < '0' || c > '9'){
        if(c == '-')
            f = -1;
        c = getchar();
    }
    while(c >= '0' && c <= '9'){
        x = (x << 3) + (x << 1) + (c ^ 48);
        c = getchar();
    }
    return x * f;
}

int main(){
    n = read(), m = read(), k = read();
    for(int i = 1; i <= n; ++i){
        fa[i] = i;
    }

    for(int i = 1; i <= m; ++i){
        l[i].s = read(), l[i].t = read(), l[i].val = read();
        if(l[i].val){
            fa[l[i].s] = find(l[i].s);
            fa[l[i].t] = find(l[i].t);
       
            if(fa[l[i].t] != fa[l[i].s]){
                fa[fa[l[i].t]] = fa[l[i].s];
            }
        }
    }

    for(int i = 1; i <= m; ++i){
        if(!l[i].val && find(l[i].t) != find(l[i].s)){
            fa[fa[l[i].t]] = fa[l[i].s];
            ans[++a_cnt].s = l[i].s;
            ans[a_cnt].t = l[i].t;
            ans[a_cnt].val = l[i].val;//加入答案
            l[i].flag = 1;
            k--;
        }
    }

    if(k < 0){
        printf("no solution\n");//必须要加的边超过了k
        return 0;
    }
    
    fa[1] = find(1);
    
    for(int i = 2; i <= n; ++i){
        fa[i] = find(i);
        if(fa[i] != fa[i - 1]){//不联通
            printf("no solution\n");
            return 0;
        }
    }

    for(int i = 1; i <= n; ++i){
        fa[i] = i;
    }
    
    for(int i = 1; i <= m; ++i){
        if(l[i].flag)
        	fa[fa[l[i].s]] = fa[l[i].t];
    }
    
    sort(l + 1, l + 1 + m, cmp);
    for(int i = 1; i <= m; ++i){
        if((!k && !l[i].val) || l[i].flag) continue;//是割桥或者鹅卵石路且k用完
        
        fa[l[i].s] = find(l[i].s);
        fa[l[i].t] = find(l[i].t);
        if(fa[l[i].t] != fa[l[i].s]){
            fa[fa[l[i].t]] = fa[l[i].s];
            ans[++a_cnt].s = l[i].s;
            ans[a_cnt].t = l[i].t;
            ans[a_cnt].val = l[i].val;
          	if(!l[i].val) k--;   //错误:把这个放在了外面
        }
    }

    if(k){
        printf("no solution\n");
        return 0;
    }
   
    for(int i = 1; i <= a_cnt; ++i){
        printf("%d %d %d\n", ans[i].s, ans[i].t, ans[i].val);
    }

    return 0;
}