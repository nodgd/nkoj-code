#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::string str;
    std::cin >> str;
    std::stringstream ss;
    ss << str;
    double ans;
    ss >> ans;
    while (!ss.eof()) {
        char op;
        double tmp;
        ss >> op >> tmp;
        if (op == '+') {
            ans += tmp;
        } else {
            ans -= tmp;
        }
    }
    printf("%.3lf\n", ans);
    return 0;
}