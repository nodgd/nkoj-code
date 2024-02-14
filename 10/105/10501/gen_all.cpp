#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10501);
int sid, pid;
char fn[1000];

const int MAX_N = 2000000 + 5;

int N;
char a[MAX_N], b[MAX_N];

void gen_write() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    static char c[233];
    for (int i = 'a'; i <= 'z'; i ++) c[i] = i;
    shuffle(c + 'a', c + 'z' + 1, Rand);
    for (int i = 0; i < N; i ++) {
        if (a[i] < 'a' || a[i] > 'z') {
            printf("i=%d, a[i]=%c(%d)\n", i, a[i], (int)a[i]);
            exit(0);
        }
        if (b[i] < 'a' || b[i] > 'z') {
            printf("i=%d, b[i]=%c(%d)\n", i, b[i], (int)b[i]);
            exit(0);
        }
        assert('a' <= a[i] && a[i] <= 'z');
        assert('a' <= b[i] && b[i] <= 'z');
        a[i] = c[a[i]];
        b[i] = c[b[i]];
    }
    a[N] = b[N] = 0;
    fprintf(f, "%s\n%s\n", a, b);
    fclose(f);
    // sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    // system(fn);
}

void gen_small() {
    auto gen_one = [] (string aa, string bb) {
        N = aa.length();
        sprintf(a, "%s", aa.c_str());
        sprintf(b, "%s", bb.c_str());
        gen_write();
    };

    gen_one("aaaaaaa", "bbbbbbb");  // sample1
    gen_one("acabcaa", "babaabc");  // sample2
    gen_one("aaaabbaabbaaa", "abbabbabbaaba");  // by gjy
    gen_one("aaaaaaaaaaaaaaaabababaabbaabbaaabaaaaaaaaaaaaaaaaa", "baaabbabbbbbbaabaabbbaaabbaaabbbbbbbbbabbbabbbaaaa");    // by gjy
    gen_one("aaaaaaaaaaaaaaabbbbaaabababbaababbbaaaaaaaaaaaaaaa", "bbbbababbbaaaabababbbabbabaaaaaaaababaaabbbbababba");    // by gjy
    gen_one("aaaaaaaaaaaaaaaaaaaaaaabbababbabbbaaaaaaaaaaaaaaaa", "babbaaaaaabbbaabaaabbbbbbbbababbbbabbaaaaaaaabaaab");    // by gjy
    gen_one("aaaaaaaaaaaaaaabababbbaaabbabababbaaaaaaaaaaaaaaaa", "abbaaabaaabbbbabbaabbabaabaababbaaaabbbaaabaaababb");    // by gjy
    gen_one("abbabaabbaababba", "bbaabaaaaabbbbbb");  // by leasier
    gen_one("aabaabcbaabcdcbaabcdedcba", "abcdedcbaabcdcbaabcbaabaa");  // by leasier
    gen_one("abcxbcabcabc", "abccbcabcabc");  // by rqoi031
    gen_one("acbcaab", "bbcabcc");  // by rqoi031
    gen_one("baaabbaaaa", "accaaabbbb");  // by rqoi031
    gen_one("cccccccccccb", "bbbbbbbbbccc");  // by rqoi031
    gen_one("bbabaabbbbaa", "aababbaaabbb");  // by rqoi031
    gen_one("aaaabaaaaaab", "bbbbbbbbbbba");  // by rqoi031
}

void gen_one(int N_, string Ty) {
    N = N_;
    if (Ty == "!ull") { // 卡Hash自然溢出
        int n = 1;
        for (; n << 1 <= N; n <<= 1);
        n >>= 1;
        a[0] = 'a';
        for (int i = 1; i < n; i ++) {
            a[i] = a[i >> 1];
            if (i & 1) a[i] ^= 3;
        }
        for (int i = 0; i < n; i ++) {
            b[i] = a[i];
            a[N - n + i] = a[i] ^ 3;
            b[N - n + i] = a[i] ^ 3;
        }
        for (int i = n; i < N - n; i ++) {
            a[i] = 'a' + Rand() % 26;
            b[i] = 'a' + Rand() % 26;
        }
    } else if (Ty == "!SA") {   // 卡满SA倍增算法复杂度
        N -= N & 1;
        int n = N >> 1;
        for (int i = 0; i < n; i ++) {
            a[i] = 'a' + Rand() % 26;
            a[i + n] = a[i];
        }
        for (int i = 0; i < N; i ++) {
            b[i] = a[i];
            if (Rand() % 5) b[i] = 'a' + Rand() % 26;
        }
    } else if (Ty == "!SAM") {  // 卡满SAM节点数
        a[0] = 'a';
        for (int i = 1; i < N; i ++) {
            a[i] = 'b';
        }
        b[1] = 'b';
        for (int i = 0; i < N; i ++) {
            b[i] = 'b';
            if (i > N * 0.45 && Rand() % 5) {
                b[i] = 'a';
                if (Rand() % 5 == 0) b[i] += Rand() % 26;
            }
        }
    } else if (Ty.substr(0, 4) == "nice") { // 搞得border等差数列很nice
        int n = 1;
        a[0] = 'a';
        char c = 'b';
        while (n * 2 + 1 <= N) {
            int k = 2; 
            if (n * 3 + 1 <= N && Rand() % 2) k ++;
            for (int kk = 1; kk < k; kk ++) {
                a[(n + 1) * kk - 1] = c;
                for (int i = 0; i < n; i ++) {
                    a[(n + 1) * kk + i] = a[i];
                }
            }
            n = n * k + 1, c ++;
        }
        N = n;
        if (Ty == "nice") {
            for (int i = 0; i < N; i ++) {
                b[i] = a[i];
                if (Rand() % 5) b[i] = 'a' + Rand() % 26;
            }
        } else if (Ty == "nice1") {
            int k = N / 3 + Rand() % (N / 3);
            for (int i = 0; i < N; i ++) {
                b[i] = a[i];
                if (Rand() % 7) b[i] = Rand() % 5 ? 'z' : 'a' + Rand() % 26;
            }
            b[k] = a[k];
            a[k] = 'z';
        }
    } else if (Ty == "aaaa") {  // 全a也是a
        N -= pid & 1;
        for (int i = 0; i < N; i ++) {
            a[i] = 'a';
            b[i] = 'a';
            if (Rand() % 5) b[i] = 'a' + Rand() % 26;
        }
    } else if (Ty == "aaaa1") {  // 全a改一位
        N -= pid & 1;
        for (int i = 0; i < N; i ++) {
            a[i] = 'a';
        }
        int k = N / 3 + Rand() % (N / 3);
        a[k] = 'z';
        for (int i = 0; i < N; i ++) {
            b[i] = 'a';
            if (Rand() % 7) b[i] = Rand() % 5 ? 'z' : 'a' + Rand() % 26;
        }
        b[k] = 'a';
    } else if (Ty == "rand") {  // 真就纯随机呗
        for (int i = 0; i < N; i ++) {
            a[i] = 'a' + Rand() % 26;
            b[i] = 'a' + Rand() % 26;
        }
    } else if (Ty == "hyx") {   // 何宇翔说这么造非常nb
        assert(N == 2e6);
        int m = 7e5;
        for (int i = 0; i < N; i ++) {
            a[i] = 'a';
            b[i] = 'b';
        }
        a[m] = 'b';
        b[m] = 'a';
        b[Rand() % N] = 'c';
    }
    gen_write();
}

int main() {
    sid = 1, pid = 0;
    gen_small();
    gen_one(50, "nice");
    gen_one(50, "nice1");
    gen_one(50, "aaaa");
    gen_one(50, "aaaa1");
    gen_one(50, "rand");

    sid = 2, pid = 0;
    gen_one(1 << 12, "!ull");
    gen_one(5000, "!ull");
    gen_one(5000, "nice");
    gen_one(5000, "nice1");
    gen_one(5000, "aaaa");
    gen_one(5000, "aaaa1");
    gen_one(5000, "rand");

    sid = 3, pid = 0;
    gen_one(1 << 16, "!ull");
    gen_one(1e5, "!ull");
    gen_one(1e5, "nice");
    gen_one(1e5, "nice1");
    gen_one(1e5, "aaaa");
    gen_one(1e5, "aaaa");
    gen_one(1e5, "aaaa1");
    gen_one(1e5, "aaaa1");
    gen_one(1e5, "rand");

    sid = 4, pid = 0;
    gen_one(2e6, "!SA");
    gen_one(2e6, "!SAM");
    gen_one(2e6, "hyx");
    gen_one(2e6, "!ull");
    // gen_one(2e6, "nice");
    // gen_one(2e6, "nice1");
    // gen_one(2e6, "aaaa");
    // gen_one(2e6, "aaaa1");
    // gen_one(2e6, "rand");

    return 0;
}