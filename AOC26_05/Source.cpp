#include "Elves.h"
using namespace std;
#include <set>
#include <queue>

vector<vector<int>> moves = { {0,-1},{1,0},{0,1},{-1,0} };
const int numInstr = 6;

string val(string orig, int next)
{
	if (orig.size() == 4)
	{
		return orig;
	}
	if (orig == "0")
	{
		orig = "";
	}
	string newStr = orig + to_string(next);
	return newStr;
}

string multiply(string orig, int multiplier)
{
	string newStr = to_string(stoi(orig) * multiplier);
	if (newStr.size() > 4)
	{
		return orig;
	}
	return newStr;
}

string divide(string orig, int divisor)
{
	string newStr = to_string(stoi(orig) / divisor);
	if (newStr.size() > 4)
	{
		return orig;
	}
	return newStr;
}

string replace(string orig, int first, int second)
{
	string newStr;
	char firstC = to_string(first)[0];
	char secondC = to_string(second)[0];
	for (int i = 0; i < orig.size(); i++)
	{
		if (orig[i] == firstC)
		{
			newStr += secondC;
		}
		else
		{
			newStr += orig[i];
		}
	}
	return newStr;
}

string oct(string orig)
{
	int input = stoi(orig);
	int power = log(input) / log(8);
	string newStr;
	for (int i = 0; i <= power; i++)
	{
		int powEight = pow(8,power - i);
		int factor = input / powEight;
		input = input % powEight;
		newStr += to_string(factor);
	}
	if (newStr == "")
	{
		newStr = "0";
	}
	if (newStr.size() > 4)
	{
		return orig;
	}
	return newStr;
}

string backspace(string orig)
{
	string newStr = orig.substr(0, orig.size() - 1);
	if (newStr == "")
	{
		newStr = "0";
	}
	return newStr;
}

string pushButton(string orig, vector<char> instrs)
{
	char instr = instrs[0];
	if (instr == 'v')
	{
		return val(orig, instrs[1] - '0');
	}
	else if (instr == 'm')
	{
		return multiply(orig, instrs[1] - '0');
	}
	else if (instr == 'd')
	{
		return divide(orig, instrs[1] - '0');
	}
	else if (instr == 'r')
	{
		return replace(orig, instrs[1] - '0', instrs[2] - '0');
	}
	else if (instr == 'o')
	{
		return oct(orig);
	}
	else if (instr == 'b')
	{
		return backspace(orig);
	}
}

bool checkString(set<string>& values, string value)
{
	if (!values.contains(value));
	{
		values.insert(value);
		return true;
	}
	return false;
}

void cycleOps(set<string>& values, string orig, int depth, int maxDepth, vector<int> value, vector<int> multiplier, vector<int> divisor, vector<int> toFirst, vector<int> toSecond)
{
	if (depth >= maxDepth)
	{
		return;
	}
	string newStr;
	for (auto i : value)
	{
		newStr = val(orig, i);
		//cout << "1: " << newStr << "  " << depth << endl;
		if (checkString(values, newStr)) cycleOps(values, newStr, depth + 1, maxDepth, value, multiplier, divisor, toFirst, toSecond);
	}
	for (auto i : multiplier)
	{
		newStr = multiply(orig, i);
		//cout << "2: " << newStr << "  " << depth << endl;
		if (checkString(values, newStr)) cycleOps(values, newStr, depth + 1, maxDepth, value, multiplier, divisor, toFirst, toSecond);
	}
	for (auto i : divisor)
	{
		newStr = divide(orig, i);
		//cout << "3: " << newStr << "  " << depth << endl;
		if (checkString(values, newStr)) cycleOps(values, newStr, depth + 1, maxDepth, value, multiplier, divisor, toFirst, toSecond);
	}
	for (int i = 0; i < toFirst.size(); i++)
	{
		newStr = replace(orig, toFirst[i], toSecond[i]);
		//cout << "4: " << newStr << "  " << depth << endl;
		if (checkString(values, newStr)) cycleOps(values, newStr, depth + 1, maxDepth, value, multiplier, divisor, toFirst, toSecond);
	}
	newStr = oct(orig);
	//cout << "5: " << newStr << "  " << depth << endl;
	if (checkString(values, newStr)) cycleOps(values, newStr, depth+1, maxDepth, value, multiplier, divisor, toFirst, toSecond);
	newStr = backspace(orig);
	//cout << "6: " << newStr << "  " << depth << endl;
	if (checkString(values, newStr)) cycleOps(values, newStr, depth+1, maxDepth, value, multiplier, divisor, toFirst, toSecond);
}

void cycleOps(set<string>& values, vector<vector<char>> instrs)
{
	queue<string> display;
	display.push("0");
	while (!display.empty())
	{
		string orig = display.front();
		display.pop();

		for (auto instr : instrs)
		{
			string newStr = pushButton(orig, instr);
			//cout << newStr << endl;
			int size1 = values.size();
			values.insert(newStr);
			int size2 = values.size();
			if(size1!=size2)
			{ 
				display.push(newStr);
			}
		}
	}
}

int sumSet(set<string> values)
{
	int total = 0;
	for (auto i : values)
	{
		total += stoi(i);
	}
	return total;
}

void print(set<string> values)
{
	for (auto i : values)
	{
		cout << i << endl;
	}
}

int main() {
	vector<string> lines = readFile("aoc.txt");
	vector<string> instr = splitString(lines[0], ']');
	vector<int> value, multiplier, divisor, toFirst, toSecond;
	string startString = "0";
	vector<vector<char>> instrs;
	instrs.push_back({'o'});
	instrs.push_back({ 'b' });

	for (auto i : instr)
	{
		string q = i.substr(i.find('[') + 1);
		//cout << q << endl;
		if (q.size() == 1)
		{
			vector<char> c = { 'v', q[0]};
			instrs.push_back(c);
			value.push_back(stoi(q));
		}
		else if (q.find('*') != string::npos)
		{
			vector<char> c = { 'm', q[1] };
			instrs.push_back(c);
			multiplier.push_back(stoi(q.substr(1)));
		}
		else if (q.find('/') != string::npos)
		{
			vector<char> c = { 'd', q[1] };
			instrs.push_back(c);
			divisor.push_back(stoi(q.substr(1)));
		}
		else if (q.find('>') != string::npos)
		{
			vector<char> c = { 'r', q[0], q[3]};
			instrs.push_back(c);
			toFirst.push_back(q[0]-'0');
			toSecond.push_back(q[3]-'0');
		}
	}
	{
		int maxDepth = 3;
		set<string> values;
		cycleOps(values, startString, 0, maxDepth, value, multiplier, divisor, toFirst, toSecond);
		cout << sumSet(values) << endl;
		//print(values);
	}
	
	{
		set<string> values;
		cycleOps(values, instrs);
		cout << sumSet(values) << endl;
	}
}