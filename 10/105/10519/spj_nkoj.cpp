#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

inline int read_int() {
    int x;
    int fl=fscanf(fin,"%d",&x); if(fl!=1) quitf(0,"RE");
    return x;
}

const int MAX_N = 200000 + 5;
const int MAX_M = 500000 + 5;

int T, N, M,deg[MAX_N],cnt[MAX_N];

vector <int> road[MAX_N];

char t[MAX_N],s[MAX_N];
int fl[200005],cnt1[200005],Deg[200005];
bool Fl=true; char now[200005];
void dfs(int u,int fa) {
	if(!Fl) return ;
	int son_cnt=0;
	for(int v:road[u]) {
		if(v==fa) continue;
		++son_cnt; dfs(v,u);
	}
	if(u==1){
		if(cnt1[u]*2<Deg[u]) {
			Fl=false;
			return ;
		} 
		if(!fl[u]) fl[u]=true;
	}else {
		if((cnt1[u]+1)*2<Deg[u]) {
			Fl=false;
			return ;
		}
		bool fl1; if(cnt1[u]*2>=Deg[u]) fl1=false; else fl1=true;
		if(fl[u]) {
			if(s[fa]==now[u]) ++cnt1[fa];
		} else {
			now[u]=s[fa]; fl[u]=true; ++cnt1[fa];
		}
		if(fl1) {
			if(fl[fa]) {
				if(now[fa]!=s[u]) {
					Fl=false;
					return ;
				}
			}else fl[fa]=true,now[fa]=s[u];
		}
	}
}
void solve(){
    Fl=true;
    dfs(1,-1); 
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }
    T = read_int();
    for (int tid = 1; tid <= T; tid ++) {
        N = read_int();
        for (int i = 1; i <= N; ++ i) deg[i] = cnt[i] = cnt1[i] = Deg[i] = fl[i] = 0,road[i].clear();
        for (int i = 1; i < N; i ++) {
            int x = read_int(), y = read_int();
            deg[x] ++, deg[y] ++; ++Deg[x]; ++Deg[y];
            road[x].push_back(y), road[y].push_back(x);
        }
        fscanf(fin,"%s", s + 1);
        solve();
        fscanf(fout, "%s", t+1);
        if(!Fl) {
            if(strlen(t+1)!=2||t[1]!='-'||t[2]!='1') quitf(0, "wrong answer: 1");
        } else {
            if(strlen(t+1)!=N) quitf(0, "wrong answer: 2");
            bool fl2=true; for(int i=1;i<=N;++i) if(t[i]!='B' && t[i]!='W') fl2=false;
            if(!fl2) quitf(0,"wrong answer: 3");
            for(int i=1;i<=N;++i) for(int v:road[i]) if(s[v]==t[i]) ++cnt[v];
            for(int i=1;i<=N;++i) if(cnt[i]*2<Deg[i]) quitf(0,"wropng answer: 4");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}
