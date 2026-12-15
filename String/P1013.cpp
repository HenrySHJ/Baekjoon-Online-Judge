#include <iostream>
#include <string>

using namespace std;

string p1 = "100+1+";
int m1 = p1.length();
string p2 = "01";
int m2 = p2.length();

void solve() {
	string text;
	cin >> text;
	int n = text.length();

	int i = 0;
	string pattern;
	int m;
	while (i < n) {
		int j = 0;

		if (text[i] == '1') {
			pattern = p1;
			m = m1;
		}
		else {
			pattern = p2;
			m = m2;
		}

		while (j < m) {
			if (text[i] == pattern[j]) {
				i++;
				j++;
			}
			else if (pattern[j] == '+') {
				while (text[i] == pattern[j - 1]) {
					if (pattern[j - 1] == 1 && i + 2 < n && text[i + 1] == '0' && text[i + 2] == '0')
						break;
					i++;
				}
					
				j++;
			}
			else {
				cout << "NO\n";
				return;
			}
		}
	}

	cout << "YES\n";
}

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	int T;
	cin >> T;
	while (T--) {
		solve();
	}
}