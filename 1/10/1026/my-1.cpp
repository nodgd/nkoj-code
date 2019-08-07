#include <cstdio>

const int MAX_N = 20 + 5;
const int MAX_M = 20 + 5;
const int MAX_W = 400 + 5;
const int INF = 999999999;

int M, N;
int wp[MAX_W];
int wm[MAX_N][MAX_M];
int wt[MAX_N][MAX_M];
int mtl[MAX_M][MAX_W], mtr[MAX_M][MAX_W], mtn[MAX_M];
int pp[MAX_N], pt[MAX_N];

int main() {
    scanf("%d%d", &M, &N);
    for (int i = 1; i <= M * N; i ++) {
        scanf("%d", &wp[i]);
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            scanf("%d", &wm[i][j]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            scanf("%d", &wt[i][j]);
        }
    }
    for (int i = 1; i <= M; i ++) {
        mtn[i] = 1;
        mtl[i][1] = 0;
        mtr[i][1] = INF;
    }
    for (int i = 1; i <= M * N; i ++) {
        int pi = wp[i];
        pp[pi] ++;
        int mi = wm[pi][pp[pi]];
        int it = wt[pi][pp[pi]];
        int j;
        for (j = 1; j <= mtn[mi]; j ++) {
            if (mtr[mi][j] - mtl[mi][j] >= it && mtr[mi][j] - pt[pi] >= it) {
                break;
            }
        }
        int jl = mtl[mi][j];
        int jr = mtr[mi][j];
        int il = jl;
        if (il < pt[pi]) {
            il = pt[pi];
        }
        int ir = il + it;
        for (j ++; j <= mtn[mi]; j ++) {
            mtl[mi][j - 1] = mtl[mi][j];
            mtr[mi][j - 1] = mtr[mi][j];
        }
        mtn[mi] --;
        if (jl < il) {
            mtn[mi] ++;
            for (j = mtn[mi]; j >= 2; j --) {
                if (mtl[mi][j - 1] < jl) {
                    break;
                }
                mtl[mi][j] = mtl[mi][j - 1];
                mtr[mi][j] = mtr[mi][j - 1];
            }
            mtl[mi][j] = jl;
            mtr[mi][j] = il;
        }
        if (ir < jr) {
            mtn[mi] ++;
            for (j = mtn[mi]; j >= 2; j --) {
                if (mtl[mi][j - 1] < ir) {
                    break;
                }
                mtl[mi][j] = mtl[mi][j - 1];
                mtr[mi][j] = mtr[mi][j - 1];
            }
            mtl[mi][j] = ir;
            mtr[mi][j] = jr;
        }
        pt[pi] = ir;
    }
    int ans = 0;
    for (int i = 1; i <= N; i ++) {
        if (ans < pt[i]) {
            ans = pt[i];
        }
    }
    printf("%d\n", ans);
    return 0;
}