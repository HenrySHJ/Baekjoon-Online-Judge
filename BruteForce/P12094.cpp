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
	// Pruning : Cant reach answer value with best value
	int n = board[0].size();
	int r = 10 - trial;
	int cur = 0;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			cur = max(cur, board[i][j]);
		}
	}

	// Update : if last trial or pruned
	ans = max(ans, cur);
	if (trial == 10 || (cur << r) <= ans) 
		return;
	

	// Backtrack and simulate
	for (int i = 0; i < 4; i++) {
		vector<vector<int>> nxt = nextBoard(board, i);
		if (board != nxt) {
			dfs(nxt, trial + 1);
		}
	}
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