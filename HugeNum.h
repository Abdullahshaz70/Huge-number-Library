#pragma once
#include<vector>
#include<string>
#include<fstream>
#include<iostream>
using namespace std;
class HugeNum
{

	vector <int> I;
	bool isNeg;

	friend ostream& operator<<(ostream&, const HugeNum&);
public:

	void trim();
	HugeNum(int size);
	HugeNum(int size, int val);
	HugeNum(ifstream& rdr);
	void print()const;

	HugeNum AddByQuantity(const HugeNum&);
	HugeNum SubByQuantity(const HugeNum&);

	bool LessByQuantity(const HugeNum&)const;
	bool GreaterByQuantity(const HugeNum&)const;
	bool EqualByQuantity(const HugeNum&)const;

	int& operator[](int index);
	int operator[](int index)const;

};

