#include <stdio.h>

#define MAX_N (100000 + 8)
#define MAX_SEGMENT_TREE (200000 + 8)
#define MAX_READ_BUFFER_SIZE (20 << 20)
#define MAX_WRITE_BUFFER_SIZE (1 << 10)
#define INF_INT 999999999

char readBuffer[MAX_READ_BUFFER_SIZE];
char * readPtr = readBuffer;
char writeBuffer[MAX_WRITE_BUFFER_SIZE];
char * writePtr = writeBuffer;

int N;
int lox[MAX_N];
int loh[MAX_N];
int lol[MAX_N];
int lor[MAX_N];
int segMin[MAX_SEGMENT_TREE];
int segLazy[MAX_SEGMENT_TREE];

void readInit() {
    fread(readBuffer, 1, MAX_READ_BUFFER_SIZE, stdin);
}

int readInt() {
    int x = 0;
    char positive = 1;
    while ((* readPtr < '0' || * readPtr > '9') && * readPtr != '-') {
        readPtr ++;
    }
    if (* readPtr == '-') {
        positive = 0;
        readPtr ++;
    }
    while (* readPtr >= '0' && * readPtr <= '9') {
        x = x * 10 + (* readPtr - '0');
        readPtr ++;
    }
    return positive ? x : - x;
}

void writeChar(char c) {
    * writePtr = c;
    writePtr ++;
}

void writeInt(int x) {
    if (x == 0) {
        writeChar('0');
        return;
    } else if (x < 0) {
        writeChar('-');
        x = - x;
    }
    static char buf[32];
    int i = 0;
    while (x > 0) {
        int x_ = x / 10;
        buf[i] = x - x_ * 10;
        x = x_;
        i ++;
    }
    while (i > 0) {
        i --;
        writeChar(buf[i] + '0');
    }
}

void writeFinish() {
    fwrite(writeBuffer, 1, writePtr - writeBuffer, stdout);
}

void segmentBuild(int l, int r) {
    int i;
    for (i = l + l; i <= r + r; i ++) {
        segMin[i] = INF_INT;
        segLazy[i] = INF_INT;
    }
}

void segmentPushDown(int l, int r) {
    int mid = (l + r) >> 1;
    int i = (l + r) | (l != r);
    int ls = (l + mid) | (l != mid);
    int rs = (mid + 1 + r) | (mid + 1 != r);
    int lz = segLazy[i];
    segLazy[i] = INF_INT;
    segMin[ls] = segMin[ls] > lz ? lz : segMin[ls];
    segLazy[ls] = segLazy[ls] > lz ? lz : segLazy[ls];
    segMin[rs] = segMin[rs] > lz ? lz : segMin[rs];
    segLazy[rs] = segLazy[rs] > lz ? lz : segLazy[rs];
}

void segmentUpdate(int l, int r) {
    int mid = (l + r) >> 1;
    int i = (l + r) | (l != r);
    int ls = (l + mid) | (l != mid);
    int rs = (mid + 1 + r) | (mid + 1 != r);
    segMin[i] = segMin[ls] < segMin[rs] ? segMin[ls] : segMin[rs];
}

void segmentModify(int l, int r, int ml, int mr, int mv) {
    int i = (l + r) | (l != r);
    if (ml <= l && r <= mr) {
        segMin[i] = segMin[i] > mv ? mv : segMin[i];
        segLazy[i] = segLazy[i] > mv ? mv : segLazy[i];
        return;
    }
    if (segLazy[i] != INF_INT) {
        segmentPushDown(l, r);
    }
    int mid = (l + r) >> 1;
    if (ml <= mid) {
        segmentModify(l, mid, ml, mr, mv);
    }
    if (mr >= mid + 1) {
        segmentModify(mid + 1, r, ml, mr, mv);
    }
    segmentUpdate(l, r);
}

int segmentQuery(int l, int r, int ql, int qr) {
    int i = (l + r) | (l != r);
    if (ql <= l && r <= qr) {
        return segMin[i];
    }
    if (segLazy[i] != INF_INT) {
        segmentPushDown(l, r);
    }
    int mid = (l + r) >> 1;
    int res = INF_INT;
    int tmp;
    if (ql <= mid) {
        tmp = segmentQuery(l, mid, ql, qr);
        res = res > tmp ? tmp : res;
    }
    if (qr >= mid + 1) {
        tmp = segmentQuery(mid + 1, r, ql, qr);
        res = res > tmp ? tmp : res;
    }
    return res;
}

int main() {
    int i;
    readInit();
    N = readInt();
    for (i = 1; i <= N; i ++) {
        lox[i] = readInt();
        loh[i] = readInt();
    }
    for (i = 1; i <= N; i ++) {
        for (lol[i] = i; lol[i] > 1 && lox[i] - lox[lol[i] - 1] <= loh[i]; lol[i] = lol[lol[i] - 1]) {
        }
    }
    for (i = N; i >= 1; i --) {
        for (lor[i] = i; lor[i] < N && lox[lor[i] + 1] - lox[i] <= loh[i]; lor[i] = lor[lor[i] + 1]) {
        }
    }
    segmentBuild(0, N);
    segmentModify(0, N, 0, 0, 0);
    segmentModify(0, N, 1, lor[1], 1);
    for (i = 1; i <= N; i ++) {
        int fj = segmentQuery(0, N, lol[i] - 1, i - 1);
        segmentModify(0, N, i, i, fj + 1);
        if (i < N) {
            int fi = segmentQuery(0, N, i, i);
            segmentModify(0, N, i + 1, lor[i + 1], fi + 1);
        }
    }
    int ans = segmentQuery(0, N, N, N);
    writeInt(ans);
    writeChar('\n');
    writeFinish();
    return 0;
}