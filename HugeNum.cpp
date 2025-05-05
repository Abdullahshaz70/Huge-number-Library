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

ostream& operator<<(ostream& h, const HugeNum& T) {

		if (T.isNeg)
			cout << "-";

	for (int i = 0; i < T.I.size(); i++)
		h << T.I[T.I.size() - i - 1];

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

HugeNum HugeNum::AddByQuantity(const HugeNum& B) {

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
HugeNum HugeNum::SubByQuantity(const HugeNum& B) {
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