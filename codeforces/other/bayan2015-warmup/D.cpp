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
const int LOG = 17;
int st[MAX_N][LOG];
map<int, ll> cnt;

int f(int a, int b) {
  return gcd(a, b);
}

void build(vi& arr, int N) {
  FOR(i, N) st[i][0] = arr[i];
  FORR(j, 1, LOG) {
    int half = 1 << (j - 1);
    for (int i = 0; i + (1 << j) <= N; i++) {
      st[i][j] = f(st[i][j - 1], st[i + half][j - 1]);
    }
  }
}

int query(int L, int R) {
  int p = __lg(R - L + 1);
  return f(st[L][p], st[R - (1 << p) + 1][p]);
}

int lastSame(int L, int r, int N, int g) {
  int lo = r, hi = N - 1;
  while (lo < hi) {
    int mid = (lo + hi + 1) / 2;
    if (query(L, mid) == g) lo = mid;
    else hi = mid - 1;
  }
  return lo;
}

void countFrom(int L, int N) {
  int r = L;
  while (r < N) {
    int g = query(L, r);
    int end = lastSame(L, r, N, g);
    cnt[g] += end - r + 1;
    r = end + 1;
  }
}

void solve() {
  int N; cin >> N;
  vi arr(N); CINARR(arr, N);
  build(arr, N);
  FOR(L, N) countFrom(L, N);

  int Q; cin >> Q;
  FOR(i, Q) {
    int x; cin >> x;
    auto it = cnt.find(x);
    cout << (it == cnt.end() ? 0 : it->second) << endl;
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
