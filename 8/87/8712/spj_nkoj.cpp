#include <cstdio>
#include <cstdlib>
#include <string>

////////////////////////////////////////////////////////////////
enum JudgeResut {
    _wa = 0,
    _ok = 1,
};
void quitf(JudgeResut res, const char* rep, ...) {
    printf("%d\n", (int)res);
    exit(0);
}
void assertf(bool x) {
    if (!x) quitf(_wa, "Assert failed!");
}
struct MyTestlibIO {
    FILE *f;
    int readInt() {
        int x = 0;
        if (fscanf(f, "%d", &x) != 1) quitf(_wa, "Read int failed!");
        return x;
    }
    int readInt(int l, int r) {
        int x = 0;
        if (fscanf(f, "%d", &x) != 1) quitf(_wa, "Read int failed!");
        if (x < l || x > r) quitf(_wa, "Read int failed!");
        return x;
    }
    std::string readToken() {
        static char buf[1 << 20];
        if (fscanf(f, "%s", buf) != 1) quitf(_wa, "Read token failed!");
        return buf;
    }
} inf, ouf;
void registerNKOJChecker() {
    inf.f = fopen("input.txt", "r");
    ouf.f = fopen("output.txt", "r");
    if (!inf.f || !ouf.f) quitf(_wa, "File not found!");
}
////////////////////////////////////////////////////////////////

signed main()
{
    registerNKOJChecker();
    int n=inf.readInt(),x[100010]={0},y[100010]={0},z[100010]={0};
    for ( int i=1;i<=n;i++ ) x[i]=inf.readInt(),y[i]=inf.readInt(),z[i]=inf.readInt();
    long long sumx=0,sumy=0,sumz=0,nowx=0,nowy=0,nowz=0; bool vis[100010]={false};
    for ( int i=1;i<=n;i++ ) sumx+=x[i],sumy+=y[i],sumz+=z[i];
    std::string s=ouf.readToken();
    if ( s!="Yes" ) quitf(_wa,"Wrong answer!");
    for ( int i=1;i<=(n+3)/2;i++ )
    {
        int p=ouf.readInt(1,n);
        if ( vis[p] ) quitf(_wa,"Illegal output!");
        vis[p]=true; nowx+=x[p]; nowy+=y[p]; nowz+=z[p];
    }
    if ( nowx<sumx-nowx or nowy<sumy-nowy or nowz<sumz-nowz ) quitf(_wa,"Wrong answer!");
    quitf(_ok,"Accepted.");
    return 0;
}
