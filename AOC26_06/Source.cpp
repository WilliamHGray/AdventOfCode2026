#include "Elves.h"
using namespace std;
#include <map>
#include <set>
#include <queue>

vector<vector<int>> moves = { {0,-1},{1,0},{0,1},{-1,0} };

map<int, set<int>> removeNodes(set<int> removed, map<int, set<int>> nodes)
{
	map<int, set<int>> newNodes;
	for (auto j : nodes)
	{
		int nodeName = j.first;
		if (!removed.contains(nodeName))
		{
			set<int> links;
			for (auto k : j.second)
			{
				if (!removed.contains(k))
				{
					links.insert(k);
				}
			}
			newNodes[nodeName] = links;
		}
	}
	return newNodes;
}

map<int, int> getDistances(int nodeName, map<int, set<int>> nodes)
{
	queue<int> values;
	map<int,int> distances;
	values.push(nodeName);
	distances[nodeName] = 0;
	while (!values.empty())
	{
		int nextNode = values.front();
		values.pop();
		set<int> next = nodes[nextNode];
		for (auto i : next)
		{
			if (!distances.contains(i))
			{
				distances[i] = distances[nextNode] + 1;
				values.push(i);
			}
		}		
	}
	return distances;
}

void print(map<int, set<int>> vals)
{
	for (auto i : vals)
	{
		cout << i.first << "--";
		for (auto j : i.second)
		{
			cout << j << ",";
		}
		cout << endl;
	}
}

void print(vector<vector<int>> grid)
{
	for (int i = 0; i < grid.size(); i++)
	{
		for (int j = 0; j < grid[i].size(); j++)
		{
			cout << grid[i][j] << " ";
		}
		cout << endl;
	}
}

int absDist(vector<int> first, vector<int> second)
{
	int total = 0;
	for (int i = 0; i < first.size(); i++)
	{
		total += abs(first[i] - second[i]);
	}
	return total;
}

vector<int> getValids(int reqDist, map<int, int> distances)
{
	vector<int> valids;
	for (auto i : distances)
	{
		if (i.second == reqDist)
		{
			valids.push_back(i.first);
		}
	}
	return valids;
}

vector<vector<int>> rotate(vector<vector<int>> grid)
{
	vector<vector<int>> newGrid;
	newGrid.resize(grid[0].size(), vector<int>(grid.size()));
	int x = grid[0].size();
	int y = grid.size();
	for (int i = 0; i < y; i++)
	{
		for (int j = 0; j < x; j++)
		{
			newGrid[j][y-1-i] = grid[i][j];
		}
	}
	return newGrid;
}

vector<vector<int>> mirror(vector<vector<int>> grid)
{
	vector<vector<int>> newGrid;
	newGrid.resize(grid[0].size(), vector<int>(grid.size()));
	for (int i = 0; i < grid.size(); i++)
	{
		for (int j = 0; j < grid[i].size(); j++)
		{
			newGrid[j][i] = grid[i][j];
		}
	}
	return newGrid;
}



void getNums(vector<int>& x, vector<int>& y, vector<vector<int>> grid)
{
	x.resize(3);
	y.resize(3);

	for (int i = 0; i < grid.size(); i++)
	{
		for (int j = 0; j < grid[i].size(); j++)
		{
			if (grid[i][j] == 1)
			{
				x[0] = j;
				y[0] = i;
			}
			else if (grid[i][j] == 2)
			{
				x[1] = j;
				y[1] = i;
			}
			else if (grid[i][j] == 3)
			{
				x[2] = j;
				y[2] = i;
			}
		}
	}
}

bool validGrid(vector<vector<int>> grid)
{
	vector<int> x, y;
	getNums(x, y, grid);
	bool b1 = x[1] < x[0];
	bool b2 = x[0] < x[2];
	bool b3 = y[0] < y[2];
	bool b4 = y[2] < y[1];
	return b1 && b2 && b3 && b4;
}

int main() {
	vector<string> lines = readFile("aoc.txt");
	map<int, set<int>> nodes, nodeCopy;
	for (auto i : lines)
	{
		int node = stoi(i.substr(0, i.find('-')));
		string connections = i.substr(i.find('-') + 1);
		//cout << node << ":" << connections << endl;
		vector<int> connect = splitStringI(connections, ',');
		for (auto j : connect)
		{
			nodes[j].insert(node);
			nodes[node].insert(j);
		}
	}
	nodeCopy = nodes;
	int val = 0;
	while (nodes.size() > 1)
	{
		int t = 0;
		//print(nodes);
		set<int> removed;
		for (auto it : nodes)
		{
			if (it.second.size() < 4)
			{
				//cout << it.first << endl;
				removed.insert(it.first);
			}
		}
		nodes = removeNodes(removed, nodes);
	}
	auto remainder = nodes.begin();
	cout << (*remainder).first << endl;


	nodes = nodeCopy;

	int cornerNode;
	for (auto i : nodes)
	{
		if (i.second.size() == 2)
		{
			cornerNode = i.first;
			break;
		}
	}

	map<int, int> distancesToCorner = getDistances(cornerNode, nodes);
	vector<vector<int>> grid;
	grid.resize(40, vector<int>(40));
	grid[0][0] = cornerNode;
	auto it = nodes[cornerNode].begin();
	grid[0][1] = *it++;
	grid[1][0] = *it;
	for (int distance = 2; distance <= 80; distance++)
	{
		vector<int> nodesToPlace;
		for (auto i : nodes)
		{
			if (distancesToCorner[i.first] == distance)
			{
				nodesToPlace.push_back(i.first);
			}
		}

		if (distance < 40)
		{
			for (auto i : nodesToPlace)
			{
				if (nodes[i].size() == 3)
				{
					int firstNode = grid[distance - 1][0];
					if (nodes[i].find(firstNode) != nodes[i].end())
					{
						grid[distance][0] = i;
					}
					else
					{
						grid[0][distance] = i;
					}
				}
			}
		}

		for (int x = 1; x < distance; x++)
		{
			int y = distance - x;
			if (y > 39 || x > 39)
			{
				continue;
			}
			int firstNode = grid[y][x - 1];
			int secondNode = grid[y - 1][x];
			for (auto j : nodesToPlace)
			{
				bool toBePlaced = (nodes[j].find(firstNode) != nodes[j].end()) && (nodes[j].find(secondNode) != nodes[j].end());
				if (toBePlaced)
				{
					grid[y][x] = j;
					break;
				}
			}
		}
	}
	
	while (!validGrid(grid))
	{
		vector<vector<int>> g1, g2;
		g1 = rotate(grid);
		g2 = mirror(grid);

		if (validGrid(g2))
		{
			grid = g2;
			break;
		}
		grid = g1;
	}
	vector<int> x, y;
	getNums(x, y, grid);
	print(x);
	print(y);
	cout << endl;
	
	int xDiff = 47 - x[0];
	int yDiff = 30 - y[0];

	int xPos, yPos;
	for (int i = 0; i < grid.size(); i++)
	{
		for (int j = 0; j < grid[i].size(); j++)
		{
			if (grid[i][j] == 2026)
			{
				xPos = j + xDiff;
				yPos = i + yDiff;
				break;
			}
		}
	}
	cout << xPos << "," << yPos << endl;
	//print(grid);
}