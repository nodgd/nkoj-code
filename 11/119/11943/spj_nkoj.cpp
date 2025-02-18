#include <fstream>
#include <algorithm>
#include <vector>
#include <string>
#include <bitset>

using namespace std;

int main(int argc, char *argv[])
{
	ios::sync_with_stdio(0);
	
	fstream in,out;
	in.open("input.txt",ios::in);
	out.open("output.txt",ios::in);
	in.tie(0);out.tie(0);
    int n,p,M;
	in>>n>>p>>M;
    vector<vector<bool>> e(n * 2, vector<bool>(n * 2, false));
    for (int i = 0; i < p; i++)
    {
        int a,b;
		in>>a>>b;
		if(a>b)swap(a,b);
        a--, b--;
        e[a][b] = true;
    }
    int m;
	out>>m;
    vector<string> s(2 * n);
    for (int i = 0; i < 2 * n; i++)
    {
		out>>s[i];
        if ((int)s[i].size() != m)
		{printf("0");return 0;}
    }
    vector<string> t = s;
    sort(t.begin(), t.end());
    for (int i = 1; i < (int)t.size(); i++)
        if (t[i] == t[i - 1]){printf("0");return 0;}
    if (n <= 100)
    {
        const int M = 10200;
        vector<bitset<M * 3>> val(2 * n);
        for (int i = 0; i < 2 * n; i++)
        {
            for (int j = 0; j < (int)s[i].size(); j++)
                if (s[i][j] == 'A')
                    val[i][3 * j] = 1;
                else if (s[i][j] == 'B')
                    val[i][3 * j + 1] = 1;
                else if (s[i][j] == 'C')
                    val[i][3 * j + 2] = 1;
                else {printf("0");return 0;}
        }
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++)
                if (!((val[u] & val[v]).any())){printf("0");return 0;}
        for (int u = n; u < 2 * n; u++)
            for (int v = n; v < 2 * n; v++)
                if (!((val[u] & val[v]).any())){printf("0");return 0;}
        for (int u = 0; u < n; u++)
            for (int v = n; v < 2 * n; v++)
                if (e[u][v])
                {
                    if (!((val[u] & val[v]).any())){printf("0");return 0;}
                }
                else
                {
                    if ((val[u] & val[v]).any()){printf("0");return 0;}
                }
        printf("1");
    }
    else
    {
        const int M = 3000;
        vector<bitset<M * 3>> val(2 * n);
        for (int i = 0; i < 2 * n; i++)
        {
            for (int j = 0; j < (int)s[i].size(); j++)
                if (s[i][j] == 'A')
                    val[i][3 * j] = 1;
                else if (s[i][j] == 'B')
                    val[i][3 * j + 1] = 1;
                else if (s[i][j] == 'C')
                    val[i][3 * j + 2] = 1;
                else {printf("0");return 0;}
        }
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++)
                if (!((val[u] & val[v]).any())){printf("0");return 0;}
        for (int u = n; u < 2 * n; u++)
            for (int v = n; v < 2 * n; v++)
                if (!((val[u] & val[v]).any())){printf("0");return 0;}
        for (int u = 0; u < n; u++)
            for (int v = n; v < 2 * n; v++)
                if (e[u][v])
                {
                    if (!((val[u] & val[v]).any())){printf("0");return 0;}
                }
                else
                {
                    if ((val[u] & val[v]).any()){printf("0");return 0;}
                }
		printf("1");
    }
    return 0;
}
