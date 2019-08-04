#include <iostream>

using namespace std;

int main() {
    int n;
    string ans[5], str;
    for (int i = 0; i < 5; i ++) {
        ans[i] = "No Data";
    }
    cin >> n;
    for (int i = 1; i <= n; i ++) {
        cin >> str;
        if (str == "0" || str == "1") {
            ans[0] = str;
        } else if (str.find('.') != -1) {
            ans[2] = str;
        } else if (str[0] <= '9') {
            ans[1] = str;
        } else if (str.length() == 1 && str[0] >= 'A') {
            ans[3] = str;
        } else if (str[0] >= 'A') {
            ans[4] = str;
        }
    }
    for (int i = 0; i < 5; i ++) {
        cout << ans[i] << endl;
    }
    return 0;
}