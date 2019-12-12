#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

char a[MAX_N];

int main() {
    scanf("%s", a);
    stack<char> st;
    for (int i = 0; a[i]; i ++) {
        if (a[i] == '(' || a[i] == '[' || a[i] == '{' || a[i] == '<') {
            st.push(a[i]);
        } else if (st.empty() || 
            a[i] == ')' && st.top() != '(' ||
            a[i] == ']' && st.top() != '[' ||
            a[i] == '}' && st.top() != '{' ||
            a[i] == '>' && st.top() != '<') {
            printf("yES\n");
            return 0;
        } else {
            st.pop();
        }
    }
    if (st.empty()) {
        printf("Yes\n");
    } else {
        printf("yES\n");
    }
    return 0;
}