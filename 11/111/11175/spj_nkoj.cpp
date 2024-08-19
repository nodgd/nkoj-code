#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_LEN = 10050;

int N;
struct BigInt{ 
    int len, x[MAX_LEN];
    void read(FILE* &f) {
        if (fscanf(f, "%s", buf) != 1) {
            quitf(0, "read BigInt failed");
        }
        int len_ = strlen(buf);
        for (int i = 0; i < len_; i ++) {
            if (buf[i] < '0' || buf[i] > '9' || i == 0 && buf[i] == '0') {
                quitf(0, "read BigInt failed");
            }
        }
        len = len_;
        for (int i = 0; i < len; i ++) {
            x[len - i] = buf[i] - '0';
        }
    }
    void operator *= (int y) {
        for (int i = 1; i <= len || x[len] >= 10; i ++) {
            x[i] = x[i] * y + x[i - 1] / 10;
            x[i - 1] %= 10;
            if (len < i) len = i;
        }
    }
    int get_sum() const {
        int s = 0;
        for (int i = 1; i <= len; i ++) {
            s += x[i];
        }
        return s;
    }
};

BigInt A;

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    
    A.read(fout);
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }

    int s = A.get_sum();
    for (int i = 1; i <= N; i ++) {
        A *= 2;
        int t = A.get_sum();
        if (s <= t) {
            quitf(0, "wrong answer");
        }
        s = t;
    }
    quitf(1, "ok");
    return 0;
}