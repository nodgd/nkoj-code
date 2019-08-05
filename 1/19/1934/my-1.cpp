#include <iostream>
#include <algorithm>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M;
pair<string, string> dict[MAX_N];

string binary_search(const string &s) {
    int l = 1, r = N;
    while (l < r) {
        int m = (l + r) / 2;
        if (dict[m].first < s) {
            l = m + 1;
        } else {
            r = m;
        }
    }
    return dict[l].first == s ? dict[l].second : "eh";
}

int main() {
    cin >> N >> M;
    for (int i = 1; i <= N; i ++) {
        cin >> dict[i].second >> dict[i].first;
    }
    sort(dict + 1, dict + 1 + N);
    for (int i = 1; i <= M; i ++) {
        string s;
        cin >> s;
        cout << binary_search(s) << endl;
    }
    return 0;
}