#include <bits/stdc++.h>
#include "testlib_for_lemons.h"
using namespace std;
const int N = 500 + 5;
string s[N];
int n, m;
int judge_ans, jury_ans;

int check_row(int r) {
    int sum = 0;
    for(int i = 0; i < m; ++i) {
        sum += s[r][i] == '(' ? 1 : -1;
        if(sum < 0) return 0;
    }
    return sum == 0;
}
int check_col(int c) {
    int sum = 0;
    for(int i = 0; i < n; ++i) {
        sum += s[i][c] == '(' ? 1 : -1;
        if(sum < 0) return 0;
    }
    return sum == 0;
}

int main(int argc, char **argv) {
    registerLemonChecker(argc, argv);
    int fullScore = perfectScore;
    n = inf.readInt();
    m = inf.readInt();
    if(n%2 && m%2) judge_ans = 0;
    else if(n%2) judge_ans = n;
    else if(m%2) judge_ans = m;
    else judge_ans = max(n+m-4, max(n, m) + min(n, m)/2 - 1);

    for(int i = 0; i < n; ++i) {
        string ptn = string("[()]{") + toString(m) + string("}");
        string str = ouf.readToken(ptn, "row");
        s[i] = str;
    }
    jury_ans = 0;
    for(int i = 0; i < n; ++i) {
        jury_ans += check_row(i);
    }
    for(int i = 0; i < m; ++i) {
        jury_ans += check_col(i);
    }
    if(judge_ans != jury_ans) {
        quitf(_wa, "Wrong Answer: maximum number is wrong");
    }else {
        quitf(_ok, "Accepted");
    }
    return 0;
}
