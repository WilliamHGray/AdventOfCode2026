#include "Elves.h"
using namespace std;
#include<map>
#include<set>
#include <fstream>
#include <iostream>
vector<vector<int>> moves = { {0,-1},{1,0},{0,1},{-1,0} };

int exStoi(string k)
{
	int q;
	if (k.find('+') != string::npos)
	{
		q = stoi(k.substr(1));
	}
	else
	{
		q = stoi(k);
	}
	return q;
}

vector<int> calcPositions(string xStr, string yStr, vector<int> oldPos, bool reverse = false)
{
	int x, y;
	x = exStoi(xStr);
	y = exStoi(yStr);
	if (reverse)
	{
		x *= -1;
		y *= -1;
	}
	vector<int> offset = { x,y };
	return oldPos + offset;
}

vector<int> calcPositions(vector<int> first, vector<int> second, bool gotOffset = false)
{
	int x, y;
	if (gotOffset)
	{
		vector<int> diff = first - second;
		return first + diff;
	}
	else
	{
		x = (first[0] + second[0]) / 2;
		y = (first[1] + second[1]) / 2;
	}
	return { x,y };
}

int main() {
	vector<string> lines = readFile("aoc.txt");
	map<string, vector<int>> positions;
	
	vector<vector<string>> rel, bet;
	for (auto i : lines)
	{
		if (i.find("from") != string::npos)
		{
			vector<string> iSplit = splitString(i, ' '); //{X,is,'+/-j,+/-k',from,Y 
			vector<string> relTemp;
			relTemp.push_back(iSplit[0]);
			relTemp.push_back(iSplit[4]);
			vector<string> jSplit = splitString(iSplit[2], ',');
			relTemp.push_back(jSplit[0]);
			relTemp.push_back(jSplit[1]);
			rel.push_back(relTemp);
		}
		else if (i.find("between") != string::npos)
		{
			vector<string> iSplit = splitString(i, ' '); //{X,is,between,Y,and,Z 
			vector<string> betTemp;
			betTemp.push_back(iSplit[0]);
			betTemp.push_back(iSplit[3]);
			betTemp.push_back(iSplit[5]);
			bet.push_back(betTemp);
		}
		else
		{
			vector<string> iSplit = splitString(i, ' ');
			string node = iSplit[0];
			string posStr = iSplit[iSplit.size() - 1];
			vector<int> pos = splitStringI(posStr, ',');
			positions[node] = pos;
		}
	}


	while (rel.size() + bet.size() > 0)
	{
		vector<vector<string>> newRel, newBet;

		for (auto i : rel)
		{
			if (positions.contains(i[1]))
			{
				vector<int> pos = calcPositions(i[2], i[3], positions[i[1]]);
				positions[i[0]] = pos;
			}
			else if (positions.contains(i[0]))
			{
				vector<int> pos = calcPositions(i[2], i[3], positions[i[0]], true);
				positions[i[1]] = pos;
			}
			else
			{
				newRel.push_back(i);
			}
		}

		for (auto i : bet)
		{
			if (positions.contains(i[1]) && positions.contains(i[2]))
			{
				vector<int> pos = calcPositions(positions[i[1]],positions[i[2]]);
				positions[i[0]] = pos;
			}
			else if (positions.contains(i[1]) && positions.contains(i[0]))
			{
				vector<int> pos = calcPositions(positions[i[0]], positions[i[1]], true);
				positions[i[2]] = pos;
			}
			else if (positions.contains(i[0]) && positions.contains(i[2]))
			{
				vector<int> pos = calcPositions(positions[i[0]], positions[i[2]], true);
				positions[i[1]] = pos;
			}
			else
			{
				newBet.push_back(i);
			}
		}
		if (rel.size() == newRel.size() && bet.size() == newBet.size())
		{
			rel = newRel;
			bet = newBet;
			break;
		}
		rel = newRel;
		bet = newBet;
		if (positions.contains("SHOVEL") && positions.contains("X"))
		{
			break;
		}
	}

	

	print(positions["SHOVEL"]);

	print(positions["X"]);
}