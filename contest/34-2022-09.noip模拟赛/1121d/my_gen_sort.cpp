#include <bits/stdc++.h>

using namespace std;

char buf[1 << 20];
int N, Q;
string q[200000 + 5];

bool cmp(const string &a, const string &b) {
    return a[0] < b[0];
}
int main(int argc, char* argv[]) {
    assert(argc == 2);
    FILE *f = fopen(argv[1], "r");
    fscanf(f, "%d %d\n", &N, &Q);
    for (int i = 1; i <= Q; i ++) {
        fscanf(f, "%[^\n]\n", buf);
        q[i] = buf;
    }
    fclose(f);
    sort(q + 1, q + 1 + Q, cmp);
    f = fopen(argv[1], "w");
    fprintf(f, "%d %d\n", N, Q);
    for (int i = 1; i <= Q; i ++) {
        fprintf(f, "%s\n", q[i].c_str());
    }
    fclose(f);
    return 0;
}