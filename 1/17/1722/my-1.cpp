#include <bits/stdc++.h>

using namespace std;

int main() {
    int a, b, c = 0;
    cin >> a >> b;
    #define A(x) if(a<=x&&x<=b)printf("%d ",x),c++;
    A(0);A(6);A(28);A(496);A(8128);
    if (c == 0) {
        printf("no\n");
    }
    return 0;
}