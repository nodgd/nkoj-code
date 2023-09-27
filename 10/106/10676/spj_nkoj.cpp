#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 1000 + 5;
const int MAX_V = 1000000 + 5;

int N, M, Ty;
char mp[MAX_N][MAX_N], vis[MAX_N][MAX_N];
int V, go[MAX_V], cnt[MAX_V], fath[MAX_V], dis[MAX_V], ans, user_ans;
set<pair<int,int>> S;

int get_fath(int i) {
    if (fath[i] != i) {
        int fa = fath[i];
        fath[i] = get_fath(fa);
        dis[i] += dis[fa];
    }
    return fath[i];
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d%d", &N, &M, &Ty);
    for (int i = 1, k = 1; i <= N; i ++) {
        fscanf(fin, "%s", mp[i] + 1);
        for (int j = 1; j <= M; j ++, k ++) {
            cnt[k] = mp[i][j] <= 'Z';
            mp[i][j] += cnt[k] * 32;
            fath[k] = k;
            if (mp[i][j] == 's') go[k] = k + M;
            if (mp[i][j] == 'n') go[k] = k - M;
            if (mp[i][j] == 'e') go[k] = k + 1;
            if (mp[i][j] == 'w') go[k] = k - 1;
        }
    }
    fclose(fin);

    for (int i = 1; i <= N * M; i ++) {
        if (get_fath(go[i]) != i) {
            fath[i] = go[i], dis[i] = 1;
        }
    }
    for (int i = 1; i <= N * M; i ++) {
        if (fath[i] != i) {
            cnt[get_fath(i)] += cnt[i];
        }
    }
    for (int i = 1; i <= N * M; i ++) {
        if (fath[i] == i) {
            ans += cnt[i] < dis[go[i]] + 1 ? cnt[i] : dis[go[i]] + 1;
        }
    }
    
    if (fscanf(fout, "%d", &user_ans) != 1 || user_ans != ans) {
        quitf(0, "wrong answer, line 1");
    }
    if (Ty) {
        for (int i = 1; i <= ans; i ++) {
            int x, y, t;
            if (fscanf(fout, "%d%d%d", &x, &y, &t) != 3 || 
                x < 1 || x > N || y < 1 || y > M || vis[x][y] ||
                t < 1 || t > 1e9) {
                quitf(0, "invalid output");
            }
            vis[x][y] = 1;
            x = (x - 1) * M + y;
            y = fath[x];
            t = (t + dis[x]) % (dis[go[y]] + 1);
            if (S.count(make_pair(y, t))) {
                quitf(0, "wrong answer, crash");
            }
            S.insert(make_pair(y, t));
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}