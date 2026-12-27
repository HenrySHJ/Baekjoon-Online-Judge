#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	vector<string> table;
	vector<int> len;
	int maxlen = 0;
	for (int i = 0; i < 5; i++) {
		string str;
		cin >> str;
		table.push_back(str);

		int length = str.length();
		len.push_back(length);
		maxlen = max(maxlen, length);
	}
	
	for (int j = 0; j < maxlen; j++) {
		for (int i = 0; i < 5; i++) {
			if (j < len[i])
				cout << table[i][j];
		}
	}
}