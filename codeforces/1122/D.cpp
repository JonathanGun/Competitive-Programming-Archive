#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll INF = 1e18;

void solve() {
  int n; cin >> n;
  vector<int> diff(n, 0);
  for (int i = 0; i < n; i++) {
    ll v; cin >> v;
    diff[i] = v - i;
  }
  sort(diff.begin(), diff.end(), greater<int>());

  // for (int i = 0; i < n; i++) cout << diff[i] << " "; cout << endl;

  int ans = 1, cur = 1;
  for (int i = 1; i < n; i++) {
    if (diff[i - 1] - 1 == diff[i]) cur++;
    else if (diff[i - 1] == diff[i]) continue;
    else cur = 1;
    ans = max(ans, cur);
  }
  cout << ans << endl;
}

int main() {
  int t; cin >> t;
  while(t--) solve();
  return 0;
}
