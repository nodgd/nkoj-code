#include <stdio.h>
#include <vector>

using namespace std;

const int MAX_N = 300000 + 5;

int main() {
    int T, n = 300000, ans;
    static vector<int> divisor[MAX_N];
    for (int i = n; i >= 1; i --) {
        for (int j = i; j <= n; j += i) {
            divisor[j].push_back(i);
        }
    }
    FILE* fin = fopen("INPUT.TXT", "r");
    FILE* fout = fopen("OUTPUT.TXT", "r");
    fscanf(fin, "%d", &T);
    while (T --) {
        fscanf(fin, "%d", &n);
        ans = 0;
        static int vis[MAX_N];
        for (int i = 1; i <= n; i ++) {
            vis[i] = 0;
        }
        for (int a = 1; a <= n; a ++) {
            for (int ax = a; ax <= n; ax += a) {
                int by = n - ax;
                vector<int> &d = divisor[by];
                for (int i = 0, sz = d.size(); i < sz; i ++) {
                    if (d[i] > a) {
                        ans += vis[d[i]] != a;
                        vis[d[i]] = a;
                    } else {
                        break;
                    }
                }
            }
        }
        int user_ans;
        fscanf(fout, "%d", &user_ans);
        if (ans != user_ans) {
            printf("0\n");
            return 0;
        }
    }
    printf("1\n");
    return 0;
}