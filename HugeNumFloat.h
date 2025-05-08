#pragma once
#include"HugeNum.h"

class HugeNumFloat
{

	HugeNum numerator;
	HugeNum denominator;
	bool isNeg;
	int decimalPlaces;

	
	friend ostream& operator<<(ostream& h, const HugeNumFloat& B);
	friend istream& operator>>(istream& h, HugeNumFloat& B);

	bool LessByQuantity(const HugeNumFloat& B)const {

		/*if (numerator.I.size() != B.numerator.I.size())
			return numerator.I.size() < B.numerator.I.size();

		for (int i = B.numerator.I.size() - 1; i >= 0; i--) {
			if (numerator.I[i] != B.numerator.I[i])
				return numerator.I[i] < B.numerator.I[i];
		}

		return false;*/

		if (isNeg != B.isNeg) 
			return isNeg; 


		int thisIntLength = numerator.I.size() - decimalPlaces;
		int BIntLength = B.numerator.I.size() - B.decimalPlaces;

		int thisFracLength = decimalPlaces;
		int BFracLength = B.decimalPlaces;

		
		if (thisIntLength != BIntLength) 
			return (thisIntLength < BIntLength) ^ isNeg;  

	
		for (int i = numerator.I.size() - 1; i >= decimalPlaces; i--) {
			if (numerator.getElement(i) != B.numerator.getElement(i)) 
				return (numerator.getElement(i) < B.numerator.getElement(i)) ^ isNeg;
			
		}

		
		if (thisFracLength != BFracLength) 
			return (thisFracLength < BFracLength) ^ isNeg;
		

	
		for (int i = decimalPlaces - 1; i >= 0; i--) {
			if (numerator.getElement(i) != B.numerator.getElement(i)) 
				return (numerator.getElement(i) < B.numerator.getElement(i)) ^ isNeg;
			
		}

		return false;
	}
	bool GreaterByQuantity(const HugeNumFloat& B)const {
		return !EqualByQuantity(B) and !LessByQuantity(B);
	}
	bool EqualByQuantity(const HugeNumFloat& B)const {
		return !LessByQuantity(B) and !B.LessByQuantity(*this);
	}
				

public:	
	HugeNumFloat();
	HugeNumFloat(ifstream& rdr);
	HugeNumFloat(int size);
	HugeNumFloat(int size , int val);
	HugeNumFloat(const HugeNumFloat& );

	HugeNumFloat operator+(const HugeNumFloat&)const;
	HugeNumFloat operator-(const HugeNumFloat&)const;
	HugeNumFloat operator*(const HugeNumFloat& B);
	HugeNumFloat operator/(const HugeNumFloat& B);
	
	HugeNumFloat& operator=(const HugeNumFloat&);

	bool operator==(const HugeNumFloat& B) const;
	bool operator!=(const HugeNumFloat& B) const;
	bool operator<(const HugeNumFloat& B) const;
	bool operator>(const HugeNumFloat& B) const;
	bool operator<=(const HugeNumFloat& B) const;
	bool operator>=(const HugeNumFloat& B) const;

};

