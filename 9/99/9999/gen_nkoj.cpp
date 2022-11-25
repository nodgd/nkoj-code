#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    srand(time(0));
    for (int x = 0; x < 1e9; x += rand());
    int t = rand() % 7000 + 1000;
    while (clock() < t);
    return 0;
}