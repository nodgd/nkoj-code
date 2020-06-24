#include <iostream>
#include <algorithm>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M;
pair<string, string> dict[MAX_N];
int d[MAX_N];

bool cmp_by_dict(int x, int y) {
    return dict[x] < dict[y];
}

string binary_search(const string &s) {
    int l = 1, r = N;
    while (l < r) {
        int m = (l + r) / 2;
        if (dict[d[m]].first < s) {
            l = m + 1;
        } else {
            r = m;
        }
    }
    return dict[d[l]].first == s ? dict[d[l]].second : "eh";
}

int main() {
    ios::sync_with_stdio(false);
    cin >> N >> M;
    for (int i = 1; i <= N; i ++) {
        cin >> dict[i].second >> dict[i].first;
        d[i] = i;
    }
    sort(d + 1, d + 1 + N, cmp_by_dict);
    for (int i = 1; i <= M; i ++) {
        string s;
        cin >> s;
        cout << binary_search(s) << endl;
    }
    return 0;
}