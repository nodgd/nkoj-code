#include <bits/stdc++.h>

void append_move(int t, int x);
void append_store(int t, std::vector<bool> v);
void append_and(int t, int x, int y);
void append_or(int t, int x, int y);
void append_xor(int t, int x, int y);
void append_not(int t, int x);
void append_left(int t, int x, int s);
void append_right(int t, int x, int s);
void append_add(int t, int x, int y);

////////////////////////////////////////////////////////////////

using namespace std;

const int M = 100;
const int B = 2000;

void construct_instructions(int Task, int N, int K, int Q) {
    vector<bool> v(B, 0);
    //准备常数
    int I = 10, J = 10, n;
    //R[I] = { ...., 0000, 1111, 0000, 1111, 0000, 1111, 0000, 1111 }
    for (int i = 0; i < B; i ++) v[i] = !(i / K & 1);
    append_store(I, v);
    if (K > 1) {
        //R[J] = { ...., 0000, 0001, 0000, 0001, 0000, 0001, 0000, 0001 }
        for (int i = 0; i < B; i ++) v[i] = i % (K * 2) == 0;
        append_store(J = 11, v);
    }

    if (Task == 0) {
        //N = upto2(N)
        //R[0] = { ...., 1111, 1111, a[5], a[4], a[3], a[2], a[1], a[0] }
        for (n = 1; n < N; n <<= 1);
        if (N != n) {
            for (int i = 0; i < B; i ++) v[i] = i / K >= N && i / K < n;
            append_store(95, v);
            append_or(0, 0, 95);
            N = n;
        }

        for (; N > 1; N >>= 1) {
            if (n == N) {
                //R[0] = { ...., a[7], a[6], a[5], a[4], a[3], a[2], a[1], a[0] }
                //R[1] = { ...., 0000, a[6], 0000, a[4], 0000, a[2], 0000, a[0] }
                append_and(1, 0, I);
                //R[2] = { ...., 0000, a[7], 0000, a[5], 0000, a[3], 0000, a[1] }
                append_right(2, 0, K);
                append_and(2, 2, I);
            } else {
                //R[0] = { ...., 0000, a[3], 0000, a[2], 0000, a[1], 0000, a[0] }
                //R[1] = { ...., 0000, a[3], 0000, a[2], 0000, a[1], 0000, a[0] }
                append_move(1, 0);
                //R[2] = { ...., 0000, a[7], 0000, a[6], 0000, a[5], 0000, a[4] }
                append_right(2, 0, K * N);
            }

            //R[3] = { ...., 0000,~a[7], 0000,~a[5], 0000,~a[3], 0000,~a[1] }
            append_xor(3, 2, I);
            //R[3] = { ....,  a[6]-a[7],  a[4]-a[5],  a[2]-a[3],  a[0]-a[1] }
            append_add(3, 3, 1);
            append_add(3, 3, J);

            //R[3] = { ...., ...., 000x, ????, 000x, ????, 000x, ????, 000x }   x[i]=R[1][i]>=R[2][i]
            append_right(3, 3, K);
            //R[3] = { ...., 0000, 000x, 0000, 000x, 0000, 000x, 0000, 000x }   x[i]=R[1][i]>=R[2][i]
            append_and(3, 3, J);
            //R[3] = { ...., 000x, yyyy, 000x, yyyy, 000x, yyyy, 000x, yyyy }   y[i]=R[1][i]<R[2][i]
            append_add(3, 3, I);

            //R[1],R[2] cmp_select 
            append_and(1, 1, 3);
            append_xor(3, 3, I);
            append_and(2, 2, 3);

            //R[0] = min(R[1], R[2])
            append_or(0, 1, 2);
        }
    } else {
        n = N, N |= 1;
        //filter
        int O = 12, P = 13, Q = 14;
        //R[O] = { ...., 0000, 0000, 1111, 0000, 1111, 0000, 1111 }
        for (int i = 0; i < B; i ++) v[i] = i < (N - 1) * K && i % (K * 2) < K;
        append_store(O, v);
        //R[P] = { ...., 0000, 0000, 0000, 0000, 0000, 0000, 1111 }
        //R[Q] = { ...., 1111, 0000, 0000, 0000, 0000, 0000, 0000 }
        for (int i = 0; i < B; i ++) v[i] = i < K;
        append_store(P, v);
        append_left(Q, P, (N - 1) * K);

        //R[0] = { ...., 1111, a[5], a[4], a[3], a[2], a[1], a[0] }
        if (n < N) append_or(0, 0, Q);

        for (int i = 0; i < N; i ++) {
            //R[1] = { ...., 0000, 0000, a[5], 0000, a[3], 0000, a[1] }
            append_right(1, 0, K);
            append_and(1, 1, I);

            //R[2] = ~i & 1 ?
            //     ? { ...., 0000, 0000, a[4], 0000, a[2], 0000, a[0] }
            //     : { ...., 0000, 0000, a[6], 0000, a[4], 0000, a[2] }
            append_right(2, 0, ~i & 1 ? 0 : K * 2);
            append_and(2, 2, I);

            //R[3] = R[1] + ~R[2] + 1
            append_xor(3, 2, I);
            append_add(3, 3, 1);
            append_add(3, 3, J);
            //R[3] = { ...., 0000, 000x, yyyy, 000x, yyyy, 000x, yyyy }     y[i]=R[1][i]<R[2][i]
            append_right(3, 3, K);
            append_and(3, 3, J);
            append_add(3, 3, O);

            //R[5] = min(R[1], R[2])
            //R[6] = max(R[1], R[2])
            append_xor(4, 3, O);
            append_and(5, 2, 4);
            append_and(6, 1, 4);
            append_and(4, 1, 3);
            append_or(5, 5, 4);
            append_and(4, 2, 3);
            append_or(6, 6, 4);

            //R[0] = merge(R[0], R[5], R[6])
            append_left(5, 5, ~i & 1 ? 0 : K);
            append_left(6, 6, ~i & 1 ? K : K * 2);
            append_and(0, 0, ~i & 1 ? Q : P);
            append_or(0, 0, 5);
            append_or(0, 0, 6);
        }
    }
}

////////////////////////////////////////////////

void append_move(int t, int x) {
    printf("move %d %d\n", t, x);
}
void append_store(int t, std::vector<bool> v) {
    printf("store %d ", t);
    for (bool vi: v) printf("%d", (int)vi);
    printf("\n");
}
void append_and(int t, int x, int y) {
    printf("and %d %d %d\n", t, x, y);
}
void append_or(int t, int x, int y) {
    printf("or %d %d %d\n", t, x, y);
}
void append_xor(int t, int x, int y) {
    printf("xor %d %d %d\n", t, x, y);
}
void append_not(int t, int x) {
    printf("not %d %d\n", t, x);
}
void append_left(int t, int x, int s) {
    printf("left %d %d %d\n", t, x, s);
}
void append_right(int t, int x, int s) {
    printf("right %d %d %d\n", t, x, s);
}
void append_add(int t, int x, int y) {
    printf("add %d %d %d\n", t, x, y);
}
int main() {
    int s, n, k, q;
    scanf("%d%d%d%d", &s, &n, &k, &q);
    construct_instructions(s, n, k, q);
    return 0;
}