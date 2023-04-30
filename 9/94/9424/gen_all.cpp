#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9424);
int sid, pid;
char fn[1000];

const int MAX_N = 500000 + 5;

int N, M, X;
int fath[MAX_N], dep[MAX_N];

// 直径不小于X，距离为X的点对不能太少
void gen_one_tree() {
    

}

void gen_one(int N_, int X_) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    
    N = N_;
    X = X_;
    M = N_ / X;
    gen_one_tree();





}


int main() {
    sid = 1, pid = 0;
    gen_one(250, 1);
    gen_one(250, 2);
    gen_one(250, 3);
    gen_one(250, 5);
    gen_one(250, 20);
    gen_one(250, 80);
    gen_one(250, 120);
    

}