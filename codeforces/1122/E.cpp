#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;
using ll = long long;

const int MAXV = 200000;
int spf[MAXV + 1];

void buildSpf() {
  for (int i = 2; i <= MAXV; ++i) {
    if (spf[i] == 0) {
      for (int j = i; j <= MAXV; j += i)
        if (spf[j] == 0) spf[j] = i;
    }
  }
}

// pii primeFactorRange(int n) {
//     if (n < 2) return {-1, -1};
//     int lo = -1, hi = -1;
//     for (int p = 2; p * p <= n; ++p) {
//         if (n % p == 0) {
//             if (lo == -1) lo = p;
//             hi = p;
//             while (n % p == 0) n /= p;
//         }
//     }
//     if (n > 1) {
//         if (lo == -1) lo = n;
//         hi = n;
//     }
//     return {lo, hi};
// }

void solve() {
  int n, k; cin >> n >> k;
  vector<int> freq(n + 1, 0);
  for (int i = 0; i < n; i++) {
    int v; cin >> v;
    freq[v]++;
  }

  vector<ll> cost(n+1, 0);
  for (int x = k+1; x <= n; x++) {
    ll best = LLONG_MAX;
    int curX = x;
    // decompose x, from smallest prime factor
    while (curX > 1) {
      int p = spf[curX];
      best = min(best, 1 + (ll)p * cost[x / p]);
      // skip same prime, go to next prime
      while (curX % p == 0) {
        curX /= p;
      }
    }
    cost[x] = best;
  }

  ll ans = 0;
  for (int v = 1; v <= n; v++) {
    ans += cost[v] * freq[v];
  }
  cout << ans << endl;
}

int main() {
  buildSpf();
  int t; cin >> t;
  while(t--) solve();
  return 0;
}
