#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(202307102);
int sid, pid;
char fn[1000];

const int MAX_N = 1000 + 5;

void gen_one(int N, int M, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    
    vector<pair<int,int>> e;
    set<pair<int,int>> es;
    M = min(M, N * (N - 1) / 2);
    M = min(M, 5000);
    M = max(M, N - 1);
    if (Ty == "line" || Ty == "star" || Ty == "zhua" || Ty == "tree") {
        M = N - 1;
        for (int i = 2; i <= N; i ++) {
            int j = i - 1;
            if (Ty == "star") j = 1;
            if (Ty == "zhua") j = Rand() % (N / 6) ? i - 1 : 1;
            if (Ty == "tree") {
                if (i <= N * 0.25) j = i >> 1;
                else if (i <= N * 0.5) j = i - 1;
                else if (i <= N * 0.75) j = Rand() % 3 + 1;
                else j = Rand() % (i - 1) + 1;
            }
            e.push_back(make_pair(j, i));
        }
        assert(e.size() == M);
    } else if (Ty == "circ"|| Ty == "jbig" || Ty == "jsml") {
        M = N;
        if (Ty == "circ") {
            e.push_back(make_pair(1, N));
            for (int i = 2; i <= N; i ++) {
                e.push_back(make_pair(i - 1, i));
            }
        } else {
            for (int i = 2; i <= N; i ++) {
                int j = i - 1 - Rand() % 5;
                j = max(j, 1);
                e.push_back(make_pair(j, i));
                es.insert(make_pair(i, j));
                es.insert(make_pair(j, i));
            }
            int k;
            do {
                if (Ty == "jbig") {
                    k = N - Rand() % (N / 3);
                } else if (Ty == "jsml") {
                    k = Rand() % (N / 3) + 2;
                } else {
                    assert(0);
                }
            } while (es.count(make_pair(1, k)));
            e.push_back(make_pair(1, k));
        }
    } else {
        if (Ty == "full") {
            assert(M == N * (N - 1) / 2);
            for (int i = 1; i <= N; i ++) {
                for (int j = i + 1; j <= N; j ++) {
                    e.push_back(make_pair(i, j));
                }
            }
        } else if (Ty == "rand") {
            for (int i = 2; i <= N; i ++) {
                int j = i - 1 - Rand() % 5;
                j = max(j, 1);
                e.push_back(make_pair(j, i));
                es.insert(make_pair(i, j));
                es.insert(make_pair(j, i));
            }
            for (int x, y; e.size() < M; ) {
                do {
                    x = Rand() % N + 1;
                    y = Rand() % N + 1;
                } while (x == y || es.count(make_pair(x, y)));
                e.push_back(make_pair(x, y));
                es.insert(make_pair(x, y));
                es.insert(make_pair(y, x));
            }
        } else {
            assert(0);
        }
    }

    fprintf(f, "%d %d\n", N, M);
    static int p[MAX_N], fath[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = fath[i] = i;
    function<int(int)> get_fath = [&] (int i) {
        return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
    };
    if (sid == 3 || pid == 14) {
        sort(p + 1, p + 1 + N);
    } else {
        shuffle(p + 1, p + 1 + N, Rand);
    }
    shuffle(e.begin(), e.end(), Rand);
    es.clear();
    for (int i = 0; i < M; i ++) {
        int x = e[i].first, y = e[i].second;
        assert(x != y);
        assert(!es.count(make_pair(x, y)));
        es.insert(make_pair(x, y));
        es.insert(make_pair(y, x));
        fath[get_fath(x)] = get_fath(y);
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", p[x], p[y]);
    }
    for (int i = 2; i <= N; i ++) {
        assert(get_fath(1) == get_fath(i));
    }
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}








int main() {
    sid = 1, pid = 0;
    gen_one(2, 1, "line");
    gen_one(3, 2, "line");
    gen_one(3, 3, "circ");
    gen_one(4, 3, "star");
    gen_one(4, 4, "circ");
    gen_one(4, 4, "rand");
    gen_one(4, 5, "rand");
    gen_one(4, 6, "rand");
    gen_one(20, 19, "line");
    gen_one(20, 19, "star");
    gen_one(20, 19, "zhua");
    gen_one(20, 19, "tree");
    gen_one(20, 19, "tree");
    gen_one(20, 20, "circ");
    gen_one(20, 20, "jbig");
    gen_one(20, 20, "jbig");
    gen_one(20, 20, "jsml");
    gen_one(20, 20, "jsml");
    gen_one(20, 25, "rand");
    gen_one(20, 30, "rand");
    gen_one(20, 35, "rand");
    gen_one(20, 40, "rand");
    gen_one(20, 50, "rand");
    gen_one(20, 100, "rand");
    gen_one(20, 120, "rand");
    gen_one(20, 170, "rand");
    gen_one(20, 190, "full");

    sid = 2, pid = 0;
    gen_one(2, 1, "full");
    gen_one(3, 3, "full");
    gen_one(4, 6, "full");
    gen_one(5, 10, "full");
    gen_one(50, 1225, "full");
    gen_one(100, 4950, "full");

    sid = 3, pid = 0;
    gen_one(2, 1, "line");
    gen_one(3, 2, "line");
    gen_one(4, 3, "line");
    gen_one(4, 3, "star");
    gen_one(20, 19, "tree");
    gen_one(100, 99, "line");
    gen_one(100, 99, "star");
    gen_one(100, 99, "zhua");
    gen_one(100, 99, "tree");
    gen_one(1000, 999, "line");
    gen_one(1000, 999, "star");
    gen_one(1000, 999, "zhua");
    gen_one(1000, 999, "tree");
    gen_one(1000, 999, "line");
    
    sid = 4, pid = 0;
    gen_one(3, 3, "circ");
    gen_one(5, 5, "circ");
    gen_one(20, 20, "circ");
    gen_one(100, 100, "circ");
    gen_one(100, 100, "jbig");
    gen_one(100, 100, "jsml");
    gen_one(1000, 1000, "circ");
    gen_one(1000, 1000, "jbig");
    gen_one(1000, 1000, "jsml");

    sid = 5, pid = 0;
    gen_one(101, 5000, "rand");
    gen_one(105, 5000, "rand");
    gen_one(120, 5000, "rand");
    gen_one(150, 5000, "rand");
    gen_one(200, 5000, "rand");
    gen_one(500, 5000, "rand");
    gen_one(1000, 5000, "rand");
    return 0;
}