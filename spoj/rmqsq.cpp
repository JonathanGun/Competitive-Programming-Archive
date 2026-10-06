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

const int MAX_N = 100'005;
const int LOG = 25;
int st[MAX_N][LOG];

int f(int a, int b) {
  return min(a, b);
}

void build(vi& arr, int N) {
  FOR(i, N) st[i][0] = arr[i];
  FORR(j, 1, LOG) {
    int half = 1 << (j - 1);
    for(int i = 0; i + (1 << j) <= N; i++) {
      st[i][j] = f(st[i][j - 1], st[i + half][j - 1]);
    }
  }
}

int query(int L, int R) {
  int p = __lg(R - L + 1);
  return f(st[L][p], st[R - (1 << p) + 1][p]);
}

void solve() {
  int N; cin >> N;
  vi arr(N); CINARR(arr, N);
  build(arr, N);

  int Q; cin >> Q;
  FOR(i, Q) {
    int L, R; cin >> L >> R;
    if (L > R) swap(L, R);
    cout << query(L, R) << endl;
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t = 1;
  // cin >> t;
  while (t--) solve();

  return 0;
}
