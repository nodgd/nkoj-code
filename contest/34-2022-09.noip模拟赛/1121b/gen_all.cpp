#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1121b);
int sid, pid;
char fn[1000];

const int MAX_N = 2000 + 5;

int N, V;
pair<int, int> a[MAX_N];

void gen_write(int ty = 1) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    if (ty) {
        shuffle(a + 1, a + 1 + N, Rand);
    }
    set<pair<int,int>> s;
    int ok = 1;
    for (int i = 1; i <= N; i ++) {
        ok &= 1 <= a[i].first && a[i].first <= a[i].second && a[i].second <= V;
        ok &= s.count(a[i]) == 0;
        fprintf(f, "%d %d\n", a[i].first, a[i].second);
        s.insert(a[i]);
    }
    assert(ok);
    fclose(f);
    sprintf(fn, "my-2.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

void gen_12345() {
    printf("gen_12345\n");
    V = 20;
    N = 2;
    a[1] = make_pair(1, 4);
    a[2] = make_pair(3, 6);
    gen_write(0);

    N = 2;
    a[1] = make_pair(1, 5);
    a[2] = make_pair(2, 4);
    gen_write(0);

    N = 3;
    a[1] = make_pair(1, 2);
    a[2] = make_pair(2, 3);
    a[3] = make_pair(3, 4);
    gen_write(0);

    N = 3;
    a[1] = make_pair(1, 5);
    a[2] = make_pair(3, 8);
    a[3] = make_pair(5, 6);
    gen_write(0);
    
    N = 6;
    a[1] = make_pair(1, 3);
    a[2] = make_pair(4, 5);
    a[3] = make_pair(6, 7);
    a[4] = make_pair(8, 9);
    a[5] = make_pair(4, 9);
    a[6] = make_pair(9, 11);
    gen_write(0);
    gen_write(1);
}
void gen_maxout(int N_, int V_, int ty) {
    N = N_, V = V_;
    printf("gen_maxout: N=%d, V=%d\n", N, V);
    int n = N >> 1, t = V / n;
    set<pair<int,int>> s;
    for (int i = 1; i <= n; i ++) {
        int l = (i - 1) * t + 1;
        int r = i * t;
        r = min(r, V);
        assert(l <= r);
        a[i] = make_pair(l, r);
        s.insert(a[i]);
    }
    int k = ty == 1 ? 1 : ty == 3 ? n : 1 + n >> 1;
    t = a[k].second - a[k].first + 1;
    for (int i = s.size() + 1; i <= N && i <= n + t; i ++) {
        int l, r;
        do {
            l = a[k].first + Rand() % t;
            r = l;
            a[i] = make_pair(l, r);
        } while (s.count(a[i]));
        s.insert(a[i]);
    }
    for (int i = s.size() + 1; i <= N; i ++) {
        int l, r;
        do {
            l = Rand() % V + 1;
            r = l;
            a[i] = make_pair(l, r);
        } while (s.count(a[i]));
        s.insert(a[i]);
    }
    gen_write();
}
void gen_rand(int N_, int V_) {
    N = N_, V = V_;
    printf("gen_rand: N=%d, V=%d\n", N, V);
    set<pair<int,int>> s;
    for (int i = 1; i <= N; i ++) {
        int l, r;
        do {
            l = Rand() % V + 1;
            r = Rand() % V + 1;
            if (l > r) swap(l, r);
            a[i] = make_pair(l, r);
        } while (s.count(a[i]));
        s.insert(a[i]);
    }
    gen_write();
}
void gen_tree(int N_, int V_) {
    N = N_, V = V_;
    printf("gen_tree: N=%d, V=%d\n", N, V);
    static vector<int> son[MAX_N], d;
    for (int i = 1; i <= N; i ++) {
        int j = Rand() % i, t = Rand() % 4;
        if (i > 1 && t == 0) j = 0;
        if (i > 1 && t == 1) j = 1;
        son[j].push_back(i);
    }
    for (int i = 0; i <= N; i ++) {
        if (son[i].size()) {
            shuffle(son[i].begin(), son[i].end(), Rand);
        }
    }
    int pos = 1;
    d.clear();
    function<void(int)> dfs = [&] (int u) {
        int dl = 0, dr = 0, c = 0;
        if (son[u].size() == 1) {
            (Rand() & 1 ? dl : dr) ++;
        }
        a[u].first = pos;
        pos += dl;
        d.push_back(0);
        for (int v: son[u]) {
            pos += c > 0, c ++;
            dfs(v);
            d.push_back(0);
        }
        pos += dr;
        a[u].second = pos;
    };
    dfs(0);
    int n = d.size(), sum = V - a[0].second;
    for (int i = 0; i < n; i ++) {
        d[i] = Rand() % (sum + 1);
        if (i == n - 1) d[i] = sum;
    }
    sort(d.begin(), d.end());
    for (int i = n - 1; i > 0; i --) {
        d[i] -= d[i - 1];
    }
    shuffle(d.begin(), d.end(), Rand);
    pos = 0;
    function<void(int)> dfs2 = [&] (int u) {
        a[u].first += pos;
        pos += d.back();
        d.pop_back();
        for (int v: son[u]) {
            dfs2(v);
            pos += d.back();
            d.pop_back();
        }
        a[u].second += pos;
    };
    dfs2(0);
    for (int i = 0; i <= N; i ++) {
        son[i].clear();
    }
    gen_write(0);
}

int main() {
    sid = 1, pid = 0;
    gen_12345();
    for (int i = 1; i <= 3; i ++) {
        gen_maxout(10, 20, i);
    }
    for (int i = 1; i <= 5; i ++) {
        gen_rand(10, 20);
    }
    for (int i = 1; i <= 5; i ++) {
        gen_tree(10, 20);
    }

    sid = 2, pid = 0;
    for (int i = 1; i <= 3; i ++) {
        gen_maxout(20, 20, i);
    }
    for (int i = 1; i <= 5; i ++) {
        gen_rand(100, 20);
    }
    for (int i = 1; i <= 5; i ++) {
        gen_tree(20, 20);
    }

    sid = 3, pid = 0;
    for (int i = 1; i <= 3; i ++) {
        gen_maxout(100, 1e9, i);
    }
    for (int i = 1; i <= 5; i ++) {
        gen_rand(100, 1e9);
    }
    for (int i = 1; i <= 5; i ++) {
        gen_tree(100, 1e9);
    }
    
    sid = 4, pid = 0;
    for (int i = 1; i <= 5; i ++) {
        gen_tree(2000, 2000);
    }
    for (int i = 1; i <= 5; i ++) {
        gen_tree(2000, 1e9);
    }
    
    sid = 5, pid = 0;
    for (int i = 1; i <= 3; i ++) {
        gen_maxout(2000, 1e9, i);
    }
    for (int i = 1; i <= 5; i ++) {
        gen_rand(2000, 1e9);
    }
    for (int i = 1; i <= 5; i ++) {
        gen_tree(2000, 1e9);
    }

    return 0;
}