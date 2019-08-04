#include <iostream>
using namespace std;
int main() {
    int A, B, ans = 0;
    cin >> A >> B;
    for (int a = A; a; a /= 10) 
        for (int b = B; b; b /= 10)
            ans += (a % 10) * (b % 10);
    cout << ans << endl;
    return 0;
}