#include "Elves.h"
using namespace std;

vector<vector<int>> moves = { {0,-1},{1,0},{0,1},{-1,0} };

int solve(std::string instr)
{
	for (int q = 1; q <= instr.size(); q++)
	{
		bool valid = true;
		std::string sub = instr.substr(0,q);
		for (int i = q; i < instr.size(); i++)
		{
			int p = i % q;
			if (instr[i] == '?')
			{
				continue;
			}
			else if (sub[p] == '?')
			{
				sub[p] = instr[i];
			}
			else if (instr[i] != sub[p])
			{
				valid = false;
				break;
			}			
		}
		if (valid)
		{
			return q;
		}
	}
	return instr.size();
}

int main() {
	vector<string> lines = readFile("aoc.txt");
	int total = 0;
	std::string val;
	for (auto i : lines)
	{
		total += solve(i);
		val += i;
	}
	cout << total << endl;
	cout << solve(val) << endl;
}