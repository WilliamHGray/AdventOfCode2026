#include "Elves.h"
using namespace std;

vector<vector<int>> moves = { {0,-1},{1,0},{0,1},{-1,0} };

char getNPos(string seed, int64_t pos)
{
	if (pos<seed.size())
	{
		return seed[pos];
	}
	int64_t nPos = pos - seed.size();
	int64_t iter = (-1 + sqrt(1 + 8 * nPos)) / 2;
	int64_t iterStart = (iter+1) * (iter / 2.0);
	int64_t posInIter = nPos - iterStart;
	int64_t prevPos = 2 * iter - posInIter;
	return getNPos(seed,prevPos);
}

int main() {
	vector<string> lines = readFile("aoc.txt");
	string seed = lines[0].substr(6);
	int start = stoi(lines[1].substr(16));
	int length = stoi(lines[2].substr(17));
	int initLength = seed.size();
	int64_t start2 = 100000000000000 + start;
	
	for (int i = 5; i < 12; i++)
	{
		char c = getNPos(seed, i);
		cout << c << endl;
	}
	/*
	int k = 0;
	while (seed.length() < length + start)
	{
		string toCopy = seed.substr(k, k + 1);
		reverse(toCopy.begin(), toCopy.end());
		seed += toCopy;
		//cout << seed.size()-initLength << endl;
		k++;
	}*/
	string k;
	for (int i = start; i < start + length; i++)
	{
		k += getNPos(seed, i-1);
	}
	string k2;
	for (int64_t i = start2; i < start2 + length; i++)
	{
		k2 += getNPos(seed, i - 1);
	}
	//cout << seed.substr(start - 1, length) << endl;
	cout << k << endl;
	cout << k2 << endl;

	
}