#include "Elves.h"
using namespace std;
#include <set>
#include <numeric>
#include <algorithm>

vector<vector<int>> moves = { {0,-1},{1,0},{0,1},{-1,0} };

bool shiftRanges(int64_t& a, int64_t& b, int64_t q, char s, bool reverse = false)
{
	//cout << a << "," << b << "," << q << "," << s << "," << reverse << endl;
	if (!reverse)
	{
		if (s == '<')
		{
			if (b < q)
				return false;
			if (a < q)
				a = q;
		}
		else if (s == '>')
		{
			if (a > q)
				return false;
			if ( q < b)
				b = q;
		}
	}
	else
	{
		if (s == '<')
		{
			if (a>q)
				return false;
			if (b >= q)
				b = q - 1;
		}
		else if (s == '>')
		{
			if (b < q)
				return false;
			if (a<=q)
				a = q + 1;
		}
	}
	//cout << a << "," << b << "," << q << "," << s << endl;
	return true;
}

void mergeRanges(std::vector<int64_t>& starts, std::vector<int64_t>& ends)
{
	vector<int> indices(starts.size());
	for (int i = 0; i < starts.size(); i++)
	{
		indices[i] = i;
	}
	std::sort(indices.begin(), indices.end(), [&](int a, int b) { return starts[a] < starts[b]; });

	std::vector<int64_t> mergedStarts;
	std::vector<int64_t> mergedEnds;

	for (int i : indices)
	{
		if (!mergedStarts.empty() && starts[i] <= mergedEnds.back() + 1)
		{
			mergedEnds.back() = std::max(mergedEnds.back(), ends[i]);
		}
		else
		{
			mergedStarts.push_back(starts[i]);
			mergedEnds.push_back(ends[i]);
		}
	}

	starts = mergedStarts;
	ends = mergedEnds;
}

int main() {
	vector<string> lines = readFile("aoc.txt");
	int64_t acc = 2026;
	for (auto i : lines)
	{
		vector<string> instr = splitString(i, ' ');
		int q = instr.size();
		//size = 5 or 9
		if (q == 9)
		{
			char symbol = instr[7][0];
			int64_t val = stoll(instr[8]);
			if (!((symbol == '>' && acc>val) || (symbol == '<' && acc<val)))
			{
				continue;
			}
		}
		char symbol = instr[3][0];
		if (symbol == '+')
		{
			acc += stoll(instr[4]);
		}
		else
		{
			acc = stoll(instr[2]) - acc;
		}
	}
	cout << acc << endl;

	vector<int64_t> starts, ends;
	starts.push_back(2026);
	ends.push_back(2026);
	for (auto i = lines.rbegin(); i != lines.rend(); i++)
	{
		vector<string> instr = splitString(*i, ' ');
		bool negate = (instr[3][0] == '-');
		int64_t value = negate ? stoll(instr[2]) : stoll(instr[4]);
		bool check = false;
		char symbol2;
		int64_t comparison;
		if (instr.size() == 9)
		{
			check = true;
			symbol2 = instr[7][0];
			comparison = stoll(instr[8]);
		}

		vector<int64_t> newStarts, newEnds;
		for (int i = 0; i < starts.size(); i++)
		{
			int64_t oldStart = starts[i];
			int64_t oldEnd = ends[i];
			int64_t newStart = negate ? value - oldStart : oldStart - value;
			int64_t newEnd = negate ? value - oldEnd : oldEnd - value;
			if (newEnd < newStart)
			{
				int64_t temp = newStart;
				newStart = newEnd;
				newEnd = temp;
			}

			if (!check)
			{
				newStarts.push_back(newStart);
				newEnds.push_back(newEnd);
			}
			else
			{
				bool keepOld = shiftRanges(oldStart, oldEnd, comparison, symbol2);
				bool keepNew = shiftRanges(newStart, newEnd, comparison, symbol2, true);;

				if (keepOld)
				{
					newStarts.push_back(oldStart);
					newEnds.push_back(oldEnd);
				}
				if (keepNew)
				{
					newStarts.push_back(newStart);
					newEnds.push_back(newEnd);
				}
				
			}
		}

		starts = newStarts;
		ends = newEnds;
		mergeRanges(starts, ends);
	}
	int64_t total = 0;
	for (int i = 0; i < starts.size(); i++)
	{
		total += (ends[i] - starts[i] + 1);
		//cout << starts[i] << ":" << ends[i] << endl;
	}
	cout << total << endl;
	
}