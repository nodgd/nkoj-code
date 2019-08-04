#include <iostream>

using namespace std;

int init(string &s) {
    int pos = s.find('.');
    if (pos == -1) {
        pos = s.length();
        s += '.';
    }
    s.resize(s.find_last_not_of('0') + 1);
    return pos;
}

char cmp(string &a, string &b) {
    int dot_a = init(a);
    int dot_b = init(b);
    if (dot_a < dot_b) {
        return '<';
    } else if (dot_a > dot_b) {
        return '>';
    } else if (a < b) {
        return '<';
    } else if (a > b) {
        return '>';
    } else {
        return '=';
    }
}

int main() {
    string a, b;
    cin >> a >> b;
    cout << cmp(a, b) << endl;
    return 0;
}