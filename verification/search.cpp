#include "field.hpp"

using U = uint64_t;
static int byorder[2501];
static long long frequency[2501];
static int B[2501], best[2501], q, m, e, d, h, D, H, quality[100];
static U cnt[70][70];
static int layers;
static long long necklaces, valid;

static void test(U A) {
  int t = popcount(A);
  if (t < 6 || t * m > 2500)
    return;
  int choices[64];
  fill_n(choices, D * H, 15);
  int sizes[64];
  for (int i = 0; i < m; i++) {
    int s = 0;
    for (int j = 0; j < layers; j++)
      s += popcount(A & cnt[i][j]);
    sizes[i] = s;
    int &c = choices[i % (D * H)];
    c &= (quality[s] >= 6) + 2 * (quality[s + 1] >= 6) +
         4 * (quality[s + 2] >= 6) + 8 * (quality[s + 3] >= 6);
    if (!c)
      return;
  }
  int ac[64] = {}, bc[64] = {};
  for (U z = A; z; z &= z - 1) {
    int i = countr_zero(z);
    ac[i % d] += d;
    bc[i % h] += h;
  }
  for (int X = 0; X <= 1; X++)
    for (int Y = 0; Y < (1 << D); Y++)
      for (int I = 0; I < (1 << H); I++) {
        bool ok = true;
        for (int i = 0; i < D * H; i++)
          if (!(choices[i] >> (X + (Y >> (i % D) & 1) + (I >> (i % H) & 1)) &
                1)) {
            ok = false;
            break;
          }
        if (!ok)
          continue;
        int k = 99;
        for (int i = 0; i < m; i++)
          k = min(
              k,
              quality[sizes[i] + X + (Y >> (i % D) & 1) + (I >> (i % H) & 1)]);
        int ny = popcount(unsigned(Y)) * m / D,
            ni = popcount(unsigned(I)) * m / H;
        for (int O = 0; O <= 1; O++)
          for (int J = 0; J <= 1; J++)
            for (int V = 0; V <= 1; V++) {
              int n = t * m + X * m + ny + ni + O + J + V;
              if (n > 2500)
                continue;
              int K = min({k, quality[t + X + V], quality[X * m + O + J],
                           quality[ny + O + V], quality[ni + J + V]});
              if (K < 6)
                continue;
              for (int a = 0; a < d; a++)
                K = min(K, quality[ac[a] + (Y >> (a % D) & 1) + J]);
              for (int a = 0; a < h; a++)
                K = min(K, quality[bc[a] + (I >> (a % H) & 1) + O]);
              if (K < 6)
                continue;
              // If every minimum block belongs to one parallel class, or is
              // a single boundary line, use a full set on those blocks.
              if (K < k) {
                int types =
                    (quality[X * m + O + J] == K) + (quality[ny + O + V] == K) +
                    (quality[ni + J + V] == K) + (quality[t + X + V] == K);
                bool horizontal = false, radial = false;
                for (int a = 0; a < d; a++)
                  horizontal |= quality[ac[a] + (Y >> (a % D) & 1) + J] == K;
                for (int a = 0; a < h; a++)
                  radial |= quality[bc[a] + (I >> (a % H) & 1) + O] == K;
                if (types + horizontal + radial == 1)
                  K++;
              }
              valid++;
              frequency[n]++;
              byorder[n] = max(byorder[n], K);
              if (K <= best[n])
                continue;
              best[n] = K;
              U y = 0, i = 0;
              for (int a = 0; a < d; a++)
                y |= U(Y >> (a % D) & 1) << a;
              for (int a = 0; a < h; a++)
                i |= U(I >> (a % H) & 1) << a;
              cout << n << " " << B[n] << " " << K << " " << q << " " << e
                   << " " << A << " " << X << " " << y << " " << i << " " << O
                   << " " << J << " " << V << endl;
            }
      }
}

static int r;
static U repeat;

static void gen(int a, int p, U x) {
  if (a == r) {
    if (r % p == 0) {
      necklaces++;
      test(x * repeat);
    }
    return;
  }
  U bit = x >> (a - p) & 1;
  gen(a + 1, p, x | (bit << a));
  if (!bit)
    gen(a + 1, a + 1, x | (1ULL << a));
}

int main(int argc, char **argv) {
  if (argc != 3 && argc != 4) {
    cerr << "usage: search q period [baseline_file]\n";
    return 1;
  }
  string baseline_path = (argc == 4) ? argv[3] : "data/live.txt";
  ifstream in(baseline_path);
  for (int &x : B) {
    if (!(in >> x)) {
      cerr << "ERROR search: failed reading baseline table " << baseline_path
           << "\n";
      return 1;
    }
  }
  copy_n(B, 2501, best);
  quality[0] = quality[1] = 99;
  for (int s : {8,  9,  11, 13, 16, 17, 19, 23, 25, 27, 29,
                31, 32, 37, 41, 43, 47, 49, 53, 59, 61, 64})
    quality[s] = s - 2;
  q = stoi(argv[1]);
  m = q - 1;
  r = stoi(argv[2]);
  if (r <= 0 || m % r != 0 || m >= 64 || r > 32) {
    cerr << "ERROR search: invalid q or period\n";
    return 1;
  }
  repeat = ((1ULL << m) - 1) / ((1ULL << r) - 1);
  Field f(q);
  for (e = 2; e < q - 1; e++) {
    if (e > m + 1 - e)
      continue; // exchange the two other coordinates
    d = gcd(e, m);
    h = gcd(e - 1, m);
    D = d;
    H = h;
    while (D + H > 9) {
      int &a = D > H ? D : H;
      for (int j = 2; j <= a; j++)
        if (a % j == 0) {
          a /= j;
          break;
        }
    }
    // y = g^i (x + 1), the generic line orbits
    layers = 0;
    for (int i = 0; i < m; i++) {
      fill_n(cnt[i], m, 0);
      for (int x = 1; x < q; x++)
        if (f.sum[x][1]) {
          int z = (i + f.logg[f.sum[x][1]] + m * m - e * f.logg[x]) % m;
          int j = 0;
          while (cnt[i][j] >> z & 1)
            j++;
          cnt[i][j] |= 1ULL << z;
          layers = max(layers, j + 1);
        }
    }
    fill_n(byorder, 2501, 0);
    fill_n(frequency, 2501, 0);
    necklaces = valid = 0;
    gen(1, 1, 0);
    test((1ULL << m) - 1);
    for (int n = 1; n <= 2500; n++)
      if (frequency[n])
        cerr << "order " << n << " " << B[n] << " " << byorder[n] << " "
             << frequency[n] << "\n";
    cerr << q << " " << r << " " << e << " " << D << " " << H << " "
         << necklaces + 1 << " " << valid << "\n";
  }
}
