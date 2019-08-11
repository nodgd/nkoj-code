#include <iostream>
#include <string>
#include <deque>

using namespace std;

int main() {
    deque<string> sb, sf;
    string op, page_now = "http://www.acm.org/";
    while (true) {
        cin >> op;
        if (op == "VISIT") {
            sb.push_back(page_now);
            sf.clear();
            cin >> page_now;
            cout << page_now << endl;
        } else if (op == "BACK") {
            if (sb.empty()) {
                cout << "Ignored" << endl;
            } else {
                sf.push_back(page_now);
                page_now = sb.back();
                sb.pop_back();
                cout << page_now << endl;
            }
        } else if (op == "FORWARD") {
            if (sf.empty()) {
                cout << "Ignored" << endl;
            } else {
                sb.push_back(page_now);
                page_now = sf.back();
                sf.pop_back();
                cout << page_now << endl;
            }
        } else {
            break;
        }
    }
    return 0;
}