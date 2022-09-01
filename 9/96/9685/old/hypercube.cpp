#include <bits/stdc++.h>

std::vector<int> solve(int n, const std::vector<std::vector<int>> &A) {
  std::vector<int> p(1 << n);
  for (int i = 0; i < (1 << n); ++i) {
    p[i] = i;
  }
  return p;
}
