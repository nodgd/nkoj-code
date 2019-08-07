#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

const int MAX_N = 3000 + 5;

int N;
string word[MAX_N];
int freq[MAX_N];
int idx[MAX_N];

int main() {
    cin >> N;
    for (int i = 1; i <= N; i ++) {
        cin >> word[i];
    }
    sort(word + 1, word + 1 + N);
    int n = 0;
    for (int i = 1; i <= N; i ++) {
        if (i == 1 || word[i] != word[i - 1]) {
            idx[++ n] = i;
        }
        freq[idx[n]] += 1;
    }
    auto cmp = [] (int i, int j) {
        if (freq[i] != freq[j]) {
            return freq[i] > freq[j];
        } else {
            return word[i] < word[j];
        }
    };
    sort(idx + 1, idx + 1 + n, cmp);
    for (int i = 1; i <= n && i <= 5; i ++) {
        cout << word[idx[i]] << endl;
    }
    return 0;
}