#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

////////////////////////////////////////////////////////////////
enum JudgeResut {
    _wa = 0,
    _ok = 1,
};
void quitf(JudgeResut res, const char* rep, ...) {
    printf("%d\n", (int)res);
    exit(0);
}
void assertf(bool x) {
    if (!x) quitf(_wa, "Assert failed!");
}
struct MyTestlibIO {
    FILE *f;
    int readInt() {
        int x = 0;
        if (fscanf(f, "%d", &x) != 1) quitf(_wa, "Read int failed!");
        return x;
    }
    std::string readToken() {
        static char buf[1 << 20];
        if (fscanf(f, "%s", buf) != 1) quitf(_wa, "Read token failed!");
        return buf;
    }
} inf, ouf;
void registerNKOJChecker() {
    inf.f = fopen("input.txt", "r");
    ouf.f = fopen("output.txt", "r");
    if (!inf.f || !ouf.f) quitf(_wa, "File not found!");
}
////////////////////////////////////////////////////////////////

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

int main() {
    registerNKOJChecker();
    n = inf.readInt();
    m = inf.readInt();
    if(n%2 && m%2) judge_ans = 0;
    else if(n%2) judge_ans = n;
    else if(m%2) judge_ans = m;
    else judge_ans = max(n+m-4, max(n, m) + min(n, m)/2 - 1);

    for(int i = 0; i < n; ++i) {
        string str = ouf.readToken();
        if ((int)str.size() != m || (int)str.find_first_not_of("()") != -1) {
            quitf(_wa, "Format error");
        }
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
