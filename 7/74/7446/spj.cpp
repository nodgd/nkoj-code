#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <bitset>
#include <ctime>

using namespace std;

typedef bitset<512> BigInt;

int N, Kmax, K;
vector<BigInt> cint;    //代码中的常数
BigInt X;

BigInt random(int ty = 1) {
    BigInt x;
    for (int i = 0; i < N; i ++) {
        x[i] = ty == 0 ? 0 : ty == -1 ? 1 : rand() % 10007 & 1;
    }
    return x;
}
BigInt operator + (const BigInt &a, const BigInt &b) {
    BigInt c;
    for (int i = 0, ov = 0; i < N; i ++) {
        ov += (int) a[i] + (int) b[i];
        c[i] = ov & 1;
        ov >>= 1;
    }
    return c;
}
BigInt operator - (const BigInt &a, const BigInt &b) {
    BigInt c;
    for (int i = 0, ov = 0; i < N; i ++) {
        ov += (int) a[i] - (int) b[i];
        c[i] = ov & 1;
        ov >>= 1;
    }
    return c;
}
BigInt operator * (const BigInt &a, int b) {
    BigInt c;
    for (int i = 0, ov = 0; i < N; i ++) {
        ov += (int) a[i] * b;
        c[i] = ov & 1;
        ov >>= 1;
    }
    return c;
}
BigInt operator << (const BigInt &a, const BigInt &b) {
    int b_ = 0;
    for (int i = N - 1; i >= 0 && b_ < N; i --) {
        b_ = b_ << 1 | (int) b[i];
    }
    if (b_ >= N) {
        return BigInt();
    } else {
        BigInt c = a << b_;
        for (int i = N; i < (int) c.size(); i ++) {
            c[i] = 0;
        }
        return c;
    }
}
BigInt operator >> (const BigInt &a, const BigInt &b) {
    int b_ = 0;
    for (int i = N - 1; i >= 0 && b_ < N; i --) {
        b_ = b_ << 1 | (int) b[i];
    }
    return b_ >= N ? BigInt() : a >> b_;
}

void judge_exit(double score) {
    printf("%.2lf\n", score);
    exit(0);
}
struct Expr {           //每条语句
private:
    int id;             //第几条语句
    int n, root;        //词法分析树的节点数、根节点
    int son[1029][2];   //词法分析树的左右儿子
    int opt[1029];      //>=0表示常数编号, -1表示'A', -2~-7依次表示+,-,|,&,<<,>>运算

private:
    int constant_id(char const * buf, int len) {
        BigInt x;
        for (int i = 0; i < len; i ++) {
            x = x * 10 + BigInt(buf[i] - '0');
        }
        cint.push_back(x);
        return (int) cint.size() - 1;
    }
    int operator_id(char const * &buf) {
        if (buf[0] == '+') return buf += 1, -2;
        if (buf[0] == '-') return buf += 1, -3;
        if (buf[0] == '|') return buf += 1, -4;
        if (buf[0] == '&') return buf += 1, -5;
        if (buf[0] == '<' && buf[1] == '<') return buf += 2, -6;
        if (buf[0] == '>' && buf[1] == '>') return buf += 2, -7;
        fprintf(stderr, "<operator> error, detected '%c", buf[0]);
        if (buf[0] == '<' || buf[0] == '>') {
            fprintf(stderr, "%c", buf[1]);
        }
        fprintf(stderr, "'.\n");
        judge_exit(0);
        return -8;
    }
    int parse_build_tree(char const * &buf) {
        if (buf[0] == 'A') {                                // <expr> = A
            opt[++ n] = -1;
            buf += 1;
            return n;
        } else if ('0' <= buf[0] && buf[0] <= '9') {        // <expr> = <num>
            int len = 0;
            for (; '0' <= buf[len] && buf[len] <= '9'; len ++);
            if (len > 1 && buf[0] == '0') {
                fprintf(stderr, "Detected <num> with prefix zero.\n");
                judge_exit(0);
            }
            opt[++ n] = constant_id(buf, len);
            buf += len;
            return n;
        } else if (buf[0] == '(') {                         // <expr> = (<expr> <operation> <expr>)
            buf += 1;
            int ls = parse_build_tree(buf);
            int op = operator_id(buf);
            int rs = parse_build_tree(buf);
            if (buf[0] != ')') {
                fprintf(stderr, "Bracket error, expect ')'.\n");
                judge_exit(0);
            }
            opt[++ n] = op;
            son[n][0] = ls;
            son[n][1] = rs;
            buf += 1;
            return n;
        } else {                                            // other: syntax error
            fprintf(stderr, "Expect <expr>, but delected '");
            for (int i = 0; i < 20 && buf[i]; i ++) {
                fprintf(stderr, "%c", buf[i]);
                if (i == 19 && buf[i + 1]) {
                    fprintf(stderr, "...");
                }
            }
            fprintf(stderr, "'\n");
            judge_exit(0);
            return 0;
        }
    }
    void print_tree(int u, int indent) {
        for (int i = 0; i < indent; i ++) {
            fprintf(stderr, " ");
        }
        fprintf(stderr, "[node: id=%d,opt=", u);
        if (opt[u] >= 0) {
            fprintf(stderr, "<num>[id=%d,val=%s]]\n", opt[u], cint[opt[u]].to_string().c_str() + 512 - N);
        } else if (opt[u] == -1) {
            fprintf(stderr, "'A']\n");
        } else {
            static const char op[][5] = {"+","-","|","&","<<",">>"};
            fprintf(stderr, "<operator>'%s']\n", op[-2 - opt[u]]);
        }
        if (son[u][0]) {
            print_tree(son[u][0], indent + 2);
            print_tree(son[u][1], indent + 2);
        }
    }
    BigInt run(int u, const BigInt &x) {
        if (opt[u] >= 0) {
            return cint[opt[u]];
        } else if (opt[u] == -1) {
            return x;
        } else {
            BigInt y1 = run(son[u][0], x);
            BigInt y2 = run(son[u][1], x);
            if (opt[u] == -2) return y1 + y2;
            if (opt[u] == -3) return y1 - y2;
            if (opt[u] == -4) return y1 | y2;
            if (opt[u] == -5) return y1 & y2;
            if (opt[u] == -6) return y1 << y2;
            if (opt[u] == -7) return y1 >> y2;
            fprintf(stderr, "Judge Error!\n");
            judge_exit(0);
            return BigInt();
        }
    }
public:
    void parse(char const * buf, int len, int I) {
        fprintf(stderr, "Checking syntax of line %d ... ", I + 1);
        if (buf[0] != 'A' || buf[1] != '=') {
            fprintf(stderr, "Expect 'A=...', but detected '%c%c' as prefix.\n", buf[0], buf[1]);
            judge_exit(0);
        }
        root = parse_build_tree(buf += 2);
        if (buf[0]) {
            fprintf(stderr, "Expect '\\n' but detected '%c'.\n", buf[0]);
            judge_exit(0);
        }
        fprintf(stderr, "ok, parse_tree_node_count=%d.\n", n);
        fprintf(stderr, "Syntax tree of line %d:\n", I + 1);
        print_tree(root, 0);
    }
    BigInt run(const BigInt &x) {
        return run(root, x);
    }
} expr[128 + 5];

void read_input() {
    FILE *fi = fopen("INPUT.TXT", "r");
    fscanf(fi, "%d%d", &N, &Kmax);
    fclose(fi);
}
void read_output() {
    FILE *fo = fopen("OUTPUT.TXT", "r");
    if (fscanf(fo, "%d\n", &K) != 1) {
        fprintf(stderr, "K error.\n");
        judge_exit(0);
    }
    if (K < 0 || K > Kmax) {
        fprintf(stderr, "K=%d error.\n", K);
        judge_exit(0);
    }
    static char buf[16 << 20];
    for (int i = 0; i < K; i ++) {
        if (fscanf(fo, "%s\n", buf) != 1) {
            fprintf(stderr, "Line %d error.\n", i + 1);
            judge_exit(0);
        }
        int len = strlen(buf);
        for (; len > 0 && (buf[len] == '\r' || buf[len] == '\n'); len --);
        if (len < 2 || len > 1000) {
            fprintf(stderr, "Line %d len=%d error.\n", i + 1, len);
            judge_exit(0);
        }
        expr[i].parse(buf, len, i);
        memset(buf, 0, sizeof(char) * len);
        fprintf(stderr, "\n");
    }
    if (fscanf(fo, "%s", buf) != 1 && strlen(buf) > 0) {
        fprintf(stderr, "Extra output detected.\n");
        judge_exit(0);
    }
    fprintf(stderr, "User output format and syntax: OK!\n\n");
}
void test(BigInt x, int I) {
    BigInt x0(x);
    BigInt ans(x.count());
    for (int i = 0; i < K; i ++) {
        x = expr[i].run(x);
    }
    if (x != ans) {
        fprintf(stderr, "Test round %d: wrong answer!\n", I);
        fprintf(stderr, "input = %s\n", x0.to_string().c_str() + 512 - N);
        fprintf(stderr, "input.count = %llu\n", x0.count());
        fprintf(stderr, "output = %s\n", x.to_string().c_str() + 512 - N);
        fprintf(stderr, "output.to_ullong = %llu\n", x.to_ullong());
        judge_exit(0);
    }
    if (I % 100 == 0) {
        fprintf(stderr, "Test round %d: accepted.\n", I);
    }
}

int main() {
    srand(time(0));
    freopen("report.txt", "w", stderr);
    read_input();
    read_output();

    fprintf(stderr, "Start random test.\n");
    test(random(0), 1);
    test(random(-1), 2);
    for (int k = 3; k <= 1000; k ++) {
        test(random(), k);
    }
    fprintf(stderr, "\n");
    fprintf(stderr, "Accepted all tests.\n");
    fprintf(stderr, "Checker used %d ms.\n", (int) clock());
    judge_exit(1);
    return 0;
}