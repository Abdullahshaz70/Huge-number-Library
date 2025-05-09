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


		if (isNeg != B.isNeg) 
			return isNeg; 
		if (numerator.Size() == 0 or B.numerator.Size() == 0)
			return true;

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


	HugeNum GCD(const HugeNum& A, const HugeNum& B) {
		HugeNum a = A.Abs();
		HugeNum b = B.Abs();

		if ((a.Size() == 1 and a.getElement(0) == 0) and  (b.Size() == 1 and b.getElement(0) == 0))
			return HugeNum(0); 

		if (a.Size() == 1 and  a.getElement(0) == 0) 
			return b;
		
		if (b.Size() == 1 and b.getElement(0) == 0) 
			return a;
		

		while (!(b.Size() == 1 and b.getElement(0) == 0) and b.Size()!=0) {
			HugeNum temp = b;
			b = a % b;
			a = temp;
		}

		return a;
	}
	HugeNum LCM(HugeNum& A, HugeNum& B) {
		HugeNum gcd = GCD(A, B);
		HugeNum absProduct = A * B;

		if (gcd.Size() == 1 and gcd.getElement(0) == 0) {
			return HugeNum(0);
		}

		return absProduct / gcd;
	}

public:	
	HugeNumFloat();
	HugeNumFloat(ifstream& rdr);
	HugeNumFloat(int size);
	HugeNumFloat(int size , int val);
	HugeNumFloat(const HugeNumFloat& );

	HugeNumFloat operator+(HugeNumFloat&);
	HugeNumFloat& operator+=(HugeNumFloat& B);

	HugeNumFloat& operator++();
	HugeNumFloat operator++(int);

	HugeNumFloat& operator--();
	HugeNumFloat operator--(int);

	HugeNumFloat operator-(HugeNumFloat&);
	HugeNumFloat& operator-=(HugeNumFloat& B);
	
	HugeNumFloat operator*(HugeNumFloat& B);
	HugeNumFloat operator*=(HugeNumFloat& B);
	
	HugeNumFloat operator/(HugeNumFloat& B);
	HugeNumFloat operator/=(HugeNumFloat& B);
	

	HugeNumFloat& operator=(const HugeNumFloat&);

	bool operator==(const HugeNumFloat& B) const;
	bool operator!=(const HugeNumFloat& B) const;
	bool operator<(const HugeNumFloat& B) const;
	bool operator>(const HugeNumFloat& B) const;
	bool operator<=(const HugeNumFloat& B) const;
	bool operator>=(const HugeNumFloat& B) const;

};

