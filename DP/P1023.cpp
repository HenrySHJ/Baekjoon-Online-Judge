#include <iostream>
#include <vector>
#include <string>

using namespace std;

void solve() {
	int N;
	long long K;
	cin >> N >> K;

	// Intialize dp and base case
	// dp[i][j] : length i remains, need total j ')' 
	vector<vector<long long>> dp(N + 1, vector<long long>(N + 2, 0));
	dp[0][0] = 1;

	// Fill dp table
	for (int i = 1; i < N + 1; i++) {
		for (int j = 0; j <= i; j++) {
			dp[i][j] = dp[i - 1][j + 1];
			if (j > 0)
				dp[i][j] += dp[i - 1][j - 1];
		}
	}

	// No answer
	if (K >= (1LL << N) - dp[N][0]) {
		cout << -1 << '\n';
		return;
	}

	// Compute answer
	string ans = "";
	int j = 0;
	bool flag = false;

	for (int i = 0; i < N; i++) {
		// r : remaining length, c : rank count
		int r = N - 1 - i;
		long long c;

		// Broken string: no need to look dp table
		if (flag)
			c = 1LL << r;
		else
			c = (1LL << r) - (j + 1 <= N ? dp[r][j + 1] : 0);

		// add char into answer
		if (K < c) {
			ans += '(';
			j++;
		}
		else {
			ans += ')';
			K -= c;
			if (j == 0)
				flag = true;
			else
				j--;
		}
	}

	cout << ans << '\n';
}
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	solve();
}