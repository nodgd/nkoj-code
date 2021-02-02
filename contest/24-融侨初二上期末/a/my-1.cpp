#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, u, m;
    string a, b;
    double x, y, z;
    cin >> n >> a;
    while (n --) {
        u = 0, m = 0, x = 1, y = 0, z = 0;
        if (a == "wooden_pickaxe") {
            y = 1.0 / 59;
        } else if (a == "stone_pickaxe") {
            y = 1.0 / 131;
        } else if (a == "iron_pickaxe") {
            y = 1.0 / 250;
        } else if (a == "diamond_pickaxe") {
            y = 1.0 / 1561;
        } else if (a == "golden_pickaxe") {
            y = 1.0 / 32;
        } else if (a == "netherite_pickaxe") {
            y = 1.0 / 2031;
        } else {
            fprintf(stderr, "Error a=%s\n", a.c_str());
            break;
        }
        while (1) {
            b = "";
            cin >> b;
            if (b == "unbreaking") {
                cin >> u;
                y /= u + 1;
            } else if (b == "mending") {
                cin >> m;
                z = m / 1000.0;
            } else {
                a = b;
                break;
            }
        }
        if (y <= z) {
            printf("2147483647\n");
        } else {
            printf("%.0f\n", ceil((1.0 - y) / (y - z)) + 1);
        }
    }
    return 0;
}