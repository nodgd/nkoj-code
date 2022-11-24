#include <cstdio>
#include <ctime>

using namespace std;

const char week[8][10] = {
    "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"
};

int main() {
    time_t now = time(0);
    tm *dt = localtime(&now);
    printf("%04d/%02d/%02d %02d:%02d:%02d %s\n", 
        1900 + dt->tm_year, 1 + dt->tm_mon, dt->tm_mday, 
        dt->tm_hour, dt->tm_min, dt->tm_sec, week[dt->tm_wday]
    );
    return 0;
}