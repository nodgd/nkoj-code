#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    stack<char> st;
    freopen("data6.in", "w", stdout);
    int N = 1000000;
    for (int i = 1; i <= N; i ++) {
        if (i + st.size() - 1 >= N) {
            printf("%c", st.top());
            st.pop();
        } else if (st.empty() || rand() % 2 == 0){
            int k = rand() % 4;
            char a = "([{<"[k], b = ")]}>"[k];
            printf("%c", a);
            st.push(b);
        } else {
            printf("%c", st.top());
            st.pop();
        }
    }
    return 0;
}