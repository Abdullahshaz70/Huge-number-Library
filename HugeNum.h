#pragma once
#include<vector>
#include<string>
#include<fstream>
#include<iostream>
#include<sstream>
using namespace std;
class HugeNum
{

	vector <int> I;
	bool isNeg;

	friend class HugeNumFloat;
	friend ostream& operator<<(ostream&, const HugeNum&);
	friend istream& operator>>(istream&,  HugeNum&);

	void print()const;

	HugeNum AddByQuantity(const HugeNum&)const;
	HugeNum SubByQuantity(const HugeNum&)const;

	bool LessByQuantity(const HugeNum&)const;
	bool GreaterByQuantity(const HugeNum&)const;
	bool EqualByQuantity(const HugeNum&)const;

	int& operator[](int index);
	int operator[](int index)const;

	bool isOdd(const HugeNum& num);
	void divideByTwo(HugeNum& num);
	
	
public:

	void trim();
	int getElement(int i)const  {
		return I[i];
	}

	int Size() const {
		return I.size();
	}


	HugeNum();
	HugeNum(const HugeNum& B);
	HugeNum(int size);
	HugeNum(int size, int val);
	HugeNum(ifstream& rdr);

	HugeNum operator+(const HugeNum&)const;
	HugeNum operator-(const HugeNum&)const;
	HugeNum operator*(const HugeNum& B);
	HugeNum operator/(const HugeNum& B);
	HugeNum operator%(const HugeNum& B);

	HugeNum& operator=(const HugeNum&);

	bool operator==(const HugeNum& B) const;
	bool operator!=(const HugeNum& B) const;
	bool operator<(const HugeNum& B) const;
	bool operator>(const HugeNum& B) const;
	bool operator<=(const HugeNum& B) const;
	bool operator>=(const HugeNum& B) const;

	HugeNum& operator++();     
	HugeNum operator++(int);   
	HugeNum& operator--();    
	HugeNum operator--(int);

	HugeNum& operator+=(const HugeNum& B);
	HugeNum& operator-=(const HugeNum& B);
	HugeNum& operator*=(const HugeNum& B);
	HugeNum& operator/=(const HugeNum& B);
	HugeNum& operator%=(const HugeNum& B);

	HugeNum operator-() const;




};

