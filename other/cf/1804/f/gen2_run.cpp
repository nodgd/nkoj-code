#define __AVX__ 1
#define __AVX2__ 1
#define __SSE__ 1
#define __SSE2__ 1
#define __SSE2_MATH__ 1
#define __SSE3__ 1
#define __SSE4_1__ 1
#define __SSE4_2__ 1
#define __SSE_MATH__ 1
#define __SSSE3__ 1
#pragma GCC optimize("Ofast,no-stack-protector,unroll-loops,fast-math")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4.1,sse4.2,avx,avx2,popcnt,tune=native")
#include <immintrin.h>
#include <emmintrin.h>

#include <bits/stdc++.h>
#include <windows.h>

using namespace std;

const int MAX_N = 100000 + 32;
const int INF32 = 1e9;
const int TH = 8;

const string input_file = "data/6.in";
const string output_file = "data/6-0.out";

int N, M, Q, qid;
pair<int,int> ea[MAX_N], eb[MAX_N];
vector<int> e[MAX_N];
int ans[MAX_N];
int dfn[MAX_N], dfn_, id[MAX_N];

struct Para {
    int tid, pl, pr;
};
__m256i dis_[TH][MAX_N >> 3];
int q_[TH][MAX_N], res[TH];
HANDLE hMutex;

DWORD WINAPI solve_thread(LPVOID lpPara) {
    Para para = *(Para*)lpPara;
    __m256i* mdis = dis_[para.tid];
    int *dis = (int*)mdis;
    int mN = N / 8;
    int *q = q_[para.tid], qh, qt;
    for (int pi = para.pl; pi <= para.pr; pi ++) {
        int s = id[pi];
        if (pi == para.pl) {
            __m256i mINF32 = _mm256_set1_epi32(INF32);
            for (int i = 0; i <= mN; i ++) {
                mdis[i] = mINF32;
            }
        } else {
            __m256i mdelta = _mm256_set1_epi32(dis[s]);
            for (int i = 0; i <= mN; i ++) {
                mdis[i] = mdis[i] + mdelta;
            }
        }
        if (1) {
            dis[0] = 0;
            for (int i = 1; i < 8; i ++) {
                dis[N + i] = 0;
            }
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
        if (1) {
            __m256i mtmp = _mm256_set1_epi32(0);
            for (int i = 0; i <= mN; i ++) {
                mtmp = _mm256_max_epi32(mtmp, mdis[i]);
            }
            int *tmp = (int*)&mtmp;
            for (int i = 0; i < 8; i ++) {
                res[para.tid] = max(res[para.tid], tmp[i]);
            }
        }
    }
    time_t t = time(0);
    char tmp[233];
    strftime(tmp, sizeof(tmp), "%Y/%m/%d %X %A",localtime(&t));

    WaitForSingleObject(hMutex, INFINITE); 
    printf("qid=%d, thread %d finish, %s\n", qid, para.tid, tmp);
    ReleaseMutex(hMutex);
    return 0;
}

void dfs_init(int u) {
    dfn[u] = ++ dfn_, id[dfn_] = u;
    for (int v: e[u]) {
        if (!dfn[v]) {
            dfs_init(v);
        }
    }
}
void solve_one(int q) {
    printf("solve_one: q=%d\n", q);
    qid = q;
    for (int i = 1; i <= N; i ++) {
        e[i].clear();
    }
    for (int i = 1; i <= M; i ++) {
        int x = ea[i].first, y = ea[i].second;
        e[x].push_back(y);
        e[y].push_back(x);
    }
    for (int i = 1; i <= q; i ++) {
        int x = eb[i].first, y = eb[i].second;
        e[x].push_back(y);
        e[y].push_back(x);
    }
    for (int i = 1; i <= N; i ++) {
        sort(e[i].begin(), e[i].end());
        int n = unique(e[i].begin(), e[i].end()) - e[i].begin();
        e[i].resize(n);
        dfn[i] = 0, id[i] = 0;
    }
    dfn_ = 0;
    dfs_init(1);

    HANDLE th[TH];
    Para para[TH];
    int S = (N - 1) / TH + 1;
    for (int k = 0; k < TH; k ++) {
        para[k].tid = k;
        para[k].pl = k * S + 1;
        para[k].pr = min((k + 1) * S, N);
        res[k] = 0;
        th[k] = CreateThread(NULL, 0, solve_thread, &para[k], 0, NULL);
    }
    for (int k = 0; k < TH; k ++) {
        WaitForSingleObject(th[k], INFINITE);
    }
    ans[q] = 0;
    for (int k = 0; k < TH; k ++) {
        ans[q] = max(ans[q], res[k]);
    }
    
    FILE *fout = fopen(output_file.c_str(), "a");
    printf("qid=%d, ans=%d\n", q, ans[q]);
    fprintf(fout, "qid=%d, ans=%d\n", q, ans[q]);
    fclose(fout);
}
void solve_conq(int l, int r) {
    printf("solve_conq l=%d,ans=%d,  r=%d,ans=%d\n", l, ans[l], r, ans[r]);
    if (l + 1 == r) return;
    if (ans[l] == ans[r]) {
        FILE *fout = fopen(output_file.c_str(), "a");
        for (int i = l + 1; i < r; i ++) {
            if (ans[i] == 0) {
                ans[i] = ans[l];
                fprintf(fout, "qid=%d, ans=%d\n", i, ans[i]);
            }
        }
        fclose(fout);
        return;
    }
    int m = l + r >> 1;
    if (ans[m] == 0) solve_one(m);
    solve_conq(l, m);
    solve_conq(m, r);
}

int main() {
    FILE *fin = fopen(input_file.c_str(), "r");
    fscanf(fin, "%d%d%d", &N, &M, &Q);
    for (int i = 1; i <= M; i ++) {
        fscanf(fin, "%d%d", &ea[i].first, &ea[i].second);
    }
    for (int i = 1; i <= Q; i ++) {
        fscanf(fin, "%d%d", &eb[i].first, &eb[i].second);
    }
    fclose(fin);

    FILE *fout = fopen(output_file.c_str(), "r");
    if (fout) {
        int x, y;
        while (fscanf(fout, "qid=%d, ans=%d\n", &x, &y) == 2) {
            printf("read: qid=%d, ans=%d\n", x, y);
            ans[x] = y;
        }
        fclose(fout);
    }
    hMutex = CreateMutex(NULL, false, TEXT("MutexWrite"));

    if (ans[0] == 0) solve_one(0);
    if (ans[Q] == 0) solve_one(Q);
    solve_conq(0, Q);
    return 0;
}