#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, x, y, u, v;
    scanf("%d%d%d%d%d", &n, &x, &y, &u, &v);
    y -= x, y += y < 0 ? n : 0;
    u -= x, u += u < 0 ? n : 0;
    v -= x, v += v < 0 ? n : 0;
    x = 0;
    if (y <= v && (u == 0 || u > v)) {
        printf("Lazy Bob!\n");
    } else if (y <= u && (u < v || v == 0)) {
        printf("One bed is enough.\n");
    } else if (u > v && u <= y) {
        printf("Relay sleep~\n");
    } else if (u < v && v <= y) {
        printf("Good Bob.\n");
    } else if (u <= y && y < v) {
        printf("Lonely Alice T_T\n");
    } else if (u > v) {
        printf("Sleepless Alice\n");
    }
    return 0;
}

/*
- 如果 Alice 在睡觉的所有时段 Bob 都在睡觉，输出 `Lazy Bob!` ；  
- 如果 Alice 在睡觉的所有时段 Bob 都没睡觉，输出 `One bed is enough.` ；  
- 如果 Alice 没睡觉的所有时段 Bob 都在睡觉，输出 `Relay sleep~`
- 如果 Alice 没睡觉的所有时段 Bob 都没睡觉，输出 `Good Bob.` ；
- 如果 Alice 起床后的一段时间 Bob 仍在睡觉，输出 `Lonely Alice T_T` ；
- 如果 Alice 睡觉前的一段时间 Bob 已经睡觉，输出 `Sleepless Alice` 。
*/