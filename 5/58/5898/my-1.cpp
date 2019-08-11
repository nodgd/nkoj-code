#include <iostream>
#include <string>

using namespace std;

using namespace std;

string check(string &s) {
    if (s.length() < 3) {
        return "WA";
    }
    if (s[0] != 'A') {
        return "WA";
    }
    int cnt_C = 0;
    for (int i = 1; i < s.length(); i ++) {
        if (s[i] < 'a' || 'z' < s[i]) {
            if (i >= 2 && s[i] == 'C') {
                cnt_C ++;
            } else {
                return "WA";
            }
        }
    }
    return cnt_C == 1 ? "AC" : "WA";
}

int main() {
    string s;
    cin >> s;
    cout << check(s);
    return 0;
}