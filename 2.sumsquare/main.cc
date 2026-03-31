#include <cmath>
#include <iostream>
#ifdef ONLINE_JUDGE
#include <bits/stdc++.h>
#endif

using namespace std;
typedef long long ll;

void solve(ll t) {
  ll sum = t * (2 * t - 1) * (2 * t + 1) / 3;
  cout << sum << endl;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  ll t = 915000 / 2;
  solve(t);
  return 0;
}
