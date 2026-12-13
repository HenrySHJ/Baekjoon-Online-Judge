#include <iostream>
#include <vector>
using namespace std;

int ans;

vector<vector<int>> nextBoard(vector<vector<int>> board, int id) {
	int n = board[0].size();

	// Push up
	if (id == 0) {
		for (int j = 0; j < n; j++) {
			int k = 0;
			for (int i = 0; i < n; i++) {
				if (board[i][j] == 0)
					continue;

				int c = 1;
				while (i + c < n && board[i + c][j] == 0)
					c++;

				if (i + c < n && board[i][j] == board[i + c][j]) {
					board[k][j] = board[i][j] + board[i + c][j];
					i += c;
				}
				else
					board[k][j] = board[i][j];
				k++;
			}

			for (k; k < n; k++)
				board[k][j] = 0;
		}
	}
	// push right
	else if (id == 1) {
		for (int i = 0; i < n; i++) {
			int k = n - 1;
			for (int j = n - 1; j >= 0; j--) {
				if (board[i][j] == 0)
					continue;

				int c = 1;
				while (j - c >= 0 && board[i][j - c] == 0)
					c++;

				if (j - c >= 0 && board[i][j] == board[i][j - c]) {
					board[i][k] = board[i][j] + board[i][j - c];
					j -= c;
				}
				else
					board[i][k] = board[i][j];
				k--;
			}

			for (k; k >= 0; k--)
				board[i][k] = 0;
		}
	}
	// push left
	else if (id == 2) {
		for (int i = 0; i < n; i++) {
			int k = 0;
			for (int j = 0; j < n; j++) {
				if (board[i][j] == 0)
					continue;

				int c = 1;
				while (j + c < n && board[i][j + c] == 0)
					c++;

				if (j + c < n && board[i][j] == board[i][j + c]) {
					board[i][k] = board[i][j] + board[i][j + c];
					j += c;
				}
				else
					board[i][k] = board[i][j];
				k++;
			}

			for (k; k < n; k++)
				board[i][k] = 0;
		}
	}
	// push down
	else {
		for (int j = 0; j < n; j++) {
			int k = n - 1;
			for (int i = n - 1; i >= 0; i--) {
				if (board[i][j] == 0)
					continue;

				int c = 1;
				while (i - c >= 0 && board[i - c][j] == 0)
					c++;

				if (i - c >= 0 && board[i][j] == board[i - c][j]) {
					board[k][j] = board[i][j] + board[i - c][j];
					i -= c;
				}
				else
					board[k][j] = board[i][j];
				k--;
			}

			for (k; k >= 0; k--)
				board[k][j] = 0;
		}
	}
	return board;
}

void dfs(vector<vector<int>> board, int trial) {
	// Last trial: Update answer
	if (trial == 5) {
		int n = board[0].size();
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < n; j++)
				ans = max(ans, board[i][j]);
		}
		return;
	}

	// Backtrack and simulate
	dfs(nextBoard(board, 0), trial + 1);
	dfs(nextBoard(board, 1), trial + 1);
	dfs(nextBoard(board, 2), trial + 1);
	dfs(nextBoard(board, 3), trial + 1);
}

void solve() {
	int N;
	cin >> N;

	vector<vector<int>> board(N);

	// Initialize board
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			int k;
			cin >> k;
			board[i].push_back(k);
		}
	}

	ans = 0;
	dfs(board, 0);

	cout << ans << endl;
}

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	solve();
}