#include <bits/stdc++.h>
#include <io.h>

using namespace std;

const string PROB = "XXXXXXXX";         // 此题的英文名
const string INPUT = PROB + ".in";      // 此题的输入文件名
const string OUTPUT = PROB + ".out";    // 此题的输出文件名
const string DATA_PATH = "../../data";  // lemon的数据文件夹
const int BUFFER_SIZE = 1 << 20;
const int HEADER_SIZE = 64 << 10;

vector<string> allfiles, files;
void dfs_data_forder(string path, _finddata_t &input_info) {
    _finddata_t info;
    string path_m = path + "/*";
    int handle = _findfirst(path_m.c_str(), &info);
    if (handle == -1) return;
    do {
        if (info.attrib == _A_SUBDIR) {
            string name = info.name;
            if (name == ".." || name == ".") continue;
            dfs_data_forder(path + "/" + name, input_info);
        } else {
            allfiles.push_back(path + "/" + info.name);
            if (info.size == input_info.size) {
                files.push_back(path + "/" + info.name);
            }
        }
    } while (!_findnext(handle, &info));
    _findclose(handle);
}
void find_input_file() {
    if (1) {    // 递归遍历data目录，找出文件大小与input一致的所有文件
        _finddata_t input_info;
        int handle = _findfirst(INPUT.c_str(), &input_info);
        dfs_data_forder(DATA_PATH, input_info);
        _findclose(handle);
    }
    if ((int) files.size() == 0) {  // 找不到，放弃
        exit(0);
    }
    static char buf0[BUFFER_SIZE], buf1[BUFFER_SIZE];
    if ((int)files.size() > 1) {    // 读取每个文件前64KB，找与input一致的文件
        vector<string> temp;
        FILE *f = fopen(INPUT.c_str(), "r");
        int len = fread(buf0, 1, HEADER_SIZE, f);
        fclose(f);
        for (int i = 0; i < (int)files.size(); i ++) {
            f = fopen(files[i].c_str(), "r");
            fread(buf1, 1, HEADER_SIZE, f);
            fclose(f);
            if (strncmp(buf0, buf1, len) == 0) {
                temp.push_back(files[i]);
            }
            memset(buf1, 0, sizeof(buf1));
        }
        files = temp;
        memset(buf0, 0, sizeof(buf0));
    }
    if ((int)files.size() > 1) {    // 完整读取每个文件，找与input一致的文件
        vector<string> temp;
        for (int i = 0, ok; i < (int)files.size(); i ++) {
            FILE *f0 = fopen(INPUT.c_str(), "r");
            FILE *f1 = fopen(files[i].c_str(), "r");
            for (ok = 1; ok; ) {
                int len0 = fread(buf0, 1, BUFFER_SIZE, f0);
                int len1 = fread(buf1, 1, BUFFER_SIZE, f1);
                ok &= len0 == len1;
                if (!len0) break;
                ok &= strncmp(buf0, buf1, len0) == 0;
                memset(buf0, 0, sizeof(buf0));
                memset(buf1, 0, sizeof(buf1));
            }
            if (ok) temp.push_back(files[i]);
        }
        files = temp;
    }
    if ((int)files.size() > 1) {    // 找文件路径与题目名称最相似的文件
        vector<string> temp;
        for (int i = 0; i < (int)files.size(); i ++) {
            string file_name = files[i];            
            for (int i = 0; i < (int)file_name.size(); i ++) {
                if ('A' <= file_name[i] && file_name[i] <= 'Z') {
                    file_name[i] += 32;
                }
            }
            if (file_name.find(PROB) >= 0) {
                temp.push_back(files[i]);
            }
        }
        if (temp.size()) files = temp;
    }
    if ((int) files.size() > 1) {   // 实在不行只能随便抽一个了
        srand(time(0));
        random_shuffle(files.begin(), files.end());
        files.resize(1);
    }
}
void strict_replace(string &str, string kwd) {
    while (1) {
        int n = str.length(), m = kwd.length(), ok = 1;
        for (int i = 0; i <= n - m; i ++) {
            if (i - 1 >= 0 && isalpha(str[i - 1])) continue;
            if (i + m < n && isalpha(str[i + m])) continue;
            string tmp;
            for (int j = 0; j < m; j ++) {
                tmp += tolower(str[i + j]);
            }
            if (tmp != kwd) continue;
            ok = 0;
            str = str.substr(0, i) + "$" + str.substr(i + m);
        }
        if (ok) break;
    }
}
void find_output_file() {
    string input = files[0];
    files.clear();
    string input_m = input;
    strict_replace(input_m, "in");
    for (int i = 0; i < (int)allfiles.size(); i ++) {
        string file_m = allfiles[i];
        strict_replace(file_m, "out");
        strict_replace(file_m, "ans");
        if (input_m == file_m) {
            files.push_back(allfiles[i]);
        }
    }
    if ((int)files.size() == 0) {   // 找不到输出文件，放弃
        exit(0);
    }
    if ((int)files.size() > 1) {    // 找到多个，随便抽一个
        random_shuffle(files.begin(), files.end());
        files.resize(1);
    }
}
void copy_output_file() {
    FILE *f0 = fopen(files[0].c_str(), "r");
    FILE *f1 = fopen(OUTPUT.c_str(), "w");
    static char buf[BUFFER_SIZE];
    for (int len; len = fread(buf, 1, BUFFER_SIZE, f0), len > 0; ) {
        fwrite(buf, 1, len, f1);
    }
    fclose(f0), fclose(f1);
}

int main() {
    find_input_file();
    find_output_file();
    copy_output_file();
    return 0;
}