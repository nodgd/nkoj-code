#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

int n, N;
char temp_buf[200 + 5];
char last_line[200 + 5];
char this_line[200 + 5];
char read_buf[32 << 20];

int main() {
    FILE* f = fopen("INPUT.TXT", "r");
    fscanf(f, "%d", &n);
    N = n * 2 + 2;
    fclose(f);

    f = fopen("OUTPUT.TXT", "r");
    for (int step = 0; step <= n + 1; step ++) {
        //生成正确的行首
        sprintf(temp_buf, "step %d:", step);
        int len_head = strlen(temp_buf);

        //检查选手输出的行长度
        fscanf(f, "%[^\n]\n", read_buf);
        int len = strlen(read_buf);
        if (len != len_head + N) {
            printf("0\n");
            printf("输出的第%d行总长度不正确\n", step);
            return 0;
        }
        //检查选手输出的行首
        if (strncmp(temp_buf, read_buf, len_head) != 0) {
            printf("0\n");
            printf("行首错误 step=%d\n", step);
            return 0;
        }
        strncpy(this_line, read_buf + len_head, N);
        this_line[N] = 0;
        //检查棋子字符、数量是否合法
        if (1) {
            int cnt_ = 0;
            int cntO = 0;
            int cntx = 0;
            for (int i = 0; i < N; i ++) {
                if (this_line[i] == '_') {
                    cnt_ ++;
                } else if (this_line[i] == 'O') {
                    cntO ++;
                } else if (this_line[i] == '*') {
                    cntx ++;
                } else {
                    printf("0\n");
                    printf("状态中含有非法字符 step=%d\n", step);
                    return 0;
                }
            }
            if (cntO != n || cntx != n || cnt_ != 2) {
                printf("0\n");
                printf("状态中棋子数量错误, step=%d\n", step);
                return 0;
            }
        }
        //检查状态连续性
        if (step == 0) {    //step == 0时检查初始状态
            for (int i = 0; i < n; i ++) {
                if (this_line[i] != 'O' || this_line[i + n] != '*') {
                    printf("0\n");
                printf("非法初始状态\n");
                    return 0;
                }
            }
            if (this_line[N - 2] != '_' || this_line[N - 1] != '_') {
                printf("0\n");
                printf("非法初始状态\n");
                return 0;
            }
        } else {    //step >= 1时检查与上个状态的关系
            int p0 = -1, p1 = -1;
            for (p0 = 0; last_line[p0] != '_'; p0 ++);
            for (p1 = 0; this_line[p1] != '_'; p1 ++);
            //检查是否至少跨过一个棋子
            if (p1 - p0 >= -2 && p1 - p0 <= 2) {
                printf("0\n");
                printf("非法移动 step=%d\n", step);
                return 0;
            }
            //检查'_'的位置
            if (last_line[p0 + 1] != '_' || this_line[p1 + 1] != '_') {
                printf("0\n");
                printf("字符'_'位置错误 step=%d\n", step);
                return 0;
            }
            //检查不移动的位置是否保持不变
            for (int i = 0; i < N; i ++) {
                if (i != p0 && i != p0 + 1 && i != p1 && i != p1 + 1 && last_line[i] != this_line[i]) {
                    printf("0\n");
                    printf("未移动的棋子与上个状态不同 step=%d\n", step);
                    return 0;
                }
            }
            //检查移动的两个棋子
            if (last_line[p1] != this_line[p0] || last_line[p1 + 1] != this_line[p0 + 1]) {
                printf("0\n");
                printf("移动的棋子与上个状态不同 step=%d\n", step);
                return 0;
            }
        }
        //step == n + 1时还要检查结束状态
        if (step == n + 1) {
            if (this_line[0] != '_' || this_line[1] != '_') {
                printf("0\n");
                printf("非法结束状态\n");
                return 0;
            }
            for (int i = 0; i < n; i ++) {
                if (this_line[2 + i * 2] != 'O' || this_line[3 + i * 2] != '*') {
                    printf("0\n");
                    printf("非法结束状态\n");
                    return 0;
                }
            }
        }
        //当前状态合法，准备下一轮
        strncpy(last_line, this_line, N);
        last_line[N] = 0;
    }
    //如果后续还有输出数据
    if (fscanf(f, "%s", read_buf) != -1) {
        printf("0\n");
        printf("输出文件末尾有多余的数据\n");
        return 0;
    }
    //通过当前测试点
    printf("1\n");
    return 0;
}