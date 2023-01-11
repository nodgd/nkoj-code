#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10065);
int pid;
char fn[1000];

const int MAX_N = 2000 + 5;

int N;
char s[MAX_N];
pair<int,int> e[MAX_N];

int T, SN;
vector<int> N_;
vector<string> s_;
vector<vector<pair<int,int>>> e_;


void gen_pop() {
    if (!T) return;
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", T);
    for (int i = 0; i < T; i ++) {
        fprintf(f, "%d\n", N_[i]);
        fprintf(f, "%s\n", s_[i].c_str());
        for (int j = 0; j < N_[i] - 1; j ++) {
            fprintf(f, "%d %d\n", e_[i][j].first, e_[i][j].second);
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
    T = SN = 0;
    N_.clear();
    s_.clear();
    e_.clear();
}
void gen_push() {
    if (SN + N > 2000) {
        gen_pop();
    }
    T ++;
    SN += N;
    N_.push_back(N);
    s_.push_back(string(s + 1, s + 1 + N));
    e_.push_back(vector<pair<int,int>>(e + 1, e + N));
}

void gen_123() {
    N = 1;
    s[1] = 'a';
    gen_push();

    N = 2;
    s[1] = s[2] = 'a';
    e[1] = make_pair(1, 2);
    gen_push();

    N = 2;
    s[1] = 'a', s[2] = 'b';
    e[1] = make_pair(1, 2);
    gen_push();

    N = 3;
    s[1] = s[2] = s[3] = 'a';
    e[1] = make_pair(1, 2);
    e[2] = make_pair(2, 3);
    gen_push();

    N = 3;
    s[1] = s[2] = 'a', s[3] = 'b';
    e[1] = make_pair(1, 2);
    e[2] = make_pair(2, 3);
    gen_push();

    N = 3;
    s[1] = s[3] = 'a', s[2] = 'b';
    e[1] = make_pair(1, 2);
    e[2] = make_pair(2, 3);
    gen_push();

    N = 3;
    s[2] = s[3] = 'a', s[1] = 'b';
    e[1] = make_pair(1, 2);
    e[2] = make_pair(2, 3);
    gen_push();
}
void gen_456() {
    N = 4;
    e[1] = make_pair(1, 2);
    e[2] = make_pair(1, 3);
    e[3] = make_pair(1, 4);
    s[1] = s[2] = s[3] = s[4] = 'a';
    gen_push();
    s[1] = 'b';
    gen_push();
    s[1] = 'a', s[2] = 'b';
    gen_push();
    s[3] = 'b';
    gen_push();
    s[4] = 'c';
    gen_push();
    s[1] = 'd';
    gen_push();
    s[3] = 'd';
    gen_push();

    N = 4;
    e[1] = make_pair(1, 3);
    e[2] = make_pair(2, 4);
    e[3] = make_pair(1, 4);
    s[1] = s[2] = s[3] = s[4] = 'a';
    gen_push();
    s[1] = 'b';
    gen_push();
    s[4] = 'd';
    gen_push();
    s[3] = 'b';
    gen_push();
    s[2] = 'c';
    gen_push();
    s[3] = 'd';
    gen_push();
    s[1] = 'c';
    gen_push();

    N = 5;
    for (int k = 1; k <= 100; k ++) {
        for (int i = 1; i <= N; i ++) {
            s[i] = Rand() % 5 + 'a';
        }
        for (int i = 2; i <= N; i ++) {
            int j = Rand() % (i - 1) + 1;
            e[i - 1] = make_pair(i, j);
        }
        gen_push();
    }

    N = 6;
    for (int k = 1; k <= 100; k ++) {
        for (int i = 1; i <= N; i ++) {
            s[i] = Rand() % 5 + 'a';
        }
        for (int i = 2; i <= N; i ++) {
            int j = Rand() % (i - 1) + 1;
            e[i - 1] = make_pair(i, j);
        }
        gen_push();
    }
    gen_pop();
}

void gen_full(int n, string ty) {
    N = n;
    int k = Rand() % 26 + 1;
    for (int i = 1; i <= N; i ++) {
        s[i] = Rand() % k + 'a';
        if (ty == "line-same") s[i] = s[1];
    }
    for (int i = 2; i <= N; i ++) {
        int j = Rand() % (i - 1) + 1;
        if (ty == "binary") j = i >> 1;
        if (ty == "line" || ty == "line-same") j = i - 1;
        if (ty == "star") j = 1;
        if (ty == "starline") j = Rand() % 40 == 0 ? 1 : i - 1;
        e[i - 1] = make_pair(i, j);
    }
    gen_push();
    gen_pop();
}

int main() {
    gen_123(), gen_456();
    gen_full(2000, "random");
    gen_full(2000, "random");
    gen_full(2000, "binary");
    gen_full(2000, "binary");
    gen_full(2000, "line");
    gen_full(2000, "star");
    gen_full(2000, "starline");
    gen_full(2000, "starline");
    gen_full(2000, "line-same");
    return 0;
}