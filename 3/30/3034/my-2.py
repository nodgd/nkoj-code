snm = input().split(' ')
n = int(snm[0])
m = int(snm[1])
s1, s2, s3 = 0, 0, 0
for i in range(1, n + 1):
    s1 += n % i
for i in range(1, m + 1):
    s2 += m % i
for i in range(1, min(n, m) + 1):
    s3 += (n % i) * (m % i)
print(s1, s2, s3)
ans = s1 * s2 - s3
P = 1000000007
print(ans, ans % P)

