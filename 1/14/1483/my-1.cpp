#include <bits/stdc++.h>

using namespace std;

int main() {
    int T;
    cin >> T;
    while (T --) {
        string a[3][3];
        for (int i = 0; i < 3; i ++) {
            for (int j = 0; j < 3; j ++) {
                cin >> a[i][j];
            }
            if (a[i][2] == "up") {
                a[i][0].swap(a[i][1]);
                a[i][2] = "down";
            }
        }
        for (char i = 'A'; i <= 'L'; i ++) {
            int ty = 0;
            for (int j = 0; j < 3; j ++) {
                if (a[j][2] == "even") {
                    if (~a[j][0].find(i) || ~a[j][1].find(i)) {
                        ty |= 1;    //i even
                        continue;
                    }
                } else {
                    if (~a[j][0].find(i)) {
                        ty |= 2;    //i light
                    } else if (~a[j][1].find(i)) {
                        ty |= 4;    //i heavy
                    } else {
                        ty |= 1;    //i even
                    }
                }
            }
            if (ty == 2 || ty == 4)  {
                printf("%c is the counterfeit coin and it is %s.\n", i, ty == 2 ? "light" : "heavy");
                break;
            }
        }
    }
    return 0;
}