#include <iostream>
#include <queue>
using namespace std;

//递归·用数组
long long fac___(int n) {
    static long long f[30] = {1, 1};
    return f[n] ? f[n] : (f[n] = n * fac___(n - 1));
}


//非递归·用数组
int _fib[50];
//写个函数先预处理一遍
int fib_(int n) {
    return _fib[n];
}


//非递归·不用数组
int fib__(int n) {
    int a = 1, b = 1, temp;
    for (int i = 1; i < n; i ++) {
        temp = a + b;
        a = b;
        b = temp;
    }
    return a;
}

//递归
int fib(int n) {
    return n <= 2 ? 1 : fib(n - 2) + fib(n - 1);
}
//递归·用数组
int fib___(int n) {
    static int f[50] = {0, 1, 1};
    return f[n] ? f[n] : f[n] = fib___(n - 2) + fib___(n - 1);
}


//死递归
long long fac_(int n) {
    return n * fac_(n - 1);
}
//正确的写法
long long fac(int n) {
    return n <= 1 ? 1 : n * fac(n - 1);
}

int gcd(int x, int y) {
    return y ? gcd(y, x % y) : x;
}
int gcd_(int x, int y) {
    while (y) {
        int temp = x % y;
        x = y;
        y = temp;
    }
    return x;
}

int climb(int n) {
    if (n == 0 || n == 1) return 1;
    else if (n == 2) return climb(n - 1) + climb(n - 2);
    else if (n == 3) return climb(n - 1) + climb(n - 2) + climb(n - 3);
    else return climb(n - 1) + climb(n - 2) + climb(n - 3) + climb(n - 4);
}

int decom(int n, int m) {
    if (m == 1 || n == 0) return 1;
    else if (n < m) return decom(n, n);
    else return decom(n - m, m) + decom(n, m - 1);
}





struct Person {
    int age;
    double height;
    bool sex;
    string name;
};

struct Point2d {
    double x, y;
    Point2d(double x_ = 0, double y_ = 0) {
        x = x_;
        y = y_;
        cout << "Point2d(" << x << "," << y << ")" << endl;
    }
};

ostream& operator << (ostream& out, Point2d a) {
    out << a.x << " " << a.y << endl;
    return out;
}

int main() {
    Point2d B(1);
    cout << B << endl;


    Person me, nodgd;
    nodgd.age = 3;
    nodgd.height = 2.33;
    nodgd.name = "nodgd";
    nodgd.sex = true;
    me = nodgd;
    cout << me.name;

    deque<int> q;

    return 0;
}



