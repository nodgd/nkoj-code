#include <bits/stdc++.h>

using namespace std;

int main() {
    const string a[] = {
        "wooden_pickaxe",
        "stone_pickaxe",
        "iron_pickaxe",
        "diamond_pickaxe",
        "golden_pickaxe",
        "netherite_pickaxe",
    };
    const string b[] = {
        "unbreaking", 
        "mending",
    };
    vector<string> vs;
    for (int i = 0; i < 6; i ++) {
        for (int u = 0; u <= 3; u ++) {
            for (int m = 0; m <= 5; m ++) {
                string s = a[i];
                if (u) s = s + " " + b[0] + " " + to_string(u);
                if (m) s = s + " " + b[1] + " " + to_string(m);
                vs.push_back(s);
            }
        }
    }
    random_shuffle(vs.begin(), vs.end());
    freopen("data1.in", "w", stdout);
    printf("%d\n", vs.size());
    for (string &s: vs) {
        printf("%s\n", s.c_str());
    }
    return 0;
}