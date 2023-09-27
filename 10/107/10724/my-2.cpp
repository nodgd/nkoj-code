#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int MAX_V = 1 << 20 | 5;
const int dx[] = {-1, -1, -1, 0, 1, 1, 1, 0};
const int dy[] = {-1, 0, 1, 1, 1, 0, -1, -1};

int T, N, Q;
int Ans, B, G;

int get_id(int x, int y) {
    return x << 10 | y;
}

struct Union {
    static int fath[MAX_V];
    static int get_fath(int i) {
        return i == fath[i] ? i : fath[i] = get_fath(fath[i]);
    }
    static void merge(int i, int j) {
        fath[get_fath(i)] = get_fath(j);
    }
};

struct Queue {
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

struct Block {
    static int bid[MAX_V];
    int gid, siz, src;

} b[MAX_V];

struct Group {
    int vmin, vmax, vnot, bcnt;
    vector<pair<int,int>> b;

    int index_of_id(int id) {
        for (int i = 0; i < (int)b.size(); i ++) {
            if (b[i].first == id) {
                return i;
            }
        }
        return -1;
    }
    int index_of_ty(int ty) {
        for (int i = 0; i < (int)b.size(); i ++) {
            if (b[i].second == ty) {
                return i;
            }
        }
        return -1;
    }

} g[MAX_V];

void init_all() {
    Ans = 0;

    // 初始化并查集
    for (int i = 0; i <= N + 1; i ++) {
        for (int j = 0; j <= N + 1; j ++) {
            int k = get_id(i, j);
            if (i < 1 || i > N || j < 1 || j > N) {
                Block::block_id[k] = -1;
                Union::fath[k] = 0;
            } else {
                Block::block_id[k] = 1;
                Union::fath[k] = k;
            }
        }
    }

    // 初始化成1组1块
    B = 1;
    b[1].gid = 1;
    b[1].siz = N * N;
    b[1].src = get_id(1, 1);
    
    G = 1;
    g[1].vmin = 1;
    g[1].vmax = N * N;
    g[1].vnot = -1;
    g[1].bcnt = 0;
    g[1].b.clear();
    g[1].b.push_back(make_pair(1, 0));
}

vector<int> get_near_dir(int x, int y) {
    // 看看相邻8格的并查集信息和块信息
    int nf[8], nb[8], ncnt = 0;
    for (int d = 0; d < 8; d ++) {
        int nx = x + dx[d], ny = y + dy[d];
        nf[d] = Union::get_fath(get_id(nx, ny));
        nb[d] = Block::bid[nx][ny];
        ncnt += nb[d] != -1;
    }
    printf("get_near_dir: ncnt=%d, (nf,nb)=", ncnt);
    for (int d = 0; d < 8; d ++) {
        printf("(%d,%d)", nf[d], nb[d]);
    }
    printf("\n");
    fflush(stdout);

    // 找相邻的未删除点，根据前驱后继二元组去除来自重复块的
    vector<int> near_dir;
    if (ncnt == 8) {
        near_dir.push_back(0);
    } else {
        set<pair<int,int>> flag_set;
        for (int d = 0; d < 8; d ++) {
            int dl = d, dr = d;
            for (; nb[dl & 7] != -1; dl --);
            for (; nb[dr & 7] != -1; dr ++);
            int f1 = nf[dl & 7], f2 = nf[dr & 7];
            if (f1 == f2) {
                near_dir.push_back(d);
            } else {
                if (f1 > f2) swap(f1, f2);
                if (!flag_set.count(make_pair(f1, f2))) {
                    flag_set.insert(make_pair(f1, f2));
                    near_dir.push_back(d);
                }
            }
            d = dr;
        }
    }
    assert(near_dir.size() <= 4);
    printf("get_near_dir: near_dir=");
    for (int d: near_dir) {
        printf("%d,", d);
    }
    printf("\n");
    return near_dir;
}

void check_group(int x, int y) {
    // 如果(x,y)所在的块，在它这个组内可能是特殊块，则要调整为非特殊块
    int p = get_id(x, y);
    int bi = Block::bid[p];
    int gi = b[bi].gid;
    int i = g[gi].index_of_id(bi);
    assert(i != -1);
    g[gi].b[i].second = 0;
    if (-- g[gi].bcnt == 1) {
        // 如果剩下的特殊块只有1个，则独立出去
        int j = g[gi].index_of_ty(1);
        assert(j != -1);
        int bj = g[gi].b[j].first;

        ++ G;
        g[G].vmin = g[gi].vmin;
        g[G].vmax = g[gi].vmin + b[bj].siz - 1;
        g[G].vnot = -1;
        g[G].bcnt = 0;
        g[G].b.clear();
        g[G].b.push_back(make_pair(bj, 0));
        assert(g[G].vmax + 1 == g[gi].vnot);

        g[gi].vmin = g[gi].vnot + 1;
        g[gi].vnot = -1;
        g[gi].b[j] = g[gi].b.back();
        g[gi].b.pop_back();
    }
}

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d", &N, &Q);
        init_all();
        for (int qid = 1; qid <= Q; qid ++) {
            int x, y;
            scanf("%d%d", &x, &y);
            x ^= Ans, y ^= Ans;
            assert(1 <= x && x <= N && 1 <= y && y <= N);
            
            vector<int> near_dir = get_near_dir(x, y);
            check_group(x, y);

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