#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

using namespace std;

[[noreturn]] inline void field_fail(const string &msg) {
  cerr << "ERROR field: " << msg << "\n";
  exit(1);
}

struct Field {
  int q = 0, p = 0, g = 0;
  int logg[101]{};
  int exp[201]{};
  int sum[101][101]{};
  int mul[101][101]{};

  explicit Field(int Q) : q(Q) {
    if (q < 2 || q > 100)
      field_fail("order out of range");
    fill_n(logg, 101, -1);
    for (p = 2; q % p; p++)
      ;
    int d = 0, w = q;
    while (w % p == 0) {
      d++;
      w /= p;
    }
    if (w != 1)
      field_fail("order is not a prime power");
    int poly = 0; // theta^d in base p
    if (d > 1) {
      switch (q) {
      case 4:
      case 8:
      case 16:
        poly = 3;
        break;
      case 9:
        poly = 2;
        break;
      case 25:
        poly = 3;
        break;
      case 27:
        poly = 4;
        break;
      case 32:
        poly = 5;
        break;
      case 49:
        poly = 6;
        break;
      case 64:
        poly = 3;
        break;
      case 81:
        poly = 4;
        break;
      default:
        field_fail("unsupported prime power extension");
      }
    }
    for (int i = 0; i < q; i++)
      for (int j = 0; j < q; j++) {
        int s = 0;
        for (int b = 1; b < q; b *= p)
          s += b * ((i / b + j / b) % p);
        sum[i][j] = s;
      }
    for (int i = 0; i < q; i++)
      for (int j = 0; j < q; j++) {
        int r = 0, u = i;
        for (int a = j; a; a /= p) {
          for (int b = 0; b < a % p; b++)
            r = sum[r][u];
          int carry = u * p / q;
          u = u * p % q;
          while (carry--)
            u = sum[u][poly];
        }
        mul[i][j] = r;
      }
    for (g = 1; g < q; g++) {
      int x = 1, t = 0;
      do {
        exp[t] = exp[t + q - 1] = x;
        logg[x] = t++;
        x = mul[x][g];
        if (t >= q)
          field_fail("multiplicative cycle overflow");
      } while (x != 1);
      if (t == q - 1)
        break;
    }
    if (g >= q)
      field_fail("no primitive element found");
    logg[0] = -1;
  }
};
