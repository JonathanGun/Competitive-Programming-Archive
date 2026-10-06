#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;

#define fi first
#define se second

#define FOR(i, n) for (int i = 0; i < (n); i++)
#define FORR(i, a, b) for (int i = (a); i < (b); i++)
#define ROF(i, n) for (int i = (n) - 1; i >= 0; i--)
#define CINARR(arr, n) FOR(_i, n) cin >> arr[_i]
#define COUTARR(arr, n) do { \
  FOR(_i, n) cout << arr[_i] << (_i + 1 < (n) ? " " : ""); \
  cout << endl; \
} while (0)
#define CIN2D(arr, n, m) FOR(_i, n) FOR(_j, m) cin >> arr[_i][_j]
#define COUT2D(arr, n, m) do { \
  FOR(_i, n) { \
    FOR(_j, m) cout << arr[_i][_j] << (_j + 1 < (m) ? " " : ""); \
    cout << endl; \
  } \
} while (0)
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()

const ll INF = 1e18;
const ll MOD = 1e9 + 7;

void solve() {
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t = 1;
  // cin >> t;
  while (t--) solve();

  return 0;
}
