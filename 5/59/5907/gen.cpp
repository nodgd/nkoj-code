#include <cstdio>
#include <cstdlib>
#include <ctime>

using namespace std;

bool is_prime(long long x) {
    if (x < 2) {
        return false;
    }
    for (long long i = 2; i * i <= x; i ++) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    int c = 19;
    long long C = 1000000000 / 2;
    long long n = (rand() << 15 | rand()) % C + C + 1;
    long long m = (rand() << 15 | rand()) % C + C;
    while (m % 6 || n + m + m < 0x80000000ll) {
        m = (rand() << 15 | rand()) % C + C + 1;
    }
    
    // long long n = 1;
    // long long m = 988;
    
    char buf[100];
    sprintf(buf, "data/data%d.in", c);
    FILE* f = fopen(buf, "w");
    fprintf(f, "%lld %lld\n", n, m);
    fclose(f);

    sprintf(buf, "my-1.exe < data/data%d.in > data/data%d.ans", c, c);
    system(buf);
    return 0;
}