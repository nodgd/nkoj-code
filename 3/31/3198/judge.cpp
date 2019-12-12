#include <iostream>
#include <fstream>
#include <string>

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

    ifstream fin("INPUT.TXT");
    ifstream fout("OUTPUT.TXT");
    string A, B, C;
    int T, a, b, c, res = 1;
    fin >> T;
    while (T --) {
        fin >> A >> B;
        for (a = 0; a < 100 && A != tab[a]; a ++);
        for (b = 0; b < 100 && B != tab[b]; b ++);
		string AB = a < 100 && b < 100 ? tab[a + b] : "Orz!";
        fout >> C;
        res &= (int)(AB == C);
    }
    cout << res;
    return 0;
}