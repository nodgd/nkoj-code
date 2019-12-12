#include <bits/stdc++.h>

using namespace std;

int main() {
    static string word[15] = {
        "零", "一", "二", "三", "四", 
        "五", "六", "七", "八", "九",
        "十", "百"
    };
    static string tab[200];
    for (int i = 0; i < 200; i ++) {
        if (i <= 10) {
            tab[i] = word[i];
        } else if (i <= 19) {
            tab[i] = word[10] + word[i % 10];
        } else if (i <= 99) {
            tab[i] = word[i / 10] + word[10];
            if (i % 10) {
                tab[i] += word[i % 10];
            }
        } else if (i == 100) {
            tab[i] = word[1] + word[11];
        } else if (i <= 109) {
            tab[i] = word[1] + word[11] + word[0] + word[i % 10];
        } else if (i <= 199) {
            tab[i] = word[1] + word[11] + word[i % 100 / 10] + word[10];
            if (i % 10) {
                tab[i] += word[i % 10];
            }
        }
    }

    int T;
    scanf("%d", &T);
    while (T --) {
        string A, B;
        int a, b;
        cin >> A >> B;
        for (a = 0; a < 100 && A != tab[a]; a ++);
        for (b = 0; b < 100 && B != tab[b]; b ++);
        if (a >= 100 || b >= 100) {
            cout << "Orz!" << endl;
        } else {
            cout << tab[a + b] << endl;
        }
    }
    return 0;
}