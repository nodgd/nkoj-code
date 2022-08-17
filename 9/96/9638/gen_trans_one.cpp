#include <bits/stdc++.h>

using namespace std;

int main(int argc, char* argv[]) {
    static char buf[32 << 20];
    assert(argc == 3);
    string name = argv[1];
    fprintf(stderr, "name=%s\n", name.c_str());

    FILE *fin = fopen(("data_ori/" + name).c_str(), "rb");
    FILE *fout = fopen(("data/" + name).c_str(), "wb");
    for (int h = atoi(argv[2]); h --; ) {
        fscanf(fin, "%[^\n]\n", buf);
    }
    int len = fread(buf, 1, sizeof(buf), fin);
    fwrite(buf, 1, len, fout);
    return 0;
}