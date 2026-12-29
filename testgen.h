#pragma once
#include <bits/stdc++.h>
using namespace std;

namespace testgen {

inline mt19937_64& rng() {
  static mt19937_64 engine(
      chrono::steady_clock::now().time_since_epoch().count());
  return engine;
}

// 1. Single random integer in [l, r]
inline long long next_int(long long l, long long r) {
  return uniform_int_distribution<long long>(l, r)(rng());
}

// 2. Random real number in [l, r]
inline double next_double(double l, double r) {
  return uniform_real_distribution<double>(l, r)(rng());
}

// 3. Random array of size n with elements in [l, r]
inline vector<long long> next_array(int n, long long l, long long r) {
  vector<long long> a(n);
  for (int i = 0; i < n; i++) a[i] = next_int(l, r);
  return a;
}

// 4. Random array of n DISTINCT elements in [l, r]
inline vector<long long> next_distinct_array(int n, long long l, long long r) {
  assert(r - l + 1 >= n);
  unordered_set<long long> used;
  vector<long long> a;
  a.reserve(n);
  while ((int)a.size() < n) {
    long long x = next_int(l, r);
    if (used.insert(x).second) a.push_back(x);
  }
  return a;
}

// 5. Random permutation of 1..n (or 0..n-1 if zero_indexed = true)
inline vector<int> next_perm(int n, bool zero_indexed = false) {
  vector<int> p(n);
  iota(p.begin(), p.end(), zero_indexed ? 0 : 1);
  shuffle(p.begin(), p.end(), rng());
  return p;
}

// 6. Random string of length n from a custom character set
inline string next_string(int n, const string& charset = "abcdefghijklmnopqrstuvwxyz") {
  string s(n, ' ');
  for (int i = 0; i < n; i++) {
    s[i] = charset[next_int(0, (long long)charset.size() - 1)];
  }
  return s;
}

// 7. Random R x C matrix with values in [l, r]
inline vector<vector<long long>> next_matrix(int r, int c, long long low, long long high) {
  vector<vector<long long>> grid(r, vector<long long>(c));
  for (int i = 0; i < r; i++)
    for (int j = 0; j < c; j++)
      grid[i][j] = next_int(low, high);
  return grid;
}

// 8. Random Tree with n nodes (1-indexed)
inline vector<pair<int, int>> next_tree(int n) {
  vector<int> p = next_perm(n);
  vector<pair<int, int>> edges;
  for (int i = 1; i < n; i++) {
    int parent = p[next_int(0, i - 1)];
    edges.push_back({parent, p[i]});
  }
  shuffle(edges.begin(), edges.end(), rng());
  return edges;
}

// 9. Random Simple Connected Graph (n nodes, m edges, no self-loops or multi-edges)
inline vector<pair<int, int>> next_connected_graph(int n, int m) {
  assert(m >= n - 1 && 1LL * m <= 1LL * n * (n - 1) / 2);
  auto edges = next_tree(n);
  set<pair<int, int>> seen;
  for (auto [u, v] : edges) {
    if (u > v) swap(u, v);
    seen.insert({u, v});
  }
  while ((int)edges.size() < m) {
    int u = (int)next_int(1, n);
    int v = (int)next_int(1, n);
    if (u == v) continue;
    int a = min(u, v), b = max(u, v);
    if (seen.insert({a, b}).second) {
      edges.push_back({u, v});
    }
  }
  shuffle(edges.begin(), edges.end(), rng());
  return edges;
}

// 10. Random Intervals [L, R] within [min_val, max_val]
inline vector<pair<long long, long long>> next_intervals(int q, long long min_val, long long max_val) {
  vector<pair<long long, long long>> res(q);
  for (int i = 0; i < q; i++) {
    long long l = next_int(min_val, max_val);
    long long r = next_int(min_val, max_val);
    if (l > r) swap(l, r);
    res[i] = {l, r};
  }
  return res;
}

// Helper to print any vector cleanly on one line
template <typename T>
inline void print_vec(ostream& out, const vector<T>& v) {
  for (size_t i = 0; i < v.size(); i++) {
    out << v[i] << (i + 1 == v.size() ? "" : " ");
  }
  out << "\n";
}

}  // namespace testgen

