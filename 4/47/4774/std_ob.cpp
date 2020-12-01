#include <stdio.h>
#include <algorithm>
using namespace std;
const int N = 205;
typedef double db;

int n, m;
db f[N][2], powm[N];
int main() {
	int i, j, k;
	scanf("%d%d", &n, &m);
	if (m == 1) return printf("%d\n", n), 0;
	powm[0] = 1;
	for (i = 1; i <= n; i ++) powm[i] = powm[i - 1] / m;
	f[1][0] = 1;
	for (i = 2; i <= n; i ++) {
		f[i][0] = m * i * powm[i];
		for (j = 1; j < i; j ++) {
			f[i][1] += f[i - j][1] * (m - 2) * powm[j] * j + f[i - j][0] * (m - 1) * powm[j] * j;
			f[i][0] += f[i - j][1] * j * powm[j];
		}
	}
	db ans = f[n][1] + m * n * powm[n];
	for (i = 1; i < n; i ++)
		for (j = 1; i + j < n; j ++)
			ans += f[n - i - j][1] * (m - 2) * powm[i + j] * (i + j) + f[n - i - j][0] * (m - 1) * powm[i + j] * (i + j);
	printf("%.10lf\n", ans);
}