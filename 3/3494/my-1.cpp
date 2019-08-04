#include <iostream>
#include <assert.h>

using namespace std;

const int MAX_A = 1000 + 5;

int count[MAX_A];

int main() {
    int n, m, score;
    cin >> n >> m;
    for (int i = 1; i <= n; i ++) {
        cin >> score;
        assert(0 <= score && score <= 1000);
        count[score] ++;
    }
    for (int i = 1; i <= m; i ++) {
        cin >> score;
        assert(0 <= score && score <= 1000);
        cout << count[score] << endl;
    }
    return 0;
}