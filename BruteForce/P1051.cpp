#include <iostream>
#include <vector>
using namespace std;

void solve() {
	int N, M;
	cin >> N >> M;

	vector<string> rec(N);
	for (int i = 0; i < N; i++)
		cin >> rec[i];

	int ans = 1;
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < M; j++) {
			int k = 1;
			while (i + k < N && j + k < M) {
				if (rec[i][j] == rec[i + k][j] && rec[i][j] == rec[i][j + k] && rec[i][j] == rec[i + k][j + k]) {
					ans = max(ans, (k + 1) * (k + 1));
				}
				k++;
			}
		}
	}

	cout << ans << '\n';
}
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	solve();
}