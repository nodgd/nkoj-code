#include <iostream>

using namespace std;

int main() {
    int k;
    cin >> k;
    if (k < 1 || k > 88) {
        cout << "meiyou" << endl;
    } else if (k % 12 == 2 || k % 12 == 5 || k % 12 == 7 || k % 12 == 10 || k % 12 == 0) {
        cout << "black" << endl;
    } else {
        cout << "white" << endl;
    }
    return 0;
}