#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int MAX_V = 1 << 20 | 5;
const int dx[] = {-1, -1, -1, 0, 1, 1, 1, 0};
const int dy[] = {-1, 0, 1, 1, 1, 0, -1, -1};

int T, N, Q, V, ans;
int color[MAX_N][MAX_N], vis[MAX_N][MAX_N], vis_;
int K, siz[MAX_V], vmin[MAX_V], vmax[MAX_V], vhub[MAX_V], fath[MAX_V];
vector<int> src[MAX_V];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}
int get_id(int x, int y) {
    return x << 10 | y;
}

struct MyQueue {
    int qh, qt, q[MAX_V];
    void clear() {
        qh = qt = 0;
    }
    void push(int x) {
        q[qt ++] = x;
    }
    int front() {
        return q[qh];
    }
    void pop() {
        qh ++;
    }
    bool empty() {
        return qh == qt;
    }
} q[4];

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d", &N, &Q);

        // 初始化并查集和染色
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                color[i][j] = 1;
                vis[i][j] = 0;
                fath[get_id(i, j)] = get_id(i, j);
            }
        }
        vis_ = 0;
        K = 1;
        siz[1] = N * N;
        src[1].clear();
        src[1].push_back(get_id(1, 1));
        vmin[1] = 1;
        vmax[1] = N * N;
        vhub[1] = -1;
        for (int i = 0; i <= N + 1; i ++) {
            color[0][i] = -1;
            fath[get_id(0, i)] = 0;
            color[N + 1][i] = -1;
            fath[get_id(N + 1, i)] = 0;
            color[i][0] = -1;
            fath[get_id(i, 0)] = 0;
            color[i][N + 1] = -1;
            fath[get_id(i, N + 1)] = 0;
        }

        ans = 0;
        for (int qid = 1; qid <= Q; qid ++) {
            int x, y;
            scanf("%d%d", &x, &y);
            x ^= ans, y ^= ans;
            assert(1 <= x && x <= N && 1 <= y && y <= N);
            
            // 看看8个方向的情况
            int nf[8], nc[8], ncc = 0;
            for (int d = 0; d < 8; d ++) {
                int nx = x + dx[d], ny = y + dy[d];
                nf[d] = get_fath(get_id(nx, ny));
                nc[d] = color[nx][ny];
                ncc += nc[d] != -1;
            }
            printf("main::ncc=%d, (nf,nc)=", ncc);
            for (int i = 0; i < 8; i ++) {
                printf("(%d,%d)", nf[i], nc[i]);
            }
            printf("\n");
            fflush(stdout);


            // 将相邻的未删除点按前驱后继的无序二元组分类，每个区域得到1个起点
            vector<int> dd;
            if (ncc == 8) {
                dd.push_back(0);
            } else {
                set<pair<int,int>> ds;
                for (int d = 0; d < 8; d ++) {
                    if (nc[d] == -1) continue;
                    int dl = d, dr = d;
                    for (; nc[dl & 7] != -1; dl --);
                    for (; nc[dr & 7] != -1; dr ++);
                    printf("    d=%d, dl=%d, dr=%d\n", d, dl, dr);
                    fflush(stdout);
                    int f1 = nf[dl & 7], f2 = nf[dr & 7];
                    if (f1 == f2) {
                        dd.push_back(d);
                    } else {
                        if (f1 > f2) swap(f1, f2);
                        if (!ds.count(make_pair(f1, f2))) {
                            ds.insert(make_pair(f1, f2));
                            dd.push_back(d);
                        }
                    }
                    d = dr;
                }
            }

            // 维护连通块信息
            int D = dd.size();
            assert(1 <= D && D <= 4);
            printf("D=%d, dd=", D);
            for (int d: dd) printf("%d,", d);
            printf("\n");
            fflush(stdout);
            int c = color[x][y];

            // 如果是多块共享值域，则先分离当前块
            if (src[c].size() > 1) {
                printf("main: src.size() > 1\n");
                fflush(stdout);
                K ++;
                siz[K] = 1;
                q[0].clear();
                q[0].push(get_id(x, y));
                vis[x][y] = ++ vis_;
                color[x][y] = K;
                while (!q[0].empty()) {
                    int p = q[0].front();
                    q[0].pop();
                    int px = p >> 10, py = p & 1023;
                    for (int d = 1; d < 8; d += 2) {
                        int nx = px + dx[d], ny = py + dy[d];
                        if (color[nx][ny] != -1 && vis[nx][ny] != vis_) {
                            vis[nx][ny] = vis_;
                            color[nx][ny] = K;
                            siz[K] ++;
                            q[0].push(get_id(nx, ny));
                        }
                    }
                }
                vmax[K] = vmax[c];
                vmin[K] = vmax[K] - siz[K] + 1;
                siz[c] -= siz[K];
                vmax[c] = vmin[c] + siz[c] - 1;
                src[K].clear();
                src[K].push_back(get_id(x, y));
                for (int i = 0; i < (int)src[c].size(); i ++) {
                    int p = src[c][i];
                    int px = p >> 10, py = p & 1023;
                    if (color[px][py] == K) {
                        src[c][i] = src[c].back();
                        src[c].pop_back();
                        i --;
                    }
                }
                c = K;
            }

            assert(src[c].size() == 1);
            if (dd.size() <= 1) {
                // 删除当前点后，连通块没有划分成多块
                printf("main::dd.size() <= 1\n");
                ans = vmax[c];
                vmax[c] --;
                siz[c] --;
                if (siz[c] && src[c][0] == get_id(x, y)) {
                    // 剩余区域非空，但起点需要更换
                    printf("main: reset src\n");

                    assert(dd.size() == 1);
                    int d = dd[0], nx = x + dx[d], ny = y + dy[d];
                    printf("    d=%d, nx=%d, ny=%d\n", d, nx, ny);

                    src[c][0] = get_id(nx, ny);
                }
                color[x][y] = -1;
            } else {
                // 删除当前点后，连通块被划分成多块
                printf("main::dd.size()>1  bfs\n");
                fflush(stdout);
                // 初始化并行BFS
                for (int i = 0; i < D; i ++) {
                    q[i].clear();
                    int d = dd[i], nx = x + dx[d], ny = y + dy[d];
                    printf("q[%d] <- (%d,%d)\n", i, nx, ny);
                    q[i].push(get_id(nx, ny));
                }
                vis[x][y] = ++ vis_;
                vector<int> I;
                I.clear();
                while (1) {
                    // 选个目前最少的队列
                    int qtmx = -1, qtmn = 1e9, qi = -1, qc = 0;
                    for (int i = 0; i < D; i ++) {
                        if (q[i].empty()) {
                            qtmx = max(qtmx, q[i].qt);
                        } else {
                            qc ++;
                            if (qtmn > q[i].qt) {
                                qtmn = q[i].qt, qi = i;
                            }
                        }
                    }
                    printf("bfs:: qtmn=%d,qi=%d,qc=%d, qtmx=%d\n", qtmn, qi, qc, qtmx);
                    fflush(stdout);
                    if (qc <= 1 && qtmx < qtmn) {
                        if (qc == 1) {
                            I.push_back(qi);
                        }
                        break;
                    }
                    // 搜一步    
                    int p = q[qi].front();
                    q[qi].pop();
                    int px = p >> 10, py = p & 1023;
                    printf("    (%d,%d)\n", px, py);
                    for (int d = 1; d < 8; d += 2) {
                        int nx = px + dx[d], ny = py + dy[d];
                        if (color[nx][ny] != -1 && vis[nx][ny] != vis_) {
                            printf("    (%d,%d)->(%d,%d)\n", px, py, nx, ny);
                            vis[nx][ny] = vis_;
                            q[qi].push(get_id(nx, ny));
                        }
                    }
                }

                // 如果全都搜完了，可能会有并列的最大块，要全部找出来
                printf("I=");
                for (int i: I) printf("%d,", i);
                printf("\n");
                int inI[10];
                if (I.empty()) {
                    int qtmx = -1;
                    for (int i = 0; i < D; i ++) {
                        if (qtmx < q[i].qt) {
                            qtmx = q[i].qt;
                        }
                    }
                    for (int i = 0; i < D; i ++) {
                        if (qtmx == q[i].qt) {
                            I.push_back(i);
                        }
                    }
                }
                printf("I=");
                for (int i: I) printf("%d,", i);
                printf("\n");
                for (int i = 0; i < D; i ++) {
                    inI[i] = 0;
                }
                for (int i: I) {
                    inI[i] = 1;
                }

                // 所有最大块都可以放最小值，但实际上只有一块是最小值，以后才能确定
                // 例如分成4块，大小是5,5,5,3，则枢纽ans=vmin+5，必有一块5的值域为[vmin,vmin+4]，其他三块值域共享[vmin+6,vmax]
                // 但是不知道是哪一块5的值域是[vmin,vmin+4]，要以后在任意某块5里面填入一项，才能排除它，排除两块才确定剩下一块
                // 另外三块共享值域时[]，后续填入仍然共享

                // 把所有的非最大块重新成新的染色，设置起点集合
                // 并列最大块保留原来的颜色，重置起点集合
                K ++;
                siz[K] = 0;
                src[K].clear();
                src[c].clear();
                for (int i = 0; i < D; i ++) {
                    if (inI[i]) {
                        src[c].push_back(q[i].q[0]);
                    } else {
                        siz[K] += q[i].qt;
                        src[K].push_back(q[i].q[0]);
                        for (int j = 0; j < q[i].qt; j ++) {
                            int p = q[i].q[j];
                            int px = p >> 10, py = p & 1023;
                            color[px][py] = K;
                        }
                    }
                }
                vmax[K] = vmax[c];
                vmin[K] = vmax[K] - siz[K] + 1;
                ans = vmin[K] - 1;
                siz[c] -= siz[K] + 1;
                vmax[c] = vmin[c] + siz[c] - 1;
            }

            // 连通块处理完了，该处理并查集了
            for (int d = 0; d < 8; d ++) {
                int nx = x + dx[d], ny = y + dy[d];
                if (color[nx][ny] == -1) {
                    int p = get_id(x, y), np = get_id(nx, ny);
                    fath[get_fath(p)] = get_fath(np);
                }
            }
            color[x][y] = -1;
            // printf("%d%c", ans, qid < Q ? ' ' : '\n');

            printf("ans=%d\n", ans);
            printf("color=\n");
            for (int i = 0; i <= N + 1; i ++) {
                for (int j = 0; j <= N + 1; j ++) {
                    printf("%3d%c", color[i][j], j <= N ? ' ' : '\n');
                }
            }
            printf("K=%d\n", K);
            for (int i = 1; i <= K; i ++) {
                printf("i=%d, siz=%d, vmin=%d,vmax=%d, src=", i, siz[i], vmin[i], vmax[i]);
                for (int p: src[i]) {
                    int px = p >> 10, py = p & 1023;
                    printf("(%d,%d)", px, py);
                }
                printf("\n");
            }
            printf("\n");
            fflush(stdout);
        }
    }
    return 0;
}