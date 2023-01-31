#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(1782 * 'H');
int pid;
char fn[1000];

void gen_small(int ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    int S = ty == 1 ? 1600 : 40000;
    vector<pair<int,int>> hw;
    while (S && hw.size() < 100) {
        int h, w;
        do {
            h = Rand() % 5 + 1;
            w = Rand() % 5 + 1;
        } while (h * w > S);
        S -= h * w;
        hw.push_back(make_pair(h, w));
    }
    shuffle(hw.begin(), hw.end(), Rand);
    fprintf(f, "%d\n", (int)hw.size());
    for (auto t: hw) {
        int h = t.first, w = t.second, k;
        do {
            k = Rand() % 3;
        } while (k > h * w);
        fprintf(f, "%d %d %d\n", h, w, k);
        set<pair<int,int>> pos;
        for (int i = 1; i <= k; i ++) {
            int x, y;
            do {
                x = Rand() % h + 1;
                y = Rand() % w + 1;
            } while (pos.count(make_pair(x, y)));
            fprintf(f, "%d %d\n", x, y);
            pos.insert(make_pair(x, y));
        }
    }
    fclose(f);
}
void gen_rand(int ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    int S = ty == 1 ? 1600 : 40000;
    int n = ty == 1 ? 20 : 100;
    vector<pair<int,int>> hw;
    while (S && hw.size() < 100) {
        int h, w;
        do {
            h = Rand() % n + 1;
            w = Rand() % n + 1;
        } while (h * w > S);
        S -= h * w;
        hw.push_back(make_pair(h, w));
    }
    shuffle(hw.begin(), hw.end(), Rand);
    fprintf(f, "%d\n", (int)hw.size());
    for (auto t: hw) {
        int h = t.first, w = t.second, k;
        do {
            k = Rand() % 3;
        } while (k > h * w);
        fprintf(f, "%d %d %d\n", h, w, k);
        set<pair<int,int>> pos;
        for (int i = 1; i <= k; i ++) {
            int x, y;
            do {
                x = Rand() % h + 1;
                y = Rand() % w + 1;
            } while (pos.count(make_pair(x, y)));
            fprintf(f, "%d %d\n", x, y);
            pos.insert(make_pair(x, y));
        }
    }
    fclose(f);
}
void gen_full(int ty, int kk) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    fprintf(f, "1\n");
    int h = ty == 1 ? 40 : 200, w = h;
    if (pid & 1) {
        (Rand() & 1 ? h : w) -= Rand() % (h / 20);
    }
    int k = min(kk, 2);
    fprintf(f, "%d %d %d\n", h, w, k);
    
    if (k == 1) {
        int x = Rand() % h + 1;
        int y = Rand() % w + 1;
        fprintf(f, "%d %d\n", x, y);
    } else if (k == 2) {
        int x1 = Rand() % h + 1;
        int y1 = Rand() % w + 1;
        int x2, y2;
        do {
            x2 = Rand() % h + 1;
        } while (x1 == x2);
        do {
            y2 = Rand() % w + 1;
        } while (y1 == y2);
        if (kk == 2) y2 = y1;
        else x2 = x1;
        fprintf(f, "%d %d\n", x1, y1);
        fprintf(f, "%d %d\n", x2, y2);
    }
    fclose(f);
}

int main() {
    gen_small(1);
    gen_rand(1);
    gen_rand(1);
    gen_full(1, 0);
    gen_full(1, 1);
    gen_full(1, 1);
    gen_full(1, 2);
    gen_full(1, 2);
    gen_full(1, 3);
    gen_full(1, 3);
    
    gen_small(2);
    gen_rand(2);
    gen_rand(2);
    gen_full(2, 0);
    gen_full(2, 1);
    gen_full(2, 1);
    gen_full(2, 2);
    gen_full(2, 2);
    gen_full(2, 3);
    gen_full(2, 3);
    
    for (int i = 1; i <= pid; i ++) {
        sprintf(fn, "std.exe < data/%d.in > data/%d.out", i, i);
        int t = clock();
        system(fn);
        t = clock() - t;
        fprintf(stderr, "%d: t=%d\n", i, t);
    }
    return 0;
}
