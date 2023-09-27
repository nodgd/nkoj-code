#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

typedef double f64;
const int MAX_V = 200 + 15;
const int MAX_E = 40000 + 5;
const f64 INF = 1e30;
const f64 EPS = 1e-8;

int N, M;
f64 Qv, Qa;
int V, E, S, T, elast[MAX_V], ecur[MAX_V];
struct Edge {
    int y, next;
    f64 c;
} e[MAX_E];
int dis[MAX_V], gap[MAX_V], q[MAX_V], qh, qt;
f64 ecf[MAX_E], ecw[MAX_E], vcf[MAX_V], vcw[MAX_V];

void add_edge(int x, int y, f64 c, f64 c_ = 0) {
    e[E].y = y, e[E].c = c;
    e[E].next = elast[x], elast[x] = E ++;
    e[E].y = x, e[E].c = c_;
    e[E].next = elast[y], elast[y] = E ++;
}

f64 isap(int u, f64 flow) {
    f64 flow_now = 0;
    if (u == T) return flow;
    for (int &j = ecur[u], v; j; j = e[j].next) {
        if (e[j].c > EPS && dis[u] == dis[v = e[j].y] + 1) {
            f64 f = isap(v, min(e[j].c, flow - flow_now));
            flow_now += f, e[j].c -= f, e[j ^ 1].c += f;
            if (flow - flow_now < EPS || dis[S] >= V) return flow_now;
        }
    }
    if (!-- gap[dis[u]]) dis[S] = V;
    ++ gap[++ dis[u]], ecur[u] = elast[u];
    return flow_now;
}

f64 run_maxflow() {
    for (int i = 1; i <= V; i ++) {
        dis[i] = V, gap[i] = 0;
    }
    q[qh = 0] = T, qt = 1, dis[T] = 0;
    while (qh != qt) {
        int u = q[qh ++];
        for (int j = elast[u], v; j; j = e[j].next) {
            if (dis[v = e[j].y] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q[qt ++] = v;
            }
        }
    }
    for (int i = 1; i <= V; i ++) {
        gap[dis[i]] ++, ecur[i] = elast[i];
    }
    f64 flow = 0;
    for (; dis[S] < V; flow += isap(S, INF));
    return flow;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d%lf%lf", &N, &M, &Qv, &Qa);
    E = 2, V = S = N + 1, T = 3;
    for (int i = 1; i <= M; i ++) {
        int x, y, c;
        fscanf(fin, "%d%d%d", &x, &y, &c);
        add_edge(x, y, c, c);
        if (fscanf(fout, "%lf %lf\n", &ecf[i], &ecw[i]) != 2) {
            quitf(0, "invalid output, flow");
        }
        ecf[i] *= Qv;
        if (ecf[i] * ecw[i] < 0 || abs(ecf[i] + ecw[i]) > c + 1e-4) {
            quitf(0, "wrong answer, flow error");
        }
    }
    add_edge(S, 1, 0);
    add_edge(S, 2, INF);
    f64 flow2 = run_maxflow();
    for (int i = 2; i <= M << 1; i += 2) {
        f64 c = e[i].c + e[i ^ 1].c;
        e[i].c = e[i ^ 1].c = c * 0.5;
    }
    e[M * 2 + 2].c = INF, e[M * 2 + 3].c = 0;
    e[M * 2 + 4].c = 0, e[M * 2 + 5].c = 0;
    f64 flow1 = run_maxflow();
    e[M * 2 + 4].c = INF, e[M * 2 + 5].c = 0;
    f64 flow0 = flow1 + run_maxflow();
    f64 f = max(min(flow0 * Qa, flow1), flow0 - flow2);
    f64 ans = pow(f / Qv, Qa) * pow(flow0 - f, 1 - Qa);
    f64 user_ans = 0;

    if (fscanf(fout, "%lf\n", &user_ans) != 1) {
        quitf(0, "invalid output, answer");
    }
    if (abs(user_ans - ans) > 1e-4) {
        quitf(0, "wrong answer, diff(answer) > 1e-4");
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }

    for (int i = 1; i <= M; i ++) {
        int x = e[i << 1 | 1].y , y = e[i << 1].y;
        vcf[x] -= ecf[i], vcf[y] += ecf[i];
        vcw[x] -= ecw[i], vcw[y] += ecw[i];
    }
    for (int i = 4; i <= N; i ++) {
        if (abs(vcf[i]) > 1e-4 || abs(vcw[i]) > 1e-4) {
            printf("[4-n]");
            quitf(0, "wrong answer, vertex flow_in != flow_out");
        }
    }
    if (abs(vcw[1]) > 1e-4 || abs(vcf[2]) > 1e-4)  {
        printf("[12]");
        quitf(0, "wrong answer, vertex flow_in != flow_out");
    }
    if (abs(f + vcf[1]) > 1e-4) {
        quitf(0, "wrong answer, method not match answer");
    }
    quitf(1, "ok");
    return 0;
}