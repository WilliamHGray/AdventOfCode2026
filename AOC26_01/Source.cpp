#include "Elves.h"
using namespace std;
#include <map>

vector<vector<int>> moves = { {0,-1},{1,0},{0,1},{-1,0} };

int main() {
	vector<string> lines = readFile("aoc.txt");
	map<int, int> values;
	for (auto i : lines)
	{
		int num = stoi(i);
		values[num]++;
	}
	int total = 1;
	int total2 = 1;
	int m1 = 0, m2 = 0, m3 = 0;
	int l1 = 1000, l2 = 1000, l3 = 1000;
	for (auto q : values)
	{
		if (q.second > m1)
		{
			m3 = m2;
			m2 = m1;
			m1 = q.second;
		}
		else if (q.second > m2)
		{
			m3 = m2;
			m2 = q.second;
		}
		else if (q.second > m3)
		{
			m3 = q.second;
		}
		if (q.second < l1)
		{
			l3 = l2;
			l2 = l1;
			l1 = q.second;
		}
		else if (q.second < l2)
		{
			l3 = l2;
			l2 = q.second;
		}
		else if (q.second < l3)
		{
			l3 = q.second;
		}
	}
	for (auto q : values)
	{
		if (q.second == m1)
		{
			cout << q.first << endl;
			total *= q.first;
		}
		else if (q.second == m2)
		{
			cout << q.first << endl;
			total *= q.first;
		}
		else if (q.second == m3)
		{
			cout << q.first << endl;
			total *= q.first;
		}
		if (q.second == l1)
		{
			cout << q.first << endl;
			total2 *= q.first;
		}
		else if (q.second == l2)
		{
			cout << q.first << endl;
			total2 *= q.first;
		}
		else if (q.second == l3)
		{
			cout << q.first << endl;
			total2 *= q.first;
		}
	}
	cout << total << endl;
	cout << total2 << endl;
}