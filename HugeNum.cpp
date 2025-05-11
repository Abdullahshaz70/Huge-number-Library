#include "HugeNum.h"


HugeNum::HugeNum(int size) {
	I.resize(size);
	isNeg = false;
}
HugeNum::HugeNum(int size, int val) {
	I.resize(size);
	for (int i = 0; i < size; i++)
		I[i] = val;

	isNeg = false;
}
HugeNum::HugeNum(ifstream& rdr) {
	isNeg = false;

	string line;
	rdr >> line;
	I.resize(line.size());

	int lIndex = 0;

	if (line[0] == '-') {
		isNeg = true;
		lIndex = 1;
		I.resize(I.size() - 1);
	}

	for (int i = 0; i < I.size(); i++) 
		I[I.size()-1 -i] = line[i + lIndex] - '0';
	


}

HugeNum::HugeNum() {
	isNeg = false;
}
HugeNum::HugeNum(const HugeNum& B) {
	
	
	I.resize(B.I.size());
	isNeg = B.isNeg;
	I = B.I;
	
}

bool isDigit(char n) {
	return n >= '0' or n <= '9';
}
bool HugeNum::isOdd(const HugeNum& num) {
	return num.I[0] % 2 != 0;
}
void HugeNum::divideByTwo(HugeNum& num) {
	int carry = 0;
	for (int i = num.I.size() - 1; i >= 0; i--) {
		int current = carry * 10 + num.I[i];
		num.I[i] = current / 2;
		carry = current % 2;
	}
	num.trim();
}


ostream& operator<<(ostream& h, const HugeNum& T) {

	if (!(T.I.size() == 1 and T.I[0] == 0) and T.isNeg) 
		cout << "-";

	for (int i = 0; i < T.I.size(); i++)
		h << T.I[T.I.size() - i - 1];

	return h;
}
istream& operator>>(istream& h, HugeNum& T) {

	string input;
	h >> input;

	T.isNeg = false;
	T.I.clear();

	int lIndex = 0;

	if (input[0] == '-') {
		T.isNeg = true;
		lIndex = 1;
	}

	for (int i = input.length() - 1; i >= lIndex; i--) {
		if (isDigit(input[i])) {
			T.I.push_back(input[i] - '0');
		}
		else {
			T.I.clear();
			T.I.push_back(0); 
			T.isNeg = false;
			break;
		}
	}
	

	T.trim();
	return h;
}


int& HugeNum::operator[](int index) {
	return I[index];
}
int HugeNum::operator[](int index)const {

	if (index < I.size())
		return I[index];

	return 0;

}
void HugeNum::trim() {
	int i = I.size() - 1;
	while (i > 0 and I[i] == 0) {
		I.pop_back();
		i--;
	}
}



HugeNum HugeNum::AddByQuantity(const HugeNum& B)const  {

	int maxSize = max(I.size(), B.I.size());

	HugeNum R(maxSize + 1, 0);
	int carry = 0;

	for (int i = 0; i < maxSize; i++) {
		int a = (i < I.size()) ? I[i]: 0;
		int b = (i < B.I.size()) ? B.I[i]: 0;

		int sum = a + b + carry;

		R[i] = sum % 10;

		carry = sum / 10;
			
	}
	
	if (carry > 0)
		R[maxSize] = carry;

	R.trim();
	return R;
}
HugeNum HugeNum::SubByQuantity(const HugeNum& B)const {
	HugeNum R(I.size() , 0);

	int borrow = 0;

	for (int i = 0; i < I.size(); i++) {
		int a = I[i];
		int b = (B.I.size() > i) ? B[i] : 0;

		int diff = a - b - borrow;

		if (diff < 0) {
			diff += 10;
			borrow = 1;
		}
		else
			borrow = 0;

		R[i] = diff;
	}
	R.trim();
	return R;

}

bool HugeNum::LessByQuantity(const HugeNum& B)const{

	if (I.size() != B.I.size())
		return I.size() < B.I.size();

	for (int i = I.size() - 1; i >= 0; i--) {
		if (I[i] != B.I[i])
			return I[i] < B.I[i];
	}
	
	return false;
}
bool HugeNum::GreaterByQuantity(const HugeNum& B)const {
	return B.LessByQuantity(*this);
}
bool HugeNum::EqualByQuantity(const HugeNum& B)const {
	return !LessByQuantity(B) and !B.LessByQuantity(*this);
}


void HugeNum::print()const {
	for (int i = 0; i < I.size(); i++)
		cout << I[i];
}


HugeNum HugeNum::operator+(const HugeNum&B)const {

	HugeNum R(0);
	if (isNeg == B.isNeg) {
		R = AddByQuantity(B);
		R.isNeg = isNeg;
	}
	else {
		if (this->LessByQuantity(B)) {
			R = B.SubByQuantity(*this);
			R.isNeg = B.isNeg;
		}
		else {
			R = SubByQuantity(B);
			R.isNeg = isNeg;
		}
	}

	R.trim();
	return R;

}
HugeNum HugeNum::operator-(const HugeNum&B)const {

	HugeNum R(0);

	if (isNeg != B.isNeg) {
		R = AddByQuantity(B);
		R.isNeg = isNeg;
	}
	else {

		if (this->LessByQuantity(B)) {
			R = B.SubByQuantity(*this);
			R.isNeg = !isNeg;
		}
		else {
			R = SubByQuantity(B);
			R.isNeg = isNeg;
		}
	}
	
	R.trim();
	return R;

}

bool HugeNum::operator==(const HugeNum& B) const {
	return EqualByQuantity(B);
}
bool HugeNum::operator!=(const HugeNum& B) const {
	return !EqualByQuantity(B);
}
bool HugeNum::operator<(const HugeNum& B) const {
	return this->LessByQuantity(B);
}
bool HugeNum::operator>(const HugeNum& B) const {
	return this->GreaterByQuantity(B);
}
bool HugeNum::operator<=(const HugeNum& B) const {
	return LessByQuantity(B) or EqualByQuantity(B);
}
bool HugeNum::operator>=(const HugeNum& B) const {
	return GreaterByQuantity(B) or EqualByQuantity(B);
}

HugeNum& HugeNum::operator++() {
	*this = *this + HugeNum(1,1); 
	return *this;
}
HugeNum HugeNum::operator++(int) {

	HugeNum temp = *this;
	*this = *this + HugeNum(1,1);
	return temp;
	
}
HugeNum& HugeNum::operator--() {
	*this = *this - HugeNum(1,1);
	return *this;
}
HugeNum HugeNum::operator--(int) {
	HugeNum temp = *this;
	*this = *this - HugeNum(1,1);
	return temp;
}

HugeNum& HugeNum::operator+=(const HugeNum& B) {
	*this = *this + B;
	return *this;
}
HugeNum& HugeNum::operator-=(const HugeNum& B) {
	*this = *this - B;
	return *this;
}
HugeNum HugeNum::operator-() const {
	HugeNum R = *this;
	if (this->isNeg)
		R.isNeg = false;
	else
		R.isNeg = true;

	return R;
}
HugeNum& HugeNum::operator=(const HugeNum& B) {
	if (this == &B)
		return *this; 

	isNeg = B.isNeg;
	I = B.I; 

	return *this;
}


HugeNum HugeNum::operator*(const HugeNum& B) {
	HugeNum A = *this;
	HugeNum B_copy = B;
	HugeNum R(0, 0);

	bool h = (A.isNeg != B_copy.isNeg);

	while (!(B_copy.I.size() == 1 and B_copy.I[0] == 0)) {
		if (isOdd(B_copy))
			R += A;

		A = A.AddByQuantity(A);
		divideByTwo(B_copy);
	}

	R.isNeg = h;
	R.trim();
	return R;
}
HugeNum HugeNum::operator/(const HugeNum& B) {
	HugeNum dividend = *this;
	HugeNum divisor = B;
	HugeNum Q = HugeNum(0, 0);

	bool h = (isNeg != B.isNeg);

	if (B.I.size() == 1 and B.I[0] == 0)
		return HugeNum(1, 0);
	if (dividend.I.size() == 1 and dividend.I[0] == 0)
		return Q;
	if (B.Size() == 1 and B.I[0] == 1) {
		trim();
		return *this;
	}
	dividend.isNeg = false;
	divisor.isNeg = false;

	while (dividend >= divisor) {

		HugeNum tempDivisor = divisor;
		HugeNum tempQuotient(1, 1);

		while (dividend >= (tempDivisor + tempDivisor)) {
			tempDivisor += tempDivisor;
			tempQuotient += tempQuotient;
		}

		dividend -= tempDivisor;
		Q += tempQuotient;

	}
	Q.isNeg = h;
	Q.trim();
	return Q;

}
HugeNum HugeNum::operator%(const HugeNum& B) {
	HugeNum dividend = *this;
	HugeNum divisor = B;

	if (B.I.size() == 1 and B.I[0] == 0) {
		throw std::invalid_argument("Division by zero in modulus operation.");
	}

	if (dividend.I.size() == 1 and dividend.I[0] == 0) 
		return HugeNum(0, 0); 
	


	dividend.isNeg = false;
	divisor.isNeg = false;

	while (dividend >= divisor) {
		HugeNum tempDivisor = divisor;

		while (dividend >= (tempDivisor + tempDivisor)) {
			tempDivisor += tempDivisor;
		}

		dividend -= tempDivisor;
	}

	
	dividend.isNeg = this->isNeg;
	dividend.trim();
	return dividend;
}

HugeNum& HugeNum::operator*=(const HugeNum& B) {
	*this = *this * B;
	return *this;
}
HugeNum& HugeNum::operator/=(const HugeNum& B) {
	*this = *this / B;
	return *this;
}
HugeNum& HugeNum::operator%=(const HugeNum& B) {
	*this = *this % B;
	return *this;
}


//HugeNum HugeNum::operator%(const HugeNum& B) {
//	HugeNum dividend = *this;
//	HugeNum divisor = B;
//	HugeNum Q = HugeNum(1, 0);
//
//	bool h = (isNeg != B.isNeg);
//
//	if (B.I.size() == 1 and B.I[0] == 0)
//		return HugeNum(1, 0);
//	if (dividend.I.size() == 1 and dividend.I[0] == 0)
//		return Q;
//
//	dividend.isNeg = false;
//	divisor.isNeg = false;
//
//	while (dividend >= divisor) {
//
//		HugeNum tempDivisor = divisor;
//		HugeNum tempQuotient(1, 1);
//
//		while (dividend >= (tempDivisor + tempDivisor)) {
//			tempDivisor += tempDivisor;
//			tempQuotient += tempQuotient;
//		}
//
//		dividend -= tempDivisor;
//		Q += tempQuotient;
//
//	}
//	dividend.isNeg = isNeg;
//	dividend.trim();
//	return dividend;
//
//}