#include "testlib.h"

using namespace std;

int T, N;
vector<int> A, B;

bool readAns(InStream& stream) {
    string s = stream.readString();
    if (s == "-1")
        return false;
    if (s.length() != N * 2)
        stream.quitf(_wa, "string length of %d expected", N * 2);
    if (count(s.begin(), s.end(), 'A') != N || count(s.begin(), s.end(), 'B') != N)
        stream.quitf(_wa, "string containing %d 'A's and %d 'B's expected", N, N);
    vector<int> arr(N * 2);
    for (int i = 0; i < N * 2; ++i)
        arr[i] = s[i] == 'A' ? A[i] : B[i];
    if (!is_sorted(arr.begin(), arr.end()))
        stream.quitf(_wa, "sequence is not increasing");

    return true;
}

int main(int argc, char* argv[]) {
    registerLemonChecker(argc, argv);

    T = inf.readInt();
    for (int tid = 1; tid <= T; tid ++) {
        N = inf.readInt();
        A.resize(N * 2);
        B.resize(N * 2);

        for (int i = 0; i < N * 2; ++i)
            A[i] = inf.readInt();
        for (int i = 0; i < N * 2; ++i)
            B[i] = inf.readInt();

        bool pans = readAns(ouf), jans = readAns(ans);

        if (pans == jans)
            ;
        else if (pans)
            quitf(_fail, "jury didn't find answer, but answer exists");
        else
            quitf(_wa, "participant didn't find answer, but answer exists");
    }
    quitf(_ok, "%d answer(s)", T);

    return 0;
}
