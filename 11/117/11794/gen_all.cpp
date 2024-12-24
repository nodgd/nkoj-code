#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11794);
int sid, pid;
char fn[1000 + 5];

void gen_one() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    printf("%s\n", fn);

    int T = 60, N = 0;
    static char s1[60 + 5], s2[60 + 5], s[180 + 5];

    fprintf(f, "%d %d\n", T, sid);
    for (int tid = 1; tid <= T; tid ++) {
        N = tid;
        fprintf(f, "%d\n", N);
        do {
            for (int i = 0; i <= N; i ++) {
                s1[i] = s2[i] = '1';
            }
            if (sid == 2 || sid == 5) {
                int p1 = Rand() % N;
                int p2 = Rand() % N;
                for (int i = 1; i <= p1; i ++) {
                    int j;
                    do {
                        j = Rand() % (N + 1);
                        if (sid == 2 && pid == 3 && N == T) {
                            j = max(j, (int)(Rand() % (N + 1)));
                        }
                    } while (s1[j] == '0');
                    s1[j] = '0';
                }
                for (int i = 1; i <= p2; i ++) {
                    int j;
                    do {
                        j = Rand() % (N + 1);
                        if (sid == 2 && pid == 3 && N == T) {
                            j = max(j, (int)(Rand() % (N + 1)));
                        }
                    } while (s2[j] == '0');
                    s2[j] = '0';
                }
            }
        } while (string(s1).find('1') + string(s2).find('1') > N);
        s1[N + 1] = s2[N + 1] = 0;
        fprintf(f, "%s\n", s1);
        fprintf(f, "%s\n", s2);

        vector<pair<int,int>> xy;
        for (int x = 0; x <= N; x ++) {
            if (s1[x] == '1') {
                for (int y = 0; x + y <= N; y ++) {
                    if (s2[y] == '1') {
                        xy.push_back(make_pair(x, y));
                    }
                }
            }
        }
        int x, y, z;
        shuffle(xy.begin(), xy.end(), Rand);
        x = xy[0].first;
        y = xy[0].second;
        z = N - x - y;

        vector<string> vs;
        for (int i = 1; i <= x; i ++) {
            vs.push_back(string("ABC"));
        }
        for (int i = 1; i <= y; i ++) {
            vs.push_back(string("BCA"));
        }
        for (int i = 1; i <= z; i ++) {
            vs.push_back(string("CAB"));
        }
        for (int i = N * 3; i >= 1; i --) {
            int j;
            do {
                j = Rand() % N;
            } while (vs[j].size() == 0);
            s[i] = vs[j].back();
            vs[j].pop_back();
        }
        s[N * 3 + 1] = 0;
        int p = Rand() % (N * 2 + 1) + N;
        if (sid == 3) p = N * 3;
        if (sid == 2) {
            p = 0;
            if (Rand() % 3) {
                shuffle(s + 1, s + 1 + N * 3, Rand);
            }
            if (pid == 3) {
                sort(s + 1, s + 1 + N * 3, greater<char>());
            }
        }
        for (int i = 1; i <= p; i ++) {
            int j;
            do {
                j = Rand() % (N * 3) + 1;
            } while (s[j] == '?');
            s[j] = '?';
        }
        fprintf(f, "%s\n", s + 1);
        fflush(f);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one();
    gen_one();

    sid = 2, pid = 0;
    gen_one();
    gen_one();
    gen_one();

    sid = 3, pid = 0;
    gen_one();

    sid = 4, pid = 0;
    gen_one();
    gen_one();

    sid = 5, pid = 0;
    gen_one();
    gen_one();
}