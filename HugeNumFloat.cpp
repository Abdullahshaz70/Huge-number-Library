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
	
	if (A.isNeg and !(A.numerator.Size() == 1 and A.numerator.getElement(0) == 0)) 
		h << "-";
	
	for(int i = 0 ; i <  A.decimalPlaces  ; i++)
			h << A.numerator.getElement(A.numerator.Size() - i-1 );

	if (A.decimalPlaces != -1)
		cout << ".";

	for (int i = A.decimalPlaces  ; i < A.numerator.Size(); i++)
		h << A.numerator.getElement(A.numerator.Size()  -  i - 1);


	return h;
}


HugeNumFloat::HugeNumFloat(const HugeNumFloat& B) {
	*this = B;
}
istream& operator>>(istream& h, HugeNumFloat& B) {
	B.isNeg = false;
	string line;
	h >> line;

	int startIndex = 0;

	if (line[0] == '-') {
		B.isNeg = true;
		startIndex = 1;
		B.numerator.resize(line.size() - 1);
	}
	else
		B.numerator.resize(line.size());

	B.decimalPlaces = line.find('.');

	if (B.decimalPlaces != string::npos) {
		line.erase(B.decimalPlaces, 1);
		if (B.isNeg)
			B.decimalPlaces = B.decimalPlaces - 1;
		B.numerator.resize(B.numerator.Size() - 1);
	}


	for (int i = 0; i < B.numerator.Size(); i++)
		B.numerator.setElement(B.numerator.Size() - 1 - i, line[i + startIndex] - '0');
		//B.numerator.I[numerator.I.size() - 1 - i] = line[i + startIndex] - '0';


	//B.denominator.I.push_back(1);
	B.denominator.pushDigit(1);

	for (int i = 0; i < B.numerator.Size() - B.decimalPlaces; i++)
		B.denominator.resize(B.numerator.Size() - B.decimalPlaces, 0);
		//B.denominator.I.insert(denominator.I.begin(), i, 0);


	return h;
}


//HugeNumFloat HugeNumFloat::operator+(const HugeNumFloat&)const {
//
//}
//HugeNumFloat HugeNumFloat::operator-(const HugeNumFloat&)const {
//
//}
//HugeNumFloat HugeNumFloat::operator*(const HugeNumFloat& B) {
//
//}
//HugeNumFloat HugeNumFloat::operator/(const HugeNumFloat& B) {
//
//}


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
