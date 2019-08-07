#include <cstdio>
#include <cstring>

const int MAX_LEN = 14 + 5;
const int MAX_N = 10 + 5;

class Person {
    
public:
    char name[MAX_LEN];
    int money;
    int friCnt;
    int received;
    int given;
    char friList[MAX_N][MAX_LEN];
    
public:
    Person() {
        memset(name, 0, sizeof(name));
        money = 0;
        friCnt = 0;
        received = 0;
        given = 0;
        memset(friList, 0, sizeof(friList));
    }
    
    void readName() {
        scanf("%s", name);
    }
    
    void readOther() {
        scanf("%d%d", &money, &friCnt);
        if (friCnt != 0) {
            given = money / friCnt;
        }
        for (int i = 1; i <= friCnt; i ++) {
            scanf("%s", friList[i]);
        }
    }
    
    void write() {
        printf("%s %d\n", name, received - given * friCnt);
    }
};

int N;
Person p[MAX_N];

int getPersonByName(const char * const name) {
    for (int i = 1; i <= N; i ++) {
        if (strcmp(p[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        p[i].readName();
    }
    for (int i = 1; i <= N; i ++) {
        static char tmpName[MAX_LEN];
        scanf("%s", tmpName);
        int j = getPersonByName(tmpName);
        p[j].readOther();
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= p[i].friCnt; j ++) {
            int k = getPersonByName(p[i].friList[j]);
            p[k].received += p[i].given;
        }
    }
    for (int i = 1; i <= N; i ++) {
        p[i].write();
    }
    return 0;
}