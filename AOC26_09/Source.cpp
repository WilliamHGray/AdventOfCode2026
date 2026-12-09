#include "Elves.h"
using namespace std;
#include <queue>
#include <map>
#include <set>

vector<vector<int>> moves = { {0,-1},{1,0},{0,1},{-1,0} };
map<vector<int>, char> revAdjacencies;
int numSymbols = 0;

vector<int> followPath(vector<string>grid, vector<int> pos, vector<int> oldPos, map<char, vector<int>> adjacenies)
{
	queue<vector<int>> positions;
	set<vector<int>> checked;
	positions.push(pos);
	checked.insert(oldPos);

	while (!positions.empty())
	{
		vector<int> newPos = positions.front();
		positions.pop();
		char q = grid[newPos[1]][newPos[0]];
		if (q == '.')
		{
			return newPos;
		}
		vector<int> neighbours = adjacenies[q];

		vector<int> first = newPos + moves[neighbours[0]];
		vector<int> second = newPos + moves[neighbours[1]];
		if (!checked.contains(first))
		{
			checked.insert(first);
			positions.push(first);
		}
		if (!checked.contains(second))
		{
			checked.insert(second);
			positions.push(second);
		}
	}
}

vector<int> countAdjacencies(vector<string>grid, vector<int> pos, map<char, vector<int>> adjacenies, bool p2=false)
{
	vector<int> possibleAdjacencies;
	vector<int> empties;
	for (int i = 0; i<4; i++)
	{
		vector<int> newPos = pos + moves[i];
		int counter = (2 + i) % 4;
		if (checkPos(newPos, grid))
		{
			char q = grid[newPos[1]][newPos[0]];
			if (q == '#')
			{
				continue;
			}
			else if (q == '.')
			{
				empties.push_back(i);
				continue;
			}
			vector<int> neighbourAdjacents = adjacenies[q];
			if (neighbourAdjacents[0] == counter || neighbourAdjacents[1] == counter)
			{
				possibleAdjacencies.push_back(i);
			}
		}
	}
	int numPlaced = possibleAdjacencies.size();
	if (p2 && numPlaced == 1 && empties.size()>1)
	{
		vector<vector<int>> possibles;
		int dir = possibleAdjacencies[0];
		vector<int> newPos = pos + moves[dir];
		vector<int> endOfPath = followPath(grid, newPos, pos, adjacenies);
		for (int i = 0; i < empties.size();)
		{
			int emptyDir = empties[i];
			if (pos + moves[emptyDir] == endOfPath)
			{
				empties.erase(empties.begin() + i);
			}
			else
			{
				i++;
			}
		}
	}
	if (numPlaced < 2)
	{
		for (auto i : empties)
		{
			possibleAdjacencies.push_back(i);
		}
		sort(possibleAdjacencies.begin(), possibleAdjacencies.end());		
	}
	return possibleAdjacencies;
}

int64_t sumCosts(vector<string> grid, map<char, int> costs)
{
	int64_t total =0;
	for (int y = 0; y < grid.size(); y++)
	{
		for (int x = 0; x < grid[y].size(); x++)
		{
			char q = grid[y][x];
			int baseCost = costs[q];
			int64_t newCost = (1 + (1000 * x) + y) * baseCost;
			total += newCost;
		}
	}
	return total;
}

int main() {
	vector<string> grid = readFile("aoc.txt");
	queue<vector<int>> unknowns;
	map<char, int> costs;
	costs['|'] = 2;
	costs['-'] = 3;
	costs['F'] = 5;
	costs['7'] = 7;
	costs['L'] = 11;
	costs['J'] = 13;

	map<char, vector<int>> adjacenies;
	adjacenies['|'] = { 0,2 };
	adjacenies['-'] = { 1,3 };
	adjacenies['F'] = { 1,2 };
	adjacenies['7'] = { 2,3 };
	adjacenies['L'] = { 0,1 };
	adjacenies['J'] = { 0,3 };

	
	for (auto i : adjacenies)
	{
		revAdjacencies[i.second] = i.first;
	}


	for (int y = 0; y < grid.size(); y++)
	{
		for (int x = 0; x < grid[y].size(); x++)
		{
			if (grid[y][x] == '.')
			{
				unknowns.push({ x,y });
			}
			else if (grid[y][x] != '#')
			{
				numSymbols++;
			}
		}
	}

	
	while (true)
	{
		queue<vector<int>> newUnknowns;
		int oldSize = unknowns.size();
		while (unknowns.size() > 0)
		{
			vector<int> pos = unknowns.front();
			unknowns.pop();
			vector<int> adj = countAdjacencies(grid, pos, adjacenies);
			if (adj.size() == 2)
			{
				grid[pos[1]][pos[0]] = revAdjacencies[adj];
				numSymbols++;
			}
			else
			{
				newUnknowns.push(pos);
			}
		}
		int newSize = newUnknowns.size();
		unknowns = newUnknowns;
		if (oldSize == newSize)
		{
			break;
		}		
	}

	print(grid);
	cout << sumCosts(grid, costs) << endl;

	int t = 0;
	while (true)
	{
		queue<vector<int>> newUnknowns;
		int oldSize = unknowns.size();
		while (unknowns.size() > 0)
		{
			vector<int> pos = unknowns.front();
			unknowns.pop();
			vector<int> adj = countAdjacencies(grid, pos, adjacenies,true);
			if (adj.size() == 2)
			{
				grid[pos[1]][pos[0]] = revAdjacencies[adj];
				numSymbols++;
			}
			else
			{
				newUnknowns.push(pos);
			}
		}
		int newSize = newUnknowns.size();
		unknowns = newUnknowns;
		if (oldSize == newSize)
		{
			break;
		}
	}

	cout << endl;
	print(grid);
	cout << sumCosts(grid, costs) << endl;
}