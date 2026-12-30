// Unpack explicit local symbol tables, check PBD coverage, stream dense
// squares. All validation uses explicit runtime checks (active under -DNDEBUG).
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

[[noreturn]] static void fail(const string &msg) {
  cerr << "REJECT decode: " << msg << "\n";
  exit(1);
}

int main(int argc, char **argv) {
  if (argc != 2)
    fail("usage: decode witness.pbd");
  ifstream f(argv[1]);
  if (!f)
    fail("cannot open input file");
  int n = 0, k = 0, r = 0, b = 0;
  if (!(f >> n >> k >> r >> b))
    fail("malformed header");
  if (n <= 1 || n > 2500 || k <= 0 || k >= n || r <= 0 || b <= 0)
    fail("header parameters out of range");
  map<int, vector<int>> M;
  for (int z = 0; z < r; z++) {
    int s = 0;
    if (!(f >> s))
      fail("truncated template header");
    if (s <= k || s > n || M.count(s))
      fail("invalid or duplicate template size");
    auto &T = M[s];
    T.resize(static_cast<size_t>(k) * s * s);
    for (int &x : T) {
      if (!(f >> x) || x < 0 || x >= s)
        fail("template entry out of range");
    }
  }
  vector<vector<int>> B(static_cast<size_t>(b));
  vector<char> used(static_cast<size_t>(n) * n, 0), diag(static_cast<size_t>(n), 0);
  for (auto &L : B) {
    int s = 0;
    if (!(f >> s) || !M.count(s))
      fail("invalid block size");
    L.resize(static_cast<size_t>(s));
    for (int &x : L) {
      if (!(f >> x) || x < 0 || x >= n)
        fail("block point out of range");
    }
    for (int i = 0; i < s; i++) {
      if (s == k + 1) {
        char flag = i ? 1 : 2;
        if (diag[L[i]] && !(diag[L[i]] == 2 && flag == 2))
          fail("invalid overlap between exceptional blocks");
        diag[L[i]] = flag;
      }
      for (int j = 0; j < s; j++) {
        if (i != j) {
          if (L[i] == L[j])
            fail("duplicate point within block");
          size_t z = static_cast<size_t>(n) * L[i] + L[j];
          if (used[z])
            fail("ordered pair covered more than once");
          used[z] = 1;
        }
      }
    }
  }
  f >> ws;
  if (!f.eof())
    fail("trailing data after blocks");
  for (int u = 0; u < n * n; u++) {
    char expected = (u / n != u % n) ? 1 : 0;
    if (used[static_cast<size_t>(u)] != expected)
      fail("incomplete PBD pair coverage");
  }
  cout << n << " " << k << "\n";
  vector<char> data(static_cast<size_t>(2) * n * n);
  for (int a = 0; a < k; a++) {
    auto put = [&](int i, int j, int x) {
      size_t z = static_cast<size_t>(2) * (static_cast<size_t>(i) * n + j);
      data[z] = static_cast<char>(x & 255);
      data[z + 1] = static_cast<char>(x >> 8);
    };
    for (int i = 0; i < n; i++)
      put(i, i, i);
    for (auto &L : B) {
      int s = static_cast<int>(L.size());
      auto &T = M.at(s);
      for (int i = 0; i < s; i++)
        for (int j = 0; j < s; j++)
          if (i != j || s == k + 1)
            put(L[i], L[j], L[T[static_cast<size_t>((a * s + i) * s + j)]]);
    }
    cout.write(data.data(), static_cast<streamsize>(data.size()));
  }
  cout.flush();
  if (!cout)
    fail("stdout write error");
}
