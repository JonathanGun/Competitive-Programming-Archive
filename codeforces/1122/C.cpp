#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void solve() {
  int n; cin >> n;
  string s; cin >> s;

  if (s[0] == '1') {
    cout << count(s.begin(), s.end(), '0') << endl;
    return;
  }

  int cnt0[n], cnt1[n];
  int ans = n;
  for(int i = 0; i < n; i++) {
    if (i == 0) {
      cnt1[0] = s[0] == '1';
      cnt0[n - 1] = s[n - 1] == '0';
      continue;
    }
    cnt1[i] = cnt1[i - 1] + (s[i] == '1');
    cnt0[n - 1 - i] = cnt0[n - i] + (s[n - 1 - i] == '0');
  }

  // cout << "cnt0" << endl;
  // for (int i = 0; i < n; i++) cout << cnt0[i] << " "; cout << endl;
  // cout << "cnt1" << endl;
  // for (int i = 0; i < n; i++) cout << cnt1[i] << " "; cout << endl;

  for (int i = 0; i < n; i++) {
    ans = min(ans, (i > 0 ? cnt1[i - 1] : 0) + cnt0[i]);
  }
  ans = min(ans, cnt1[n - 1]);
  cout << ans << endl;
}

int main() {
  int t; cin >> t;
  for (int i = 0; i < t; i++) solve();
  return 0;
}
