// Standalone MOLS verifier. No geometry or field arithmetic.
// Usage: verify file expected_n expected_k
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

[[noreturn]] static void fail(const string &s) {
  cerr << "REJECT " << s << "\n";
  exit(1);
}

int main(int argc, char **argv) {
  if (argc != 4)
    fail("need path n k");
  int n = stoi(argv[2]), k = stoi(argv[3]);
  if (n < 2 || k < 1 || k >= n || n > 10000)
    fail("parameters");
  ifstream input(argv[1], ios::binary);
  if (!input)
    fail("open");
  string line;
  if (!getline(input, line) || line != to_string(n) + " " + to_string(k))
    fail("header");
  int cells = n * n;
  vector<vector<unsigned short>> values(
      static_cast<size_t>(k), vector<unsigned short>(static_cast<size_t>(cells)));
  for (auto &square : values)
    for (auto &v : square) {
      int lo = input.get(), hi = input.get();
      if (lo < 0 || hi < 0)
        fail("truncated");
      int a = lo + 256 * hi;
      if (a >= n)
        fail("alphabet");
      v = static_cast<unsigned short>(a);
    }
  if (input.get() != EOF || input.bad())
    fail("trailing data or read error");
  vector<unsigned char> seen(static_cast<size_t>(cells));
  for (int s = 0; s < k; s++)
    for (int i = 0; i < n; i++)
      for (int direction : {0, 1}) {
        fill_n(seen.begin(), n, 0);
        for (int j = 0; j < n; j++)
          if (seen[values[static_cast<size_t>(s)]
                         [static_cast<size_t>(direction ? j * n + i : i * n + j)]]++)
            fail("Latin s=" + to_string(s) + (direction ? " col=" : " row=") +
                 to_string(i));
      }
  for (int s = 0; s < k; s++)
    for (int t = s + 1; t < k; t++) {
      fill(seen.begin(), seen.end(), 0);
      for (int i = 0; i < cells; i++) {
        int a = values[static_cast<size_t>(s)][static_cast<size_t>(i)];
        int b = values[static_cast<size_t>(t)][static_cast<size_t>(i)];
        if (seen[static_cast<size_t>(a * n + b)]++)
          fail("orthogonality squares=" + to_string(s) + "," + to_string(t) +
               " repeated=" + to_string(a) + "," + to_string(b) +
               " cell=" + to_string(i / n) + "," + to_string(i % n));
      }
    }
  cout << "PASS n=" << n << " k=" << k << " lines=" << 2 * k * n
       << " pairs=" << k * (k - 1) / 2
       << " tuples=" << 1LL * cells * k * (k - 1) / 2 << "\n";
}
