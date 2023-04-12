#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1103cccc);
int sid, pid;
char fn[1000];

const int MAX_N = 100000 + 5;

struct Rectangle {
    int x1, y1, x2, y2;
};
vector<Rectangle> a;
vector<vector<Rectangle>> dt;

void gen_write() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", (int)dt.size());
    int X = sid == 3 ? 10 : 1e9, S = 0;
    shuffle(dt.begin(), dt.end(), Rand);
    for (auto &d: dt) {
        if (sid == 1) assert(d.size() == 1);
        if (sid == 2) assert(d.size() == 2);
        if (sid == 3 || sid == 4) assert(d.size() <= 100);
        S += d.size();
        fprintf(f, "%d\n", (int)d.size());
        int x1 = d[0].x1, x2 = d[0].x2;
        for (auto &r: d) {
            assert(1 <= r.x1 && r.x1 < r.x2 && r.x2 <= X);
            assert(1 <= r.y1 && r.y1 < r.y2 && r.y2 <= X);
            if (sid == 5) assert(r.x1 == x1 && r.x2 == x2);
            if (sid == 6) assert(r.x1 == x1);
            fprintf(f, "%d %d %d %d\n", r.x1, r.y1, r.x2, r.y2);
        }
        assert(S <= (sid <= 4 ? 200 : 2e5));
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}
void gen_one(int N) {
    int X = 1e9, Ty;
    if (sid == 3) X = 10;
    a.clear();
    if (sid <= 2) {
        int sz = dt.size();
        if (sz < 10) Ty = 0;
        else if (sz < 40) Ty = 1;
        else if (sz < 70) Ty = 2;
        else Ty = 3;
    } else {
        int k = (sid <= 4 ? 200 : 200000) / N * pid;
        k += dt.size();
        if (pid < 2 && dt.size() == 0) Ty = 0;
        else Ty = k % 3 + 1;
    }
    
    if (Ty == 0) {
        // 纯随机，n较大很可能无解
        for (int i = 0; i < N; i ++) {
            int x1, y1, x2, y2;
            do {
                x1 = Rand() % X + 1;
                y1 = Rand() % X + 1;
                x2 = Rand() % X + 1;
                y2 = Rand() % X + 1;
            } while (x1 >= x2 || y1 >= y2);
            a.push_back((Rectangle){x1, y1, x2, y2});
        }
    } else if (Ty == 1) {
        // 随机大矩形，一定有解
        for (int i = 0; i < N; i ++) {
            int x1, y1, x2, y2;
            do {
                x1 = Rand() % X + 1;
                y1 = Rand() % X + 1;
                x2 = Rand() % X + 1;
                y2 = Rand() % X + 1;
            } while (x1 + (X >> 1) >= x2 || y1 + (X >> 1) >= y2);
            a.push_back((Rectangle){x1, y1, x2, y2});
        }
    } else if (Ty == 2) {
        // 随机3个x，再随机矩形，一定有解
        int xx[3];
        for (int j = 0; j < 3; j ++) {
            xx[j] = Rand() % X + 1;
        }
        for (int i = 0; i < N; i ++) {
            int x1, y1, x2, y2, c;
            do {
                x1 = Rand() % X + 1;
                y1 = Rand() % X + 1;
                x2 = Rand() % X + 1;
                y2 = Rand() % X + 1;
                c = 0;
                if (x1 >= x2 || y1 >= y2) continue;
                c += x1 <= xx[0] && xx[0] <= x2;
                c += x1 <= xx[1] && xx[1] <= x2;
                c += x1 <= xx[2] && xx[2] <= x2;
            } while (!c);
            a.push_back((Rectangle){x1, y1, x2, y2});
        }
        if (Rand() % 2) {
            for (auto &r: a) {
                swap(r.x1, r.y1);
                swap(r.x2, r.y2);
            }
        }
    } else if (Ty == 3) {
        // 随机2个x和1个y，再随机矩形，一定有解
        int xx[3];
        for (int j = 0; j < 3; j ++) {
            xx[j] = Rand() % X + 1;
        }
        for (int i = 0; i < N; i ++) {
            int x1, y1, x2, y2, c;
            do {
                x1 = Rand() % X + 1;
                y1 = Rand() % X + 1;
                x2 = Rand() % X + 1;
                y2 = Rand() % X + 1;
                c = 0;
                if (x1 >= x2 || y1 >= y2) continue;
                c += x1 <= xx[0] && xx[0] <= x2;
                c += x1 <= xx[1] && xx[1] <= x2;
                c += y1 <= xx[2] && xx[2] <= y2;
            } while (!c);
            a.push_back((Rectangle){x1, y1, x2, y2});
        }
        if (Rand() % 2) {
            for (auto &r: a) {
                swap(r.x1, r.y1);
                swap(r.x2, r.y2);
            }
        }
    }

    if (sid == 5) {
        int x1, x2;
        do {
            x1 = Rand() % X + 1;
            x2 = Rand() % X + 1;
        } while (x1 >= x2);

        for (auto &r: a) {
            r.x1 = x1;
            r.x2 = x2;
        }
    } else if (sid == 6) {
        for (auto &r: a) {
            r.x1 = 1;
        }
    }
    dt.push_back(a);
}

void gen_n_small(int N) {
    int T = 100;
    dt.clear();
    for (int tid = 1; tid <= T; tid ++) {
        gen_one(N);
    }
    gen_write();
}
void gen_sub(int N) {
    int T = (sid <= 4 ? 200 : 200000) / N;
    dt.clear();
    for (int tid = 1; tid <= T; tid ++) {
        gen_one(N);
    }
    gen_write();
}

int main() {
    sid = 1, pid = 0;
    gen_n_small(1);

    sid = 2, pid = 0;
    gen_n_small(2);

    sid = 3, pid = 0;
    gen_sub(100);
    gen_sub(100);
    gen_sub(100);
    gen_sub(100);
    gen_sub(100);

    sid = 4, pid = 0;
    gen_sub(100);
    gen_sub(100);
    gen_sub(100);
    gen_sub(100);
    gen_sub(100);

    sid = 5, pid = 0;
    gen_sub(1e5);
    gen_sub(1e5);
    gen_sub(1e5);
    gen_sub(1e5);
    gen_sub(1e5);
    
    sid = 6, pid = 0;
    gen_sub(1e5);
    gen_sub(1e5);
    gen_sub(1e5);
    gen_sub(1e5);
    gen_sub(1e5);

    sid = 7, pid = 0;
    gen_sub(1e5);
    gen_sub(1e5);
    gen_sub(1e5);
    gen_sub(1e5);
    gen_sub(1e5);
    gen_sub(1e5);
    gen_sub(1e5);
    gen_sub(1e5);
    gen_sub(1e5);
    gen_sub(1e5);
    return 0;
}