#include "Elves.h"
using namespace std;
#include <map>
#include <queue>
#include <set>

vector<vector<int>> moves = { {0,-1},{1,0},{0,1},{-1,0} };

int getMaxDistance(const vector<vector<int>>& positions, const map<vector<int>, int>& distances, int yOffset)
{
	int maxStartDist = 0;

	vector<int> offsetPos = { positions[0][0], positions[0][1] + yOffset };
	for (int i = 0; i < positions.size(); i++)
	{
		offsetPos = { positions[i][0], positions[i][1] + yOffset };
		auto dist = distances.find(offsetPos);
		maxStartDist = max(maxStartDist, dist->second);
	}
	return maxStartDist;
}

int findPath(const vector<string>& grid, const map<vector<int>,int>& distances, int yOffset)
{
	vector<vector<int>> positions;
	for (int y = 0; y < grid.size(); y++)
	{
		for (int x = 0; x < grid[y].size(); x++)
		{
			if (grid[y][x] == '@')
			{
				positions.push_back({ x,y });
			}
		}
	}
	int maxStartDist = getMaxDistance(positions, distances, yOffset);
	map<vector<vector<int>>, int> newDistances;
	newDistances[positions] = 0;
	vector<int> p;
	p.push_back(maxStartDist);
	vector<int> q;
	q.push_back(0);
	vector<vector<vector<int>>> status;
	status.push_back(positions);
	while (!status.empty())
	{
		int minIndex = 0;
		int minVal = p[0];
		for (int i = 1; i < p.size(); i++)
		{
			if (p[i] < minVal)
			{
				minIndex = i;
				minVal = p[i];
			}
		}
		vector<vector<int>> pos = status[minIndex];
		status.erase(status.begin() + minIndex);
		int f = p[minIndex];
		p.erase(p.begin()+ minIndex);
		int g = q[minIndex];
		q.erase(q.begin()+ minIndex);

		if (f == g)
		{
			return g;
		}
		if (g > newDistances[pos])
		{
			continue;
		}
		for (auto i : moves)
		{
			vector<vector<int>> next;
			for (auto j : pos)
			{
				vector<int> nextPos = j + i;
				char q = grid[nextPos[1]][nextPos[0]];
				if (q == '#')
					next.push_back(j);
				else
					next.push_back(nextPos);
			}

			if (!newDistances.contains(next) || newDistances[next] > g + 1)
			{
				newDistances[next] = g + 1;

				int h = getMaxDistance(next, distances, yOffset);

				status.push_back(next);
				p.push_back(g + 1 + h);
				q.push_back(g + 1);
			}
		}
	}
}

int main() {
	vector<string> grid = readFile("aoc.txt");

	queue<vector<int>> positions;
	map<vector<int>, int> distances;
	for (int y = 0; y < grid.size(); y++)
	{
		for (int x = 0; x < grid[y].size(); x++)
		{
			if (grid[y][x] == 'S')
			{
				distances[{x, y}] = 0;
				positions.push({ x,y });
			}
		}
	}

	while (!positions.empty())
	{
		vector<int> pos = positions.front();
		positions.pop();
		for (auto i : moves)
		{
			vector<int> newPos = pos + i;
			char q = grid[newPos[1]][newPos[0]];
			if (q != '#' && !distances.contains(newPos))
			{
				positions.push(newPos);
				distances[newPos] = distances[pos] + 1;
			}
		}
	}

	int64_t total = 1;
	int64_t temp = 0;
	for (int y = 0; y < grid.size(); y++)
	{
		if (grid[y].size() == 0)
		{
			total *= temp;
			temp = 0;
		}
		for (int x = 0; x < grid[y].size(); x++)
		{
			if (grid[y][x] == '@')
			{
				temp+=distances[{x, y}];
			}
		}
	}
	total *= temp;
	cout << total << endl;


	int total2 = 1;
	vector<string> subGrid, resetGrid;
	int yStart = 0;
	for (int y = 0; y < grid.size(); y++)
	{
		if (grid[y].size() == 0)
		{
			int temp = findPath(subGrid, distances, yStart);
			cout << temp << endl;
			total2 *= temp;
			subGrid = resetGrid;
			yStart = y + 1;
		}
		else
		{
			subGrid.push_back(grid[y]);
		}
	}
	int minDist = findPath(subGrid, distances,yStart);
	cout << minDist << endl;
	total2 *= minDist;

	cout << total2 << endl;
}