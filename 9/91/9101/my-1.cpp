#include <bits/stdc++.h>

using namespace std;

typedef double f64;
const int MAX_N = 80000 + 5;
const int MAX_E = MAX_N << 2;
const int MAX_Q = 300000 + 5;
const f64 EPS = 1e-10;
const f64 INF = 1e100;

int N, M, Q, E;
f64 ax[MAX_N], ay[MAX_N], at[MAX_N];
f64 bx[MAX_N], by[MAX_N], bt[MAX_N];
f64 et[MAX_E], ed[MAX_E], ee[MAX_E];
f64 ea[MAX_E], eb[MAX_E], ec[MAX_E], el[MAX_E];
int ei[MAX_E], ew[MAX_E];
f64 qc[MAX_Q], qt[MAX_Q];
int qf[MAX_Q], qi[MAX_Q];

void init_event() {
    ed[0] = (ax[0] - bx[0]) * (ax[0] - bx[0]) + (ay[0] - by[0]) * (ay[0] - by[0]);
    f64 tl = 0, tr;
    for (int i = 1, j = 1; i <= N || j <= M;) {
        tr = min(at[i], bt[j]);
        f64 avx = (ax[i] - ax[i - 1]) / (at[i] - at[i - 1]);
        f64 avy = (ay[i] - ay[i - 1]) / (at[i] - at[i - 1]);
        f64 asx = ax[i - 1] + (tl - at[i - 1]) * avx;
        f64 asy = ay[i - 1] + (tl - at[i - 1]) * avy;
        f64 bvx = (bx[j] - bx[j - 1]) / (bt[j] - bt[j - 1]);
        f64 bvy = (by[j] - by[j - 1]) / (bt[j] - bt[j - 1]);
        f64 bsx = bx[j - 1] + (tl - bt[j - 1]) * bvx;
        f64 bsy = by[j - 1] + (tl - bt[j - 1]) * bvy;
        f64 sx = asx - bsx;
        f64 sy = asy - bsy;
        f64 vx = avx - bvx;
        f64 vy = avy - bvy;
        f64 da = vx * vx + vy * vy;
        f64 db = sx * vx + sy * vy;
        f64 dc = sx * sx + sy * sy;
        f64 tm = INF;
        if (abs(da) > EPS) {
            tm = -db / da + tl;
        } else if (abs(db > EPS)) {
            tm = -dc / (db * 2) + tl;
        }
        // printf(":: i=%d, j=%d, tl=%.6lf, tr=%.6lf, tm=%.6lf\n", i, j, tl, tr, tm);
        if (tl < tm && tm < tr) {
            t = tm - tl;
            E ++, et[E] = tm, el[E] = tl;
            ea[E] = da, eb[E] = db, ec[E] = dc;
            ed[E] = da * t * t + 2 * db * t + dc;
        }
        t = tr - tl;
        E ++, et[E] = tr, el[E] = tl;
        ea[E] = da, eb[E] = db, ec[E] = dc;
        ed[E] = da * t * t + 2 * db * t + dc;
        i += at[i] == tr;
        j += bt[j] == tr;
        tl = tr;
    }
}

int main() {
    scanf("%d%d%d", &N, &M, &Q);
    scanf("%lf%lf%lf%lf", &ax[0], &ay[0], &bx[0], &by[0]);
    for (int i = 1; i <= N; i ++) {
        scanf("%lf%lf%lf", &ax[i], &ay[i], &at[i]);
    }
    for (int j = 1; j <= M; j ++) {
        scanf("%lf%lf%lf", &bx[j], &by[j], &bt[j]);
    }
    init_event();
    for (int i = 1; i <= Q; i ++) {
        scanf("%lf%d", &qc[i], &qf[i]);
        qi[i] = i;
    }
    sort(qi + 1, qi + 1 + Q, [] (int i, int j) {
        return qc[i] < qc[j];
    });
    for (int i = 0; i <= E; i ++) {
        ee[i] = ed[i];
        ed[i] = sqrt(ed[i]);
        ei[i] = i;
    }
    sort(ei, ei + 1 + E, [] (int i, int j) {
        return ed[i] < ed[j];
    });
    // for (int i = 1; i <= Q; i ++) {
    //     printf("qi[%d]=%d\n", i, qi[i]);
    // }
    for (int i = 1; i <= E; i ++) {
        if (i != 28409) continue;
        printf("i=%d, el=%.6lf, et=%.6lf, ", i, et[i - 1], et[i]);
        printf("ea=%.6lf, eb=%.6lf, ec=%.6lf:    ed=%.6lf\n", ea[i], eb[i], ec[i], ed[i]);
        auto getd = [&] (f64 t) {
            t -= el[i];
            t = ea[i] * t * t + 2 * eb[i] * t + ec[i];
            return sqrt(t);
        };
        f64 d1 = getd(et[i - 1]);
        f64 d2 = getd((et[i - 1] + et[i]) * 0.5);
        f64 d3 = getd(et[i]);
        printf("d=%lf,%lf,%lf\n", d1, d2, d3);
    }
    printf("\n");
    printf("E=%d\n", E);
    // return 0;

    for (int ii = 1, jj = 0; ii <= Q; ii ++) {
        int i = qi[ii], j;
        for (; jj <= E && ed[j = ei[jj]] < qc[i]; jj ++) {
            // printf("jj=%d, j=%d, ed=%.6lf\n", jj, j, ed[j]);
            if (j > 0) {
                int d = ed[j - 1] <= ed[j] ? -1 : 1;
                // printf("    k=%d, d=%d\n", j, d);
                for (int k = j; k <= E; k += k & -k) ew[k] += d;
            }
            if (j < E) {
                int d = ed[j] <= ed[j + 1] ? 1 : -1;
                // printf("    k=%d, d=%d\n", j + 1, d);
                for (int k = j + 1; k <= E; k += k & -k) ew[k] += d;
            }
        }
        if (i == 2) {
            printf("<2> ii=%d, i=%d, qc=%.6lf, qf=%d\n", ii, i, qc[i], qf[i]);
            for (int k = jj - 2; k <= jj + 2; k ++) {
                j = ei[k];
                printf("<2> k=%d, j=%d, ed=%.6lf,%.16lf\n", k, j, ed[j], ee[j]);
            }
        }
        j = 0;
        for (int s = 1 << 20, t = qf[i]; s; s >>= 1) {
            // printf("j=%d, s=%d, t=%d, ew=%d\n", j, s, t, j + s <= E ? ew[j + s] : 0);
            if (j + s <= E && t > ew[j + s]) {
                t -= ew[j + s], j += s;
            }
        }
        j ++;
        qt[i] = [&] () {
            // printf("q: i=%d, qc=%.6lf j=%d\n", i, qc[i], j);
            if (j > E) return -4.66;
            f64 a = ea[j], b = eb[j], c = ec[j];
            f64 t0 = el[j], tl = et[j - 1], tr = et[j];
            // printf("    a=%.6lf, b=%.6lf, c=%.6lf\n", a, b, c);
            // printf("    dl=%.6lf, dr=%.6lf, qc=%.6lf\n", 
            //     sqrt(a * (tl - t0) * (tl - t0) + 2 * b * (tl - t0) + c), 
            //     sqrt(a * (tr - t0) * (tr - t0) + 2 * b * (tr - t0) + c), 
            //     qc[i]
            // );
            if (abs(a) > EPS) {
                c -= qc[i] * qc[i];
                f64 d = b * b - a * c;
                // printf("    c=%.6lf, d=%.6lf\n", c, d);
                if (d < 0) return -4.66;
                d = sqrt(d) / a;
                f64 t = -b / a;
                // printf("    t=%.6lf, d=%.6lf\n", t, d);
                f64 t1 = t - d + t0, t2 = t + d + t0;
                // printf("    t1=%.6lf,t2 =%.6lf\n", t1, t2);
                if (t1 < tl || t1 > tr) t1 = t2;
                if (t1 < tl || t1 > tr) return -4.66;
                return t1;
            } else if (abs(b) > EPS) {
                c = qc[i] * qc[i] - c;
                f64 t = c / (b * 2) + t0;
                if (t < tl || t > tr) return -4.66;
                return t;
            }
            return -4.66;
        } ();
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%.10lf\n", qt[i]);
    }
    return 0;
}