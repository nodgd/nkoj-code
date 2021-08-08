#include <bits/stdc++.h>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int M = 100;
const int B = 2000;
const int MAX_N = 100 + 5;
const int MAX_Q = 4000 + 5;

typedef bitset<B> BigInt;
BigInt operator + (const BigInt &a, const BigInt &b);

enum Instruction_id { 
    OP_error, OP_move, OP_store, OP_and, OP_or, OP_xor, OP_not, OP_left, OP_right, OP_add
};
struct Instruction {
    int op, t, x, y, p;
    string v;
    void run();
};

int S, N, K, Q, L;
BigInt reg[M + 5];
Instruction ins[MAX_Q];

BigInt operator + (const BigInt &a, const BigInt &b) {
    BigInt c;
    for (int i = 0, ov = 0; i < B; i ++) {
        ov += (int)a[i] + (int) b[i];
        c[i] = ov & 1;
        ov >>= 1;
    }
    return c;
}
void Instruction::run() {
    if (op == OP_move) reg[t] = reg[x];
    else if (op == OP_store) reg[t] = BigInt(v);
    else if (op == OP_and) reg[t] = reg[x] & reg[y];
    else if (op == OP_or) reg[t] = reg[x] | reg[y];
    else if (op == OP_xor) reg[t] = reg[x] ^ reg[y];
    else if (op == OP_not) reg[t] = ~reg[x];
    else if (op == OP_left) reg[t] = reg[x] << p;
    else if (op == OP_right) reg[t] = reg[x] >> p;
    else if (op == OP_add) reg[t] = reg[x] + reg[y];
    else judge_exit(0, "unknown instruction");
}

void read_input() {
    fin = fopen("input.txt", "r");
    fscanf(fin, "%d%d%d%d", &S, &N, &K, &Q);
    fclose(fin);
}
void read_output() {
    fout = fopen("output.txt", "r");
    static char op_[10], v[B + 5];
    L = 0;
    while (fscanf(fout, "%6[a-z] ", op_) == 1) {
        string op = op_;
        int t = 0, x = 0, y = 0, p = 0;
        sprintf(buf, "Line[%d]: parameter error", L + 1);
        if (L >= Q) judge_exit(0, "too many instructions");
        ins[L].op = 
            op == "move" ? OP_move :
            op == "store" ? OP_store :
            op == "and" ? OP_and :
            op == "or" ? OP_or :
            op == "xor" ? OP_xor :
            op == "not" ? OP_not : 
            op == "left" ? OP_left :
            op == "right" ? OP_right :
            op == "add" ? OP_add :
            OP_error;
        switch (ins[L].op) {
            case OP_move:
            case OP_not:
                if (fscanf(fout, "%d %d\n", &t, &x) != 2) judge_exit(0, buf);
                break;
            case OP_store:
                if (fscanf(fout, "%d %2001[01]\n", &t, v) != 2) judge_exit(0, buf);
                if (strlen(v) != B) judge_exit(0, buf);
                reverse(v, v + B);
                ins[L].v = v;
                memset(v, 0, sizeof(v));
                break;
            case OP_and:
            case OP_or:
            case OP_xor:
            case OP_add:
                if (fscanf(fout, "%d %d %d\n", &t, &x, &y) != 3) judge_exit(0, buf);
                break;
            case OP_left:
            case OP_right:
                if (fscanf(fout, "%d %d %d\n", &t, &x, &p) != 3) judge_exit(0, buf);
                break;
            case OP_error:
            default:
                sprintf(buf, "Line[%d]: unknown instruction", L + 1);
                judge_exit(0, buf);
        }
        if (t < 0 || t >= M) judge_exit(0, buf);
        if (x < 0 || x >= M) judge_exit(0, buf);
        if (y < 0 || y >= M) judge_exit(0, buf);
        if (p < 0 || p > B) judge_exit(0, buf);
        ins[L].t = t, ins[L].x = x, ins[L].y = y, ins[L].p = p, L ++;
    }
    if (fscanf(fout, "%s", buf) == 1) judge_exit(0, "extra output");
    fclose(fout);
}
void judge_gen_rand(int a[]) {
    for (int i = 0; i < N; i ++) {
        a[i] = rand() & (1 << K) - 1;
    }
}
void judge_run(int a[]) {
    for (int i = 0; i < M; i ++) {
        reg[i].reset();
    }
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < K; j ++) {
            reg[0][i * K + j] = a[i] >> j & 1;
        }
    }
    for (int i = 0; i < L; i ++) {
        ins[i].run();
    }
    sort(a, a + N);
    sprintf(buf, S == 0 ? "wrong find_min" : "wrong sort");
    for (int i = 0; i < N; i ++) {
        int x = 0;
        for (int j = 0; j < K; j ++) {
            x |= reg[0][i * K + j] << j;
        }
        if (a[i] != x) judge_exit(0, buf);
        if (S == 0) break;
    }
}
void judge() {
    // printf("L=%d\n", L);
    // for (int i = 0; i < L; i ++) {
    //     printf("%d %d %d %d %d\n", ins[i].op, ins[i].t, ins[i].x, ins[i].y, ins[i].p);
    // }
    // printf("===\n");
    srand(time(0));
    static int a[MAX_N];

    if (1) {//random 
        for (int k = 0; k < 5; k ++) {
            judge_gen_rand(a);
            judge_run(a);
        }
    }
    if (1) {//sorted
        judge_gen_rand(a), sort(a, a + N);
        judge_run(a);
    }
    if (1) {//sorted reverse
        judge_gen_rand(a), sort(a, a + N, greater<int>());
        judge_run(a);
    }

    if (1) {//all 0
        for (int i = 0; i < N; i ++) a[i] = 0;
        judge_run(a);
    }
    if (1) {//all same
        for (int i = 0, x = rand() & (1 << K) - 1; i < N; i ++) a[i] = x;
        judge_run(a);
    }
    if (1) {//all 2^k-1
        for (int i = 0; i < N; i ++) a[i] = (1 << K) - 1;
        judge_run(a);
    }

    if (1) {//few unique value
        static int b[MAX_N];
        for (int k = 2; k < 5; k ++) {
            judge_gen_rand(b);
            for (int i = 0; i < N; i ++) a[i] = b[rand() % k];
            judge_run(a);
        }
    }
    if (1) {//almost sorted
        for (int k = 1; k < 5; k ++) {
            judge_gen_rand(a), sort(a, a + N);
            for (int i = 0; i < k; i ++) swap(a[rand() % N], a[rand() % N]);
            judge_run(a);
        }
    }
    if (1) {//almost sorted reverse
        for (int k = 1; k < 5; k ++) {
            judge_gen_rand(a), sort(a, a + N, greater<int>());
            for (int i = 0; i < k; i ++) swap(a[rand() % N], a[rand() % N]);
            judge_run(a);
        }
    }
    
    if (1) {//0 0 ... 0 1
        for (int i = 0; i < N; i ++) a[i] = 0;
        a[N - 1] = 1;
        judge_run(a);
    }
    if (1) {//MAX MAX ... MAX MAX-1
        for (int i = 0; i < N; i ++) a[i] = (1 << K) - 1;
        a[N - 1] --;
        judge_run(a);
    }
    if (1) {//only 0 and MAX
        for (int k = 0; k < 5; k ++) {
            for (int i = 0; i < N; i ++) a[i] = rand() & 1 ? 0 : (1 << K) - 1;
            judge_run(a);
        }
    }
}
int main() {
    read_input();
    read_output();
    judge();
    judge_exit(1, "ok");
    return 0;
}