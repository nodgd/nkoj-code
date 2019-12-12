#include <iostream>
#include <string>
#include <ctime>

using namespace std;

int main() {
    static string word[15] = {
        "零", "一", "二", "三", "四", 
        "五", "六", "七", "八", "九",
        "十","百"
    };
    static string tab[200];
    for (int i = 0; i < 200; i ++) {
        if (i <= 10) {
            tab[i] = word[i];
        } else if (i <= 19) {
            tab[i] = word[10] + word[i % 10];
        } else if (i <= 99) {
            tab[i] = word[i / 10] + word[10];
            if (i % 10) {
                tab[i] += word[i % 10];
            }
        } else if (i == 100) {
            tab[i] = word[1] + word[11];
        } else if (i <= 109) {
            tab[i] = word[1] + word[11] + word[0] + word[i % 10];
        } else if (i <= 199) {
            tab[i] = word[1] + word[11] + word[i % 100 / 10] + word[10];
            if (i % 10) {
                tab[i] += word[i % 10];
            }
        }
    }
    
    int x[][2] = {
        {0, 0},     //0
        {5, 0},     //1
        {10, 0},    //2
        {12, 0},    //3
        {10, 1},    //4
        {18, 2},    //5
        {10, 4},    //6
        {12, 5},    //7
        {18, 2},    //8
        {19, 11},   //9
        {17, 7},    //10
        {0, 98},    //11
        {99, 7},    //12
        {99, 97},   //13
        {62, 91},   //14
        {99, 58},   //15
        {80, 34},   //16
        {55, 55},   //17
        {45, 58},   //18
        {21, 81},   //19
        {71, 29},   //20
        {15, 55},   //21
        {50, 40},   //22
        {21, 79},   //23
        {19, 45},   //24
    };
    
    srand(time(0));
    int T = 100, T0 = 25, T1 = 90;
    cout << T << endl;
    for (int i = 0; i < T0; i ++) {
        int a = x[i][0], b = x[i][1];
        cout << tab[a] << " " << tab[b] << endl;
    }
    for (int i = T0; i < T1; i ++) {
        int a = rand() % 100;
        int b = rand() % 100;
        cout << tab[a] << " " << tab[b] << endl;
    }
    cout << "七三 零" << endl;        //1
    cout << "零五 一" << endl;        //2
    cout << "十十 二" << endl;        //3
    cout << "百 三" << endl;        //4
    cout << "一百 四" << endl;        //5
    cout << "一百零五 五" << endl;    //6
    cout << "一十九 六" << endl;    //7
    cout << "一百零 七" << endl;    //8
    cout << "四十零 八" << endl;    //9
    cout << "四十零七 九" << endl;    //10
    return 0;
}