#include <bits/stdc++.h>

using namespace std;

string input_file;
string output_file;
int qid;

const int MAX_N = 100000 + 5;
const int INF32 = 1e9;

int N, M, Q;
vector<int> e[MAX_N];
int q[MAX_N], qh, qt, dis[MAX_N], ans;

int main(int argc, char* argv[]) {
    assert(argc == 4);
    input_file = argv[1];
    output_file = argv[2];
    qid = atoi(argv[3]);

    FILE *fin = fopen(input_file.c_str(), "r");
    fscanf(fin, "%d%d%d", &N, &M, &Q);
    assert(qid <= Q);
    for (int i = 1; i <= M + qid; i ++) {
        int x, y;
        fscanf(fin, "%d%d", &x, &y);
        if (x != y) {
            e[x].push_back(y);
            e[y].push_back(x);
        }
    }
    fclose(fin);

    for (int i = 1; i <= N; i ++) {
        sort(e[i].begin(), e[i].end());
        int m = unique(e[i].begin(), e[i].end()) - e[i].begin();
        e[i].resize(m);
    }
    for (int s = 1; s <= N; s ++) {
        for (int i = 1; i <= N; i ++) {
            dis[i] = INF32;
        }
        dis[s] = 0;
        q[1] = s, qh = 1, qt = 2;
        while (qh != qt) {
            int u = q[qh ++], t = dis[u] + 1;
            for (int v: e[u]) {
                if (dis[v] > t) {
                    dis[v] = t;
                    q[qt ++] = v;
                }
            }
        }
        if (qh != N + 1) {
            printf("qh=%d\n", qh);
        }
        // assert(qh == N + 1);
        ans = max(ans, dis[q[N]]);
    }

    FILE *fout = fopen(output_file.c_str(), "a");
    fprintf(fout, "qid=%d, ans=%d\n", qid, ans);
    fclose(fout);
    return 0;
}