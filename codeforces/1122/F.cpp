#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll INF = 1e18;

// walk from k-1 down to 2, use real copies, carry the shortfall down as debt
void walkDown(int k, vector<ll>& cnt, ll cap, ll& debt, ll& used) {
  debt = 0, used = 0;
  for (int v = k - 1; v >= 2; v--) {
    ll need = min(cap, 1 + debt);
    ll use = min(cnt[v], need);
    used += use;
    debt = min(cap, debt + need - use);
  }
}

// can the leftover elements cover the 0s and 1s at the bottom?
bool enoughZeroOne(ll debt, ll used, ll tot, ll cap) {
  ll need01 = 2 * min(cap, 1 + debt);
  return need01 <= tot - used;
}

bool can(int k, vector<ll>& cnt, ll tot) {
  if (k <= 1) return true;
  ll cap = tot + 1;
  ll debt, used;
  walkDown(k, cnt, cap, debt, used);
  return enoughZeroOne(debt, used, tot, cap);
}

// largest k in [1, lim] that can be made
int findMax(int lim, vector<ll>& cnt, ll tot) {
  int lo = 1, hi = lim;
  while (lo < hi) {
    int mid = (lo + hi + 1) / 2;
    if (can(mid, cnt, tot)) lo = mid;
    else hi = mid - 1;
  }
  return lo;
}

void solve() {
  int n; cin >> n;
  int lim = n + 64;
  vector<ll> cnt(lim + 1, 0);
  ll tot = 0, mx = 0;
  for (int i = 0; i < n; i++) {
    ll x, y; cin >> x >> y;
    tot += y;
    mx = max(mx, x);
    if (x <= lim) cnt[x] = y;
  }

  int best = findMax(lim, cnt, tot);
  cout << max(mx, (ll)best) << endl;
}

int main() {
  int t; cin >> t;
  while(t--) solve();
  return 0;
}
