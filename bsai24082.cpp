#include"HugeNum.h"
using namespace std;

int main() {
	//Alocation
	ifstream rdr("a.txt");
	int size;
	HugeNum** H;
	rdr >> size;
	H = new HugeNum * [size] {};
	for (int i = 0; i < size; i++)
		H[i] = new HugeNum(rdr);


	//Print
	for (int i = 0; i < size; i++)
		cout <<"H "<<i<<": "<< * H[i] << endl;

	cout << endl << endl;

	cout << "After Addition: ";
	HugeNum R(1);

	R = (*H[0]).AddByQuantity(*H[1]);
	cout << R << endl;

	R = (*H[0]).SubByQuantity(*H[1]);
	cout << "After Subtraction:";
	cout << R << endl;

	if ((*H[0]).LessByQuantity(*H[1])) 
		cout << "True" << endl;
	else
		cout << "false" << endl;

	if ((*H[0]).GreaterByQuantity(*H[1]))
		cout << "True" << endl;
	else
		cout << "false" << endl;


	if ((*H[0]).EqualByQuantity(*H[1]))
		cout << "True" << endl;
	else
		cout << "false" << endl;


	/*HugeNum R(5);
	cout<<R;
	cout << endl << endl;
	HugeNum T(5, 9);
	cout << T;
	cout << endl << endl;

	HugeNum Y(rdr);
	cout << Y << endl;*/

	return 0;
}