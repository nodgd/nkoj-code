#include<stdio.h>
#include<algorithm>
int col[105],tar[105],tmp[105];
struct edge {
    int v,next;
};
edge e[10005];
int en,last[105];
inline void add_edge(const int u,const int v) {
    e[++en]=/**/{v,last[u]};
    last[u]=en;
}
int vis[105];
int ptr[105];
int fa[105],dep[105];
int dfs(const int u,int n) {
    dep[u]=dep[fa[u]]+1;
    vis[u]=1,ptr[++n]=u;
    for(int i=last[u];i>0;i=e[i].next) {
        const int v(e[i].v);
        if(!vis[v]) {
            // printf("edge %d %d\n",u,v);
            fa[v]=u,n=dfs(v,n);
        }
    }
    return n;
}
struct operation {
    int t,u,v;
};
operation opt[20005];
int tot;
bool solve(const int n,const int k) {
    std::sort(ptr+1,ptr+n+1,[](const int &x,const int &y)->bool {
        return dep[x]>dep[y];
    });
    // printf("ptr =");
    // for(int i=1;i<=n;i++) {
    //     printf(" %d",ptr[i]);
    // }
    // printf("\n");
    int now[105]{},cnt[105]{};
    for(int i=1;i<=n;i++) {
        const int u(ptr[i]);
        ++now[col[u]],++cnt[tar[u]];
    }
    for(int i=0;i<k;i++) {
        // printf("%d: %d %d\n",i,now[i],cnt[i]);
        if(!now[i]&&cnt[i]) {
            return false;
        }
    }
    int fix[105]{};
    const auto find([&](const int c)->int {
        for(int i=1;i<=n;i++) {
            if(!fix[ptr[i]]&&col[ptr[i]]==c) {
                return ptr[i];
            }
        }
        __builtin_unreachable();
        return -1;
    });
    const auto exec([&](const int t,const int u,const int v)->void {
        // printf("exec %d %d %d\n",t,u,v);
        opt[++tot]=/**/{t,u,v};
        if(t==0) {
            col[u]=col[v];
        }
        else {
            std::swap(col[u],col[v]);
        }
    });
    int stk[105]{};
    const auto adjoin([&](const int u,const int v)->int {
        // printf("adjoin %d %d\n",u,v);
        int top(0);
        for(int _u=u,_v=v;_u!=_v;) {
            if(dep[_u]>dep[_v]) {
                stk[++top]=_u=fa[_u];
            }
            else {
                if(fa[_v]==u) {
                    return _v;
                }
                exec(1,_v,fa[_v]);
                _v=fa[_v];
            }
        }
        for(int i=top;i>1;i--) {
            exec(1,stk[i],stk[i-1]);
        }
        return stk[1];
    });
    const auto assign([&](const int u,const int v)->void {
        // printf("assign %d %d\n",u,v);
        exec(0,u,adjoin(u,v));
    });
    const auto move([&](const int u,const int v)->void {
        // printf("move %d %d\n",u,v);
        exec(1,u,adjoin(u,v));
    });
    for(int i=0;i<k;i++) {
        while(now[i]>cnt[i]) {
            int j(-1);
            for(int _j=0;_j<k;_j++) {
                if(now[_j]<cnt[_j]) {
                    j=_j;
                    break;
                }
            }
            if(j==-1) {
                __builtin_unreachable();
                return false;
            }
            assign(find(i),find(j));
            --now[i],++now[j];
        }
    }
    for(int i=1;i<=n;i++) {
        const int u(ptr[i]);
        if(col[u]!=tar[u]) {
            move(u,find(tar[u]));
        }
        fix[u]=1;
    }
    return true;
}
int main() {
    int n,m,k;
    scanf("%d%d%d",&n,&m,&k);
    for(int i=1;i<=n;i++) {
        scanf("%d",col+i);
    }
    __builtin_memcpy(tmp+1,col+1,n*sizeof(int));
    for(int i=1;i<=n;i++) {
        scanf("%d",tar+i);
    }
    for(int i=1;i<=m;i++) {
        int u,v;
        scanf("%d%d",&u,&v);
        add_edge(u,v);
        add_edge(v,u);
    }
    for(int i=1;i<=n;i++) {
        if(!vis[i]) {
            fa[i]=0;
            if(!solve(dfs(i,0),k)) {
                return puts("Impossible"),0;
            }
        }
    }
    for(int i=1;i<=n;i++) {
        printf("%d ",tmp[i]);
    }
    printf("\n");
    for(int j=1;j<=tot;j++) {
        if(opt[j].t==0) {
            tmp[opt[j].u]=tmp[opt[j].v];
        }
        else if(opt[j].t==1) {
            std::swap(tmp[opt[j].u],tmp[opt[j].v]);
        }
        for(int i=1;i<=n;i++) {
            printf("%d ",tmp[i]);
        }
        printf("\n");
    }
    return 0;
}