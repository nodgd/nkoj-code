#include <cstdio>
#include <cmath>

using namespace std;

const double FRAC3 = 1.0 / 3;

double xa, ya;
double xb, yb;
double xc, yc;
double xd, yd;
double vp, vq, vr;

double f(double u, double v) {
    double xu = xa * (1 - u) + xb * u;
    double yu = ya * (1 - u) + yb * u;
    double xv = xc * (1 - v) + xd * v;
    double yv = yc * (1 - v) + yd * v;
    double dp = sqrt((xu - xa) * (xu - xa) + (yu - ya) * (yu - ya));
    double dq = sqrt((xv - xd) * (xv - xd) + (yv - yd) * (yv - yd));
    double dr = sqrt((xu - xv) * (xu - xv) + (yu - yv) * (yu - yv));
    return dp / vp + dq / vq + dr / vr;
}

double triple_search_cd(double u) {
    double l = 0, r = 1;
    while (r - l > 1e-10) {
        double md = (r - l) * FRAC3;
        double m1 = l + md, m2 = r - md;
        if (f(u, m1) < f(u, m2)) {
            r = m2;
        } else {
            l = m1;
        }
    }
    return f(u, (l + r) * 0.5);
}

double triple_search_ab() {
    double l = 0, r = 1;
    while (r - l > 1e-10) {
        double md = (r - l) * FRAC3;
        double m1 = l + md, m2 = r - md;
        if (triple_search_cd(m1) < triple_search_cd(m2)) {
            r = m2;
        } else {
            l = m1;
        }
    }
    return triple_search_cd((l + r) * 0.5);
}

int main() {
    scanf("%lf%lf%lf%lf", &xa, &ya, &xb, &yb);
    scanf("%lf%lf%lf%lf", &xc, &yc, &xd, &yd);
    scanf("%lf%lf%lf", &vp, &vq, &vr);
    printf("%.2lf", triple_search_ab());
    return 0;
}