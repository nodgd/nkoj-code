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

int main() {
    cin >> N >> M;
    for (int i = 1; i <= N; i ++) {
        cin >> dict[i].second >> dict[i].first;
        d[i] = i;
    }
    sort(d + 1, d + 1 + N, cmp_by_dict);
    for (int i = 1; i <= M; i ++) {
        cin >> dict[0].first;
        int j = lower_bound(d + 1, d + 1 + N, 0, cmp_by_dict) - d;
        if (dict[d[j]].first == dict[0].first) {
            cout << dict[d[j]].second << endl;
        } else {
            cout << "eh" << endl;
        }
    }
    return 0;
}