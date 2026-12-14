#include <iostream>
#include <string>
#include <vector>
#include <map>
#define MAX 1000000001

using namespace std;

void solve() {
	int N, M;
	cin >> N >> M;

	// Ingredient name, price
	map<string, long long> shop;
	vector<pair<string, vector<pair<string, int>>>> info;
	for (int i = 0; i < N; i++) {
		string item;
		int price;
		cin >> item >> price;
		shop.insert(make_pair(item, price));
	}

	// Parse Combinations
	for (int i = 0; i < M; i++) {
		pair<string, vector<pair<string, int>>> combination;

		// Read Combination
		string line;
		cin >> line;

		// Check item name
		string item;
		int idx = 0;
		while (line[idx] != '=') {
			item += line[idx];
			idx++;
		}

		// Add to shop list as default value if doesnt exists
		shop[item];

		combination.first = item;
		idx++;

		// Check combination list
		while (line[idx] != '\0') {
			int count = 0;
			if (line[idx] >= '0' && line[idx] <= '9') {
				count = count * 10 + (line[idx] - '0');
				idx++;
			}

			string ingredient;
			while (line[idx] >= 'A' && line[idx] <= 'Z') {
				ingredient += line[idx];
				idx++;
			}
			
			combination.second.push_back(make_pair(ingredient, count));

			if (line[idx] == '+')
				idx++;
		}
		// Add new combination
		info.push_back(combination);
	}

	int s = shop.size();
	for (int k = 0; k < s; k++) {
		int v = info.size();
		for (int i = 0; i < v; i++) {
			long long price = 0;
			string item = info[i].first;
			int e = info[i].second.size();
			bool flag = true;
			for (int j = 0; j < e; j++) {
				string ingredient = info[i].second[j].first;
				int count = info[i].second[j].second;
				if (shop[ingredient] == 0)
					flag = false;
				price += shop[ingredient] * count;
				price = min(price, (long long) MAX);
			}
			if (flag) {
				if (shop[item] == 0)
					shop[item] = price;
				else
					shop[item] = min(shop[item], price);
			}
				
		}
	}

	// Print answer
	if (shop["LOVE"] != 0)
		cout << min(shop["LOVE"], (long long)MAX) << endl;
	else
		cout << -1 << endl;
}
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	solve();
}