#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 100000 + 5;

int n, m;
char a[MAX_N], b[MAX_N];

/**** 从https://qoj.ac/submission/64085找来一份std ****/
#define f(i,j,k) for(register int i=j;i<=k;++i)
#define g(i,j,k) for(register int i=j;i>=k;--i)
int solve() {
    static int s, l, c[MAX_N], d[MAX_N], e[MAX_N];
    n=strlen(a+1);
	m=strlen(b+1);
	e[0]=s=1;
	f(i,1,n){
		if(s<=m&&((a[i]==b[s]&&a[i+1]!=b[s])||(!e[i-1]&&a[i-1]!=b[s]&&a[i]==b[s])))e[i]=++s;
		c[i]=s-1;
	}
    //  -------------------maxl-------------------------------
    //	f(i,0,n+1)cout<<(i&&i<=n?a[i]:'/')<<" ";cout<<endl;
    //	f(i,0,n+1)cout<<(e[i]>1?b[e[i]-1]:'/')<<" ";cout<<endl;
    //	f(i,0,n+1)cout<<c[i]<<" ";cout<<endl;cout<<endl; 
    //  -------------------end--------------------------------
	f(i,0,n)e[i]=0;
	e[n+1]=d[n+1]=l=m+1;
	g(i,n,1){
		if(l>1&&a[i]==b[l-1])e[i]=--l;
		d[i]=l;
	}
    //  -------------------minr-------------------------------
    //	f(i,0,n+1)cout<<(i&&i<=n?a[i]:'/')<<" ";cout<<endl;
    //	f(i,0,n+1)cout<<(e[i]&&e[i]<=m?b[e[i]]:'/')<<" ";cout<<endl;
    //	f(i,0,n+1)cout<<d[i]<<" ";cout<<endl;cout<<endl;
    //  -------------------end--------------------------------
	f(i,1,n)if(c[i-1]==m&&c[i]==m&&a[i]!=a[n])goto maxl;if(c[n]==m)return 1;maxl:;
	f(i,1,n)if(d[i]==1&&d[i+1]==1&&a[1]!=a[i])goto minr;if(d[1]==1)return 1;minr:;
	f(i,1,n)if(c[i-1]==c[i]-1&&c[i]==d[i]&&d[i]+1==d[i+1])return 1;
	f(i,1,n)if(c[i-1]==c[i]&&c[i]+1==d[i]&&d[i]+1==d[i+1])return 1;
	return 0;
}
/**** ------------------------------------------------- ****/

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%s", a + 1);
    fscanf(fin, "%s", b + 1);
    fclose(fin);
    int res = solve();

    if (fscanf(fout, "%s", buf) != 1 || 
        strcmp(buf, "YES") && strcmp(buf, "NO")) {
        quitf(0, "invalid output, line 1");
    }
    if (!res) {
        if (strcmp(buf, "NO")) {
            quitf(0, "wrong answer, expect 'NO'");
        }
    } else {
        if (strcmp(buf, "YES")) {
            quitf(0, "wrong answer, expect 'YES'");
        }
        auto check = [] (int l, int r) {
            for (int j = l + 1; j <= r; j ++) {
                if (a[j] != a[l]) {
                    quitf(0, "wrong answer, S[l..r] not identical");
                }
            }
        };
        int l = 0, r;
        for (int i = 1; i <= m; i ++, l = r) {
            if (fscanf(fout, "%d", &r) != 1 || r <= l || r > n) {
                quitf(0, "invalid output, line 2");
            }
            if (a[r] != b[i]) {
                quitf(0, "wrong answer, S[p[i]] != T[i]");
            }
            check(l + 1, r - 1);
        }
        check(l + 1, n);
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}