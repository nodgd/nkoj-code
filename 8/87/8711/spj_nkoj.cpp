int _ans = 0;
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <algorithm>
#include <vector>
#include <set>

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

int a[10][10],op[30];
signed main()
{
	registerNKOJChecker();
	for ( int i=1;i<=6;i++ ) for ( int j=1;j<=6;j++ ) a[i][j]=inf.readInt();
	for ( int i=1;i<=6;i++ ) for ( int j=1;j<=6;j++ ) if ( a[i][j]==a[i][j+1] ) op[a[i][j]]=1;
	for ( int i=1;i<=6;i++ ) for ( int j=1;j<=6;j++ ) if ( a[i][j]==a[i+1][j] ) op[a[i][j]]=2;
	int n=_ans,m=ouf.readInt();
	if ( m!=n ) quitf(_wa,"Wrong answer! expected = %d, found = %d.",n,m);
	for ( int T=1;T<=m;T++ )
	{
		int p=ouf.readInt(); std::string c=ouf.readToken(); int x=ouf.readInt();
		if ( c!="L" and c!="R" and c!="D" and c!="U" ) quitf(_wa,"Illegal output.");
		if ( c=="L" )
		{
			for ( int i=1;i<=6;i++ ) for ( int j=1;j<=6;j++ ) if ( a[i][j]==p )
			{
				bool flag=(op[a[i][j]]==1)&&(x>0)&&(1<=j-x)&&(j-x<=6);
				for ( int k=1;flag and k<=x;k++ ) flag&=(a[i][j-k]==0);
				if ( !flag ) quitf(_wa,"Illegal move.");
				a[i][j-x]=a[i][j]; a[i][j]=0;
			}
		}
		if ( c=="R" )
		{
			for ( int i=1;i<=6;i++ ) for ( int j=6;j>=1;j-- ) if ( a[i][j]==p )
			{
				bool flag=(op[a[i][j]]==1)&&(x>0)&&(1<=j+x)&&(j+x<=6);
				for ( int k=1;flag and k<=x;k++ ) flag&=(a[i][j+k]==0);
				if ( !flag ) quitf(_wa,"Illegal move.");
				a[i][j+x]=a[i][j]; a[i][j]=0;
			}
		}
		if ( c=="D" )
		{
			for ( int i=6;i>=1;i-- ) for ( int j=1;j<=6;j++ ) if ( a[i][j]==p )
			{
				bool flag=(op[a[i][j]]==2)&&(x>0)&&(1<=i+x)&&(i+x<=6);
				for ( int k=1;flag and k<=x;k++ ) flag&=(a[i+k][j]==0);
				if ( !flag ) quitf(_wa,"Illegal move.");
				a[i+x][j]=a[i][j]; a[i][j]=0;
			}
		}
		if ( c=="U" )
		{
			for ( int i=1;i<=6;i++ ) for ( int j=1;j<=6;j++ ) if ( a[i][j]==p )
			{
				bool flag=(op[a[i][j]]==2)&&(x>0)&&(1<=i-x)&&(i-x<=6);
				for ( int k=1;flag and k<=x;k++ ) flag&=(a[i-k][j]==0);
				if ( !flag ) quitf(_wa,"Illegal move.");
				a[i-x][j]=a[i][j]; a[i][j]=0;
			}
		}
	}
	if ( a[3][5]!=1 or a[3][6]!=1 ) quitf(_wa,"Wrong answer!");
	// for ( int i=1;i<=6;i++ ) for ( int j=1;j<=6;j++ ) std::cerr<<a[i][j]<<" \n"[j==6];
	quitf(_ok,"The answer is correct.");
	return 0;
}
