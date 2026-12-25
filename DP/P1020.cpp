#include <iostream>
#include <string>
#include <vector>
#include <cmath>

using namespace std;

void solve() {
	// Segment count for each number 0~9
	int seg[10] = {6,2,5,5,4,5,6,3,7,5};

	string input;
	cin >> input;

	// segment prefix count
	int total = 0;
	int N = input.length();
	vector<int> prefix(N, 0);
	for (int i = 0; i < N; i++) {
		int num = input[i] - '0';
		total += seg[num];
		if (i != 0)
			prefix[i] = prefix[i - 1] + seg[num];
		else
			prefix[i] = seg[num];
	}

	// Fixed: 0 ~ i-1, Changing: i+1 ~ N-1
	int i = N - 1;
	int d;
	int right;

	// Finding fixed point starting from right side
	while (i >= 0) {
		int j = N - 1 - i;
		bool found = false;

		// d : border, d + 1 ~ N - 1 : right side
		for (d = input[i] - '0' + 1; d <= 9; d++) {
			int pre = i - 1 >= 0 ? prefix[i - 1] : 0;
			right = total - pre - seg[d];

			// Checking minimum and maximum range
			if (right >= 2 * j && right <= 7 * j) {
				found = true;
				break;
			}
		}

		// Exit loop
		if (found)
			break;

		i--;
	}

	// Compute counter
	long long counter = 0;
	bool over = false;
	if (i < 0) {
		right = total;
		over = true;
	}
	else {
		for (int k = 0; k < i; k++)
			counter = counter * 10 + (input[k] - '0');
		counter = counter * 10 + d;
	}
	i++;

	// Fixing point from left side
	while (i <= N - 1) {
		int j = N - 1 - i;

		for (d = 0; d <= 9; d++) {
			int rest = right - seg[d];

			// Checking minimum and maximum range
			if (rest >= 2 * j && rest <= 7 * j) 
				break;
		}

		right -= seg[d];
		counter = counter * 10 + d;
		i++;
	}

	// Compute answer
	if (!over)
		cout << counter - stoll(input) << '\n';
	else {
		long long exp = 1;
		while (N--)
			exp *= 10;
		cout << exp + counter - stoll(input) << '\n';
	}
}

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	solve();
}