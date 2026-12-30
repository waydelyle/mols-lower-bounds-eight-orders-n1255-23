#include "field.hpp"
#include <map>

[[noreturn]] static void build_fail(const string &msg) {
  cerr << "ERROR build: " << msg << "\n";
  exit(1);
}

int main(int argc, char **argv) {
  // Usage: build out.pbd q k [exponent mask X Y I O J V]
  if (argc != 4 && argc != 12)
    build_fail("usage: build out.pbd q k [e A X Y I O J V]");
  int q = stoi(argv[2]), k = stoi(argv[3]), m = q - 1;
  Field f(q);
  vector<vector<int>> blocks;
  int n = 0;
  if (argc == 4) {
    n = q;
    if (k != m)
      build_fail("direct field mode requires k == q - 1");
    blocks.emplace_back(q);
    iota(blocks[0].begin(), blocks[0].end(), 0);
  } else {
    int e = stoi(argv[4]);
    auto A = stoull(argv[5]);
    int X = stoi(argv[6]);
    auto Y = stoull(argv[7]), I = stoull(argv[8]);
    int d = gcd(e, m), h = gcd(e - 1, m);
    vector<int> id(q * q + q + 1, -1);
    for (int x = 0; x < q; x++)
      for (int y = 0; y < q; y++) {
        bool keep = !x   ? (!y ? stoi(argv[9]) : (Y >> (f.logg[y] % d) & 1))
                    : !y ? X
                         : (A >> ((f.logg[y] + m * m - e * f.logg[x]) % m) & 1);
        if (keep)
          id[q * x + y] = n++;
      }
    for (int a = 0; a <= q; a++)
      if (a == q ? stoi(argv[11])
          : !a   ? stoi(argv[10])
                 : (I >> (f.logg[a] % h) & 1))
        id[q * q + a] = n++;
    auto line = [&](const vector<int> &v) {
      vector<int> B;
      for (int i : v)
        if (id[i] >= 0)
          B.push_back(id[i]);
      if (B.size() > 1)
        blocks.push_back(B);
    };
    for (int a = 0; a <= q; a++)
      for (int b = 0; b < q; b++) {
        vector<int> v{q * q + a};
        for (int x = 0; x < q; x++)
          v.push_back(a == q ? q * b + x : q * x + f.sum[f.mul[a][x]][b]);
        line(v);
      }
    vector<int> v(q + 1);
    iota(v.begin(), v.end(), q * q);
    line(v);
  }
  // Serialize explicitly as point lists and a local lookup table per block size.
  // Place any shared point first on every exceptional block of size k + 1.
  vector<int> count(n);
  map<int, int> hist;
  for (auto &B : blocks) {
    int bs = static_cast<int>(B.size());
    hist[bs]++;
    if (bs == k + 1)
      for (int x : B)
        count[x]++;
  }
  for (auto &B : blocks)
    if (static_cast<int>(B.size()) == k + 1) {
      int c = -1;
      for (int i = 0; i <= k; i++)
        if (count[B[i]] > 1) {
          if (c >= 0)
            build_fail("exceptional block has multiple shared points");
          c = i;
        }
      if (c >= 0)
        swap(B[0], B[c]);
    }
  ofstream out(argv[1]);
  if (!out)
    build_fail("cannot open output file");
  out << n << " " << k << " " << hist.size() << " " << blocks.size() << "\n";
  for (auto [s, c] : hist) {
    (void)c;
    if (s < k + 1)
      build_fail("block size smaller than k + 1");
    Field F(s);
    out << s << "\n";
    for (int a = 0; a < k; a++)
      for (int i = 0; i < s; i++)
        for (int j = 0; j < s; j++) {
          int t = a + (s == k + 1 ? 1 : 2);
          int u = s == k + 1 ? i : F.sum[i][F.mul[F.mul[t][i]][F.p - 1]];
          out << F.sum[u][F.mul[t][j]] << (j == s - 1 ? '\n' : ' ');
        }
  }
  for (auto &B : blocks) {
    out << B.size();
    for (int x : B)
      out << " " << x;
    out << "\n";
  }
  out.close();
  if (!out)
    build_fail("write error");
  cout << "n=" << n << " k=" << k << " g=" << f.g << " blocks";
  for (auto [s, c] : hist)
    cout << " " << s << "x" << c;
  cout << "\n";
}
