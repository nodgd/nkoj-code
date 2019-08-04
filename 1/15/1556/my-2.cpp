#include <iostream>
using namespace std;
int main() {
    int A, B, a, b;
    cin >> A >> B;
    for (a = 0; A; A /= 10) a += A % 10;
    for (b = 0; B; B /= 10) b += B % 10;
    cout << a * b << endl;
    return 0;
}