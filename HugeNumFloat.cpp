#include "HugeNumFloat.h"
using namespace std;
HugeNumFloat::HugeNumFloat() {
	numerator = 0;
	denominator = 1;
	isNeg = false;
	decimalPlaces = -1;
}
HugeNumFloat::HugeNumFloat(int size) {
	numerator = HugeNum(size);
	denominator = 1;
	isNeg = false;
	decimalPlaces = -1;
}
HugeNumFloat::HugeNumFloat(int size, int val) {
	numerator = HugeNum(size , val);
	denominator = 1;
	isNeg = false;
	decimalPlaces = -1;
}
HugeNumFloat::HugeNumFloat(ifstream& rdr) {

	isNeg = false;

	string line;
	rdr >> line;

	int startIndex = 0;

	if (line[0] == '-') {
		isNeg = true;
		startIndex = 1;
		numerator.I.resize(line.size() - 1);
	}
	else
		numerator.I.resize(line.size());

	decimalPlaces = line.find('.');

	if (decimalPlaces != string::npos) {
		line.erase(decimalPlaces, 1);
		if(isNeg)
			decimalPlaces = decimalPlaces - 1;
		numerator.I.resize(numerator.I.size()-1 );
	}
	

	for (int i = 0  ; i < numerator.I.size(); i++)
		numerator.I[numerator.I.size() - 1 - i] = line[i + startIndex] - '0';


	denominator.I.push_back(1);

	for(int i = 0 ; i < numerator.I.size()-decimalPlaces ; i++)
		denominator.I.insert(denominator.I.begin() , i , 0 );

}

ostream& operator<<(ostream& h, const HugeNumFloat& A) {
	
	if (A.numerator.Size() == 0) {
		cout << "0";
		return h;
	}


	if (A.isNeg and !(A.numerator.Size() == 1 and A.numerator.getElement(0) == 0)) 
		h << "-";
	
	/*for(int i = 0 ; i < A.decimalPlaces ; i++)
			h << A.numerator.getElement(A.numerator.Size() - i-1 );*/

	for (int i = 0; i < A.numerator.Size(); i++)
		h << A.numerator.getElement(A.numerator.Size() - i - 1); 

	cout << "/";
	/*if (A.decimalPlaces > 0 and A.numerator.Size()>1)
		cout << ".";*/

	/*for (int i = A.decimalPlaces  ; i < A.numerator.Size(); i++)
		h << A.numerator.getElement(A.numerator.Size()  -  i - 1);*/


	for (int i = 0; i < A.denominator.Size(); i++)
		h << A.denominator.getElement(A.denominator.Size() - i - 1);


	return h;
}


HugeNumFloat::HugeNumFloat(const HugeNumFloat& B) {
	*this = B;
}

istream& operator>>(istream& h, HugeNumFloat& B) {
	B.isNeg = false;
	B.decimalPlaces = 0;
	string line;
	h >> line;

	int startIndex = 0;

	if (line[0] == '-') {
		B.isNeg = true;
		startIndex = 1;
	}

	int decimalIndex = line.find('.') ;
	bool hasDecimal = (decimalIndex != string::npos);

	if (hasDecimal) {
		B.decimalPlaces = line.length() - decimalIndex - 1;
		line.erase(decimalIndex, 1);  
	}

	B.numerator.resize(line.length() - startIndex);

	for (int i = 0; i < B.numerator.Size(); i++) {
		B.numerator.setElement(B.numerator.Size() - 1 - i, line[i + startIndex] - '0');
	}

	B.denominator = HugeNum(1, 1);

	if (B.decimalPlaces > 0) {
		HugeNum ten;
		ten.pushDigit(0);
		ten.resize(2, 1);
		for (int i = 0; i < B.decimalPlaces ; i++) {
			B.denominator = B.denominator * ten;
		}
	}

	B.decimalPlaces = decimalIndex ;

	HugeNum gcd = B.GCD(B.numerator, B.denominator);

	B.numerator = B.numerator / gcd;
	B.denominator = B.denominator / gcd;

	return h;
}


HugeNumFloat HugeNumFloat::operator+(HugeNumFloat& B) {
	HugeNum lcmDenom = LCM(this->denominator, B.denominator);
	
	if ((B.denominator.Size() == 1 and B.denominator.getElement(0) == 0) or
		(this->denominator.Size() == 1 and this->denominator.getElement(0) == 0))
		return HugeNumFloat(1, 0);

	HugeNum scaledNum1 = this->numerator * (lcmDenom / this->denominator);
	HugeNum scaledNum2 = B.numerator * (lcmDenom / B.denominator);

	/*cout << "Scaled Numerator 1: " << scaledNum1 << endl;
	cout << "Scaled Numerator 2: " << scaledNum2 << endl;*/

	HugeNum newNumerator = scaledNum1 + scaledNum2;
	//cout << "New Numerator before GCD: " << newNumerator << endl;

	HugeNum gcd = GCD(newNumerator, lcmDenom);
	//cout << "GCD: " << gcd << endl;

	newNumerator = newNumerator / gcd;
	lcmDenom = lcmDenom / gcd;

	HugeNumFloat result;
	result.numerator = newNumerator;
	result.denominator = lcmDenom;
	result.decimalPlaces = max(this->decimalPlaces, B.decimalPlaces) ;
	result.isNeg = (this->isNeg == B.isNeg) ? this->isNeg : newNumerator.Size() != 1 or newNumerator.getElement(0) != 0;

	/*cout << "Result Numerator: " << newNumerator << endl;
	cout << "Result Denominator: " << lcmDenom << endl;*/




	return result;
}

HugeNumFloat HugeNumFloat::operator-( HugeNumFloat& B){
	HugeNum lcmDenom = LCM(this->denominator, B.denominator);

	if ((B.denominator.Size() == 1 and B.denominator.getElement(0) == 0) or
		(this->denominator.Size() == 1 and this->denominator.getElement(0) == 0))
		return HugeNumFloat(1, 0);

	HugeNum scaledNum1 = this->numerator * (lcmDenom / this->denominator);
	HugeNum scaledNum2 = B.numerator * (lcmDenom / B.denominator);

	HugeNum newNumerator;

	if (this->isNeg == B.isNeg) {
				if (scaledNum1 >= scaledNum2) 
			newNumerator = scaledNum1 - scaledNum2;
		
		else {
			newNumerator = scaledNum2 - scaledNum1;
			newNumerator.isNeg = !this->isNeg;  
		}
	}
	else {
		newNumerator = scaledNum1 + scaledNum2;
		newNumerator.isNeg = this->isNeg;
	}

	
	HugeNum gcd = GCD(newNumerator, lcmDenom);

	newNumerator = newNumerator / gcd;
	lcmDenom = lcmDenom / gcd;

	HugeNumFloat result;
	result.numerator = newNumerator;
	result.denominator = lcmDenom;
	result.decimalPlaces = max(this->decimalPlaces, B.decimalPlaces);
	result.isNeg = newNumerator.isNeg;

	
	if (newNumerator.Size() == 1 and  newNumerator.getElement(0) == 0) 
		result.isNeg = false;
	

	return result;
}
HugeNumFloat HugeNumFloat::operator*(HugeNumFloat& B){
	HugeNumFloat result;

	

	result.numerator = this->numerator * B.numerator;

	result.denominator = this->denominator * B.denominator;

	result.decimalPlaces = /*result.numerator.Size() -*/ (this->decimalPlaces + B.decimalPlaces);

	result.isNeg = (this->isNeg != B.isNeg);

	HugeNum gcd = GCD(result.numerator, result.denominator);



	result.numerator = result.numerator / gcd;
	result.denominator = result.denominator / gcd;

	if (result.numerator.Size() == 1 and result.numerator.getElement(0) == 0) 
		result.isNeg = false;

	return result;
}
HugeNumFloat HugeNumFloat::operator/(HugeNumFloat& B){

	if (B.numerator.Size() == 1 and B.numerator.getElement(0) == 0) {
		cout << "Error: Division by zero!" << endl;
		return HugeNumFloat(); 
	}

	if ((B.denominator.Size() == 1 and B.denominator.getElement(0) == 0) or
		(this->denominator.Size() == 1 and this->denominator.getElement(0) == 0))
		return HugeNumFloat(1, 0);

	HugeNumFloat result;

	result.numerator = this->numerator * B.denominator;

	result.denominator = this->denominator * B.numerator;

	//result.decimalPlaces =  this->decimalPlaces - B.decimalPlaces;
	int precision = 4; 
	result.decimalPlaces = max(precision, this->decimalPlaces - B.decimalPlaces);
	result.decimalPlaces = this->decimalPlaces;

	result.isNeg = (this->isNeg != B.isNeg);

	HugeNum gcd = GCD(result.numerator, result.denominator);

	result.numerator = result.numerator / gcd;
	result.denominator = result.denominator / gcd;

	if (result.numerator.Size() == 1 and result.numerator.getElement(0) == 0) 
		result.isNeg = false;

	if (result.numerator.Size() == 1 and result.denominator.Size() == 1)
		result.decimalPlaces = 0;

	return result;
}

HugeNumFloat& HugeNumFloat::operator-=(HugeNumFloat& B) {
	*this = *this - B;
	return *this;
}
HugeNumFloat& HugeNumFloat::operator+=(HugeNumFloat& B) {
	*this = *this + B;  
	return *this;
}

HugeNumFloat HugeNumFloat::operator*=(HugeNumFloat& B) {
	*this = *this * B;
	return *this;
}
HugeNumFloat HugeNumFloat::operator/=(HugeNumFloat& B) {
	
	*this = *this / B;
	return *this;
}

HugeNumFloat& HugeNumFloat::operator=(const HugeNumFloat& B) {

	if (*this == B)
		return *this;

	this->decimalPlaces = B.decimalPlaces;
	this->numerator = B.numerator;
	this->denominator = B.denominator;
	this->isNeg = B.isNeg;


}

bool HugeNumFloat::operator==(const HugeNumFloat& B) const {
	return this->EqualByQuantity(B);
}
bool HugeNumFloat::operator<(const HugeNumFloat& B) const {
	return this->LessByQuantity(B);
}
bool HugeNumFloat::operator>(const HugeNumFloat& B) const {
	return this->GreaterByQuantity(B);
}
bool HugeNumFloat::operator!=(const HugeNumFloat& B) const {
	return !this->EqualByQuantity(B);
}
bool HugeNumFloat::operator<=(const HugeNumFloat& B) const {
	return this->LessByQuantity(B) or this->EqualByQuantity(B);
}
bool HugeNumFloat::operator>=(const HugeNumFloat& B) const {
	return this->GreaterByQuantity(B) or this->EqualByQuantity(B);
}



HugeNumFloat& HugeNumFloat::operator++() {
	HugeNum one(1, 1);
	HugeNum scaledOne = one * this->denominator;
	this->numerator = this->numerator + scaledOne;
	return *this;
}

HugeNumFloat HugeNumFloat::operator++(int) {
	HugeNumFloat temp = *this;
	++(*this);
	return temp;
}


HugeNumFloat& HugeNumFloat::operator--() {
	HugeNumFloat R;
	R.numerator = HugeNum(1, 1);
	R.denominator = HugeNum(1, 1);
	R.decimalPlaces = 0;

	*this = *this - R;
	return *this;
}
HugeNumFloat HugeNumFloat::operator--(int) {
	HugeNumFloat T = *this;

	HugeNumFloat R;
	R.numerator = HugeNum(1, 1);
	R.denominator = HugeNum(1, 1);
	R.decimalPlaces = 0;

	*this = *this - R;
	return T;
}
