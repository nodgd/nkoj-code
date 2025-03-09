// deepseek + nodgd

#include <cstdio>
#include <vector>
#include <algorithm>

void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

bool checkRearrangement(const std::vector<long long>& a, const std::vector<long long>& b) {
    std::vector<long long> sortedA = a;
    std::vector<long long> sortedB = b;

    std::sort(sortedA.begin(), sortedA.end());
    std::sort(sortedB.begin(), sortedB.end());

    return sortedA == sortedB;
}

int main() {
    FILE* fin = fopen("input.txt", "r");
    FILE* fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    int n;
    fscanf(fin, "%d", &n);

    std::vector<long long> a(n), b(n);

    // 从 input.txt 读取 a[1] 到 a[n]
    for (int i = 0; i < n; ++i) {
        fscanf(fin, "%lld", &a[i]);
    }

    // 从 output.txt 读取 b[1] 到 b[n]，并检查数据格式
    for (int i = 0; i < n; ++i) {
        if (fscanf(fout, "%lld", &b[i]) != 1) {
            quitf(0, "read failed");
        }
    }

    // 检查是否有多余的数据
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }

    // 检查条件
    bool isValid = true;

    // 检查是否每一项都满足 a[i] & b[i] == 0
    for (int i = 0; i < n; ++i) {
        if ((a[i] & b[i]) != 0) {
            isValid = false;
            break;
        }
    }

    // 检查 b 是否可以通过 a 重新排列得到
    if (isValid && checkRearrangement(a, b)) {
        quitf(1, "ok");
    } else {
        quitf(0, "wrong answer");
    }

    return 0;
}