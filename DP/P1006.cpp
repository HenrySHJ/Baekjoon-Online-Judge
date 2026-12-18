#include <iostream>
#include <vector>

using namespace std;

const int INF = 1e9;

void solve() {
	int N, W;
	cin >> N >> W;
	vector<vector<int>> area(N, vector<int>(2, 0));

	// Fill enemies info
	for (int j = 0; j < 2; j++)
		for (int i = 0; i < N; i++)
			cin >> area[i][j];

	int ans = INF;
	bool top = area[0][0] + area[N - 1][0] <= W;
	bool bot = area[0][1] + area[N - 1][1] <= W;

	// 0 : none, 1 : top, 2 : bot, 3 : both
	vector<vector<int>> dp(N, vector<int>(4, 0));
	for (int k = 0; k < 4; k++) {
		if (k > 0 && N == 1)
			break;
		if ((k == 1 || k == 3) && !top)
			continue;
		if ((k == 2 || k == 3) && !bot)
			continue;

		vector<vector<int>> dp(N, vector<int>(4, 0));
		// Base case
		dp[0][0] = 0;
		dp[0][1] = 1;
		dp[0][2] = 1;
		dp[0][3] = (area[0][0] + area[0][1] <= W) ? 1 : 2;

		if (k == 1) { dp[0][0] = INF; dp[0][1] = 0;   dp[0][2] = INF; dp[0][3] = 1; }
		if (k == 2) { dp[0][0] = INF; dp[0][1] = INF; dp[0][2] = 0;   dp[0][3] = 1; }
		if (k == 3) { dp[0][0] = INF; dp[0][1] = INF; dp[0][2] = INF; dp[0][3] = 0; }

		// Bottom up
		for (int i = 1; i < N; i++) {
			dp[i][0] = dp[i - 1][3];

			int a = (area[i - 1][0] + area[i][0] <= W) ? 0 : 1;
			int b = (area[i - 1][1] + area[i][1] <= W) ? 0 : 1;
			int c = (area[i][0] + area[i][1] <= W) ? 0 : 1;
			dp[i][1] = min(dp[i - 1][3], dp[i - 1][2] + a) + 1;
			dp[i][2] = min(dp[i - 1][3], dp[i - 1][1] + b) + 1;
			dp[i][3] = min(min(dp[i - 1][3] + c - 1, dp[i - 1][2] + a), min(dp[i - 1][1] + b, dp[i - 1][0] + a + b)) + 2;
		}

		// Choose answer
		if (k == 0) ans = min(ans, dp[N - 1][3]);
		if (k == 1) ans = min(ans, dp[N - 1][2] + 1);
		if (k == 2) ans = min(ans, dp[N - 1][1] + 1);
		if (k == 3) ans = min(ans, dp[N - 1][0] + 2);
	}

	cout << ans << '\n';
}

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	
	int T;
	cin >> T;
	while (T--)
		solve();
}