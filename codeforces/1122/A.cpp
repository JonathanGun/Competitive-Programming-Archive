#include <bits/stdc++.h>
using namespace std;

void solve() {
  int n; cin >> n;
  int a, b, c; cin >> a >> b >> c;
  cout << n - min(min(a, b), c) << endl;
}

int main() {
  int t; cin >> t;
  for (int i = 0; i < t; i++) solve();
  return 0;
}
