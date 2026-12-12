#include "Elves.h"
using namespace std;
#include <map>
#include <queue>

vector<vector<int>> moves = { {0,-1},{1,0},{0,1},{-1,0} };

vector<int64_t> getDistances(const vector<string>& grid, int startPosition, const vector<vector<int>>& edgePositions)
{
	map<vector<int>, int64_t> distances;
	queue<vector<int>> positions;
	int ySize = grid.size();
	int xSize = grid[0].size();
	vector<int> startPos = edgePositions[startPosition];
	distances[startPos] = 0;
	positions.push(startPos);
	while (!positions.empty())
	{
		vector<int> pos = positions.front();
		positions.pop();
		for (int i = 0; i < moves.size(); i++)
		{
			vector<int> move = moves[i];
			vector<int> newPos = pos + move;
			int newX = newPos[0];
			int newY = newPos[1];
			if (newX >= 0 && newX < xSize && newY >= 0 && newY < ySize)
			{
				char q = grid[newY][newX];
				if (q != '#')
				{
					int64_t newDist = distances[pos] + 1;
					if (!distances.contains(newPos) || newDist < distances[newPos])
					{
						distances[newPos] = newDist;
						positions.push(newPos);
					}
				}
			}
		}
	}
	vector<int64_t> doorDistances;
	for (auto i : edgePositions)
	{
		if (i == startPos)
		{
			doorDistances.push_back(0);
		}
		else if (distances.contains(i))
		{
			doorDistances.push_back(distances[i]);
		}
		else
		{
			doorDistances.push_back(LLONG_MAX);
		}
	}
	return doorDistances;
}

vector<int64_t> getDistances(const vector<string>& grid, int startPosition, const vector<vector<int>>& edgePositions, const map<char, vector<vector<int64_t>>>& lowerDistances)
{
	map<vector<int>, int64_t> distances;
	queue<vector<int>> positions;
	int ySize = grid.size();
	int xSize = grid[0].size();
	vector<int> startPos = edgePositions[startPosition];
	startPos.push_back(startPosition);
	distances[startPos] = 0;
	positions.push(startPos);
	while (!positions.empty())
	{
		vector<int> pos = positions.front();
		positions.pop();
		for (int i = 0; i < moves.size(); i++)
		{
			vector<int> move = moves[i];
			vector<int> newPos = pos + move;
			int newX = newPos[0];
			int newY = newPos[1];
			char p = grid[pos[1]][pos[0]];
			if (newX >= 0 && newX < xSize && newY >= 0 && newY < ySize)
			{
				char q = grid[newY][newX];
				if (q != '#')
				{
					int64_t toMove = 1;
					if (lowerDistances.contains(p))
					{
						int nextMove = pos[2];
						if (nextMove != i)
						{
							int64_t t = lowerDistances.at(p)[nextMove][i];
							if (t < LLONG_MAX)
							{
								//cout << p << "," << q << "," << nextMove << "," << i << endl;
								//cout << t << endl;
								toMove += t;
								int64_t newDist = distances[pos] + toMove;
								newPos[2] = ((i + 2) % 4);
								if (!distances.contains(newPos) || newDist < distances[newPos])
								{						
									distances[newPos] = newDist;
									positions.push(newPos);
								}

							}
						}
					}
				}
			}
		}
	}
	vector<int64_t> doorDistances(4, LLONG_MAX);
	for (auto i : distances)
	{
		vector<int> pos;
		pos.push_back(i.first[0]);
		pos.push_back(i.first[1]);
		auto q = find(edgePositions.begin(), edgePositions.end(), pos);
		if (q!=edgePositions.end())
		{	
			int index = q - edgePositions.begin();
			if (index == startPosition)
			{
				doorDistances[index] = 0;
			}
			else
			{
				char p = grid[pos[1]][pos[0]];
				int dir = i.first[2];
				int64_t t = lowerDistances.at(p)[dir][index] + i.second;
				doorDistances[index] = t;
			}
		}
	}
	return doorDistances;
}




int main() {
	vector<string> lines = readFile("aoc.txt");
	map<char, vector<string>> recurse, mundane;
	map<int,map<char, vector<vector<int64_t>>>> distancesAcrossDepth;
	int maxDepth = 9;
	char startVal = 'T';
	char temp;
	bool doMundane = false;
	vector<string> readMap, emptyMap;

	for (auto i : lines)
	{
		if (i.find("Room") != string::npos)
		{
			temp = i[6];
		}
		else if (i.length() == 0)
		{
			if (readMap.size() != 0)
			{
				doMundane ? mundane[temp] = readMap : recurse[temp] = readMap;
				readMap = emptyMap;
				doMundane = !doMundane;
			}
		}
		else
		{
			readMap.push_back(i);
		}
	}
	mundane[temp] = readMap;
	int currentDepth = 0;
	for (auto i : mundane)
	{
		int ySize = i.second.size();
		int xSize = i.second[0].size();
		vector<vector<int>> edgePositions = { {xSize / 2,0},{xSize - 1,ySize / 2},{xSize / 2,ySize - 1},{0 ,ySize / 2} };
		vector<vector<int64_t>> pathSizes;
		for (int j = 0; j < edgePositions.size(); j++)
		{
			vector<int64_t> doorDistances = getDistances(i.second, j, edgePositions);
			pathSizes.push_back(doorDistances);
		}
		distancesAcrossDepth[currentDepth][i.first] = pathSizes;
	}
	currentDepth++;

	for (currentDepth; currentDepth <= maxDepth; currentDepth++)
	{
		cout << currentDepth << endl;
		for (auto i : recurse)
		{
			int ySize = i.second.size();
			int xSize = i.second[0].size();
			vector<vector<int>> edgePositions = { {xSize / 2,0},{xSize - 1,ySize / 2},{xSize / 2,ySize - 1},{0 ,ySize / 2} };
			vector<vector<int64_t>> pathSizes;
			for (int j = 0; j < edgePositions.size(); j++)
			{
				vector<int64_t> doorDistances = getDistances(i.second, j, edgePositions, distancesAcrossDepth[currentDepth-1]);
				pathSizes.push_back(doorDistances);
			}
			distancesAcrossDepth[currentDepth][i.first] = pathSizes;
		}
		cout << distancesAcrossDepth[currentDepth][startVal][3][1] << endl;
	}

	cout << distancesAcrossDepth[maxDepth][startVal][3][1] << endl;
}