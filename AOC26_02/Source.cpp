#include "Elves.h"
using namespace std;
#include <map>

vector<vector<int>> moves = { {0,-1},{1,0},{0,1},{-1,0} };

int nextPos(char curr, char next, map<char, int> check, bool log=false)
{
	int step = check[next] - check[curr];
	if(log)cout << curr << "," << next << endl;
	if (step < 1)
	{
		step += 6;
	}
	if (log)
	{
		cout << step << endl;
	}
	return step;
}

int main() {
	vector<string> lines = readFile("aoc.txt");
	std::string instr = lines[0];
	map<char, int> positions;
	char currPos = 'r';
	positions['r'] = 0;
	positions['o'] = 1;
	positions['y'] = 2;
	positions['g'] = 3;
	positions['b'] = 4;
	positions['v'] = 5;
	string ideal = "rvbgyo";
	int total = 0;
	map<char, int> count;
	for (char i : instr)
	{
		count[i]++;
		total += nextPos(currPos, i, positions);
		currPos = i;
	}
	
	cout << total << endl;
	string newInstr;
	for (char i : ideal)
	{
		for (int j = 0; j < count[i]; j++)
		{
			newInstr += i;
		}
	}
	int total2 = 0;
	currPos = 'r';
	for (char i : newInstr)
	{
		total2 += nextPos(currPos, i, positions);
		currPos = i;
	}
	cout << total2 << endl;
}