#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void solve() {
  ll a, b, c; cin >> a >> b >> c;
  ll score = max(abs(a + c - b), abs(a - b));
  cout << score << endl;
}

int main() {
  int t; cin >> t;
  for (int i = 0; i < t; i++) solve();
  return 0;
}
