#include <stdio.h>
#include <string.h>

#define MAX_N 100005

int N, a[MAX_N], b[MAX_N];
char tak[MAX_N];
int s1[MAX_N], top1, s2[MAX_N], top2;

int main() {
    FILE* fin = fopen("INPUT.TXT", "r");
    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &a[i]);
    }
    fclose(fin);

    FILE* fout = fopen("OUTPUT.TXT", "r");
    if (fscanf(fout, "%s", tak) != 1 || strcmp(tak, "TAK") != 0) {
        printf("0\ntak nie\n");
        return 0;
    }
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%d", &b[i]) != 1 || b[i] < 1 || b[i] > 2) {
            printf("0\nformat error\n");
            return 0;
        }
    }
    if (fscanf(fout, "%s", tak) == 1) {
        printf("0\nextra data\n");
        return 0;
    }
    fclose(fout);

    for (int i = 1, j = 1; i <= N; ) {
        if (top1 > 0 && s1[top1] == i) {
            top1 --;
            i ++;
        } else if (top2 > 0 && s2[top2] == i) {
            top2 --;
            i ++;
        } else if (j <= N) {
            if (b[j] == 1) {
                s1[++ top1] = a[j];
                j ++;
            } else {
                s2[++ top2] = a[j];
                j ++;
            }
        } else {
            printf("0\nmethod wrong\n");
            return 0;
        }
    }
    printf("1\n");
    return 0;
}
