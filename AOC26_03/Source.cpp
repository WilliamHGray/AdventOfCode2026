#include "Elves.h"
using namespace std;
#include<set>

vector<vector<int>> moves = { {0,-1},{1,0},{0,1},{-1,0} };

int main() {
	vector<string> lines = readFile("aoc.txt");
	int total = 0;
	int total2 = 0;
	set<vector<int>>trees;
	set < set<vector<int>>> squares;
	for (int y = 0; y < lines.size(); y++)
	{
		for (int x = 0; x < lines[y].size(); x++)
		{
			/*if (getEl(lines, {x,y}) == '#')
			{
				for (int k = 1; k < (lines[y].size() - x); k++)
				{
					if(checkPos({ x + k,y },lines) && checkPos({ x,y + k }, lines) && checkPos( { x + k,y + k }, lines))
					total += ((getEl(lines, { x + k,y }) == '#') && (getEl(lines, { x,y + k }) == '#') && (getEl(lines, { x + k,y + k }) == '#'));
				}
			}*/
			if (getEl(lines, { x,y }) == '#')
			{
				trees.insert({x, y});
			}
		}
	}

	for (set<vector<int>>::iterator c1 = trees.begin(); c1 != trees.end(); c1++)
	{
		set<vector<int>>::iterator c2 = c1;
		c2++;
		for (c2; c2 != trees.end(); c2++)
		{
			int x1 = (*c1)[0];
			int x2 = (*c2)[0];
			int y1 = (*c1)[1];
			int y2 = (*c2)[1];
			int xDiff = x2 - x1;
			int yDiff = y2 - y1;
			vector<int> c3 = { x1 - yDiff,y1 + xDiff };
			vector<int> c4 = { x2 - yDiff,y2 + xDiff };
			bool square = trees.contains(c3) && trees.contains(c4);
			set<vector<int>> thisSquare = { *c1,*c2,c3,c4 };
			if (square && !squares.contains(thisSquare))
			{
				squares.insert(thisSquare);
				total2 += 1;
				total += (yDiff == 0);
			}
			
		}
	}
	cout << total << endl;
	cout << total2 << endl;
}