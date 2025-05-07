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


	HugeNum R = *H[0] + *H[1];

	cout << R;



    HugeNum S = R;

    cout << endl << endl;

    cout << S << endl;





	/*cout << endl << endl;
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
		cout << "false" << endl;*/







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




int main78() {
    // === File Input ===
    ifstream rdr("a.txt");
    ofstream wtr("b.txt");
    if (!rdr) {
        cerr << "Error: could not open file 'a.txt'" << endl;
        return 1;
    }

    int size;
    rdr >> size;

    HugeNum** H = new HugeNum * [size] {};
    for (int i = 0; i < size; i++) {
        H[i] = new HugeNum(rdr);
    }

    // === Print all numbers ===
    cout << "=== HugeNum Objects from File ===" << endl;
    for (int i = 0; i < size; i++) {
        cout << "H[" << i << "] = " << *H[i] << endl;
    }

    if (size >= 2) {
        cout << "\n=== Sample Operations Between H[0] and H[2] ===" << endl;

        // Basic Arithmetic
        HugeNum sum = *H[0] + *H[2];
        HugeNum diff = *H[0] - *H[2];
        HugeNum neg = -(*H[0]);

        cout << "H[0] + H[2] = " << sum << endl;
        cout << "H[0] - H[2] = " << diff << endl;
        cout << "-H[0] = " << neg << endl;

        // Comparisons
        cout << boolalpha;
        cout << "H[0] == H[2]: " << (*H[0] == *H[2]) << endl;
        cout << "H[0] < H[2]: " << (*H[0] < *H[2]) << endl;
        cout << "H[0] > H[2]: " << (*H[0] > *H[2]) << endl;
        cout << "H[0] <= H[2]: " << (*H[0] <= *H[2]) << endl;
        cout << "H[0] >= H[2]: " << (*H[0] >= *H[2]) << endl;

        // Increment/Decrement
        cout << "\n--- Increment/Decrement ---" << endl;
        cout << "++H[0] = " << ++(*H[0]) << endl;
        cout << "H[2]++ = " << (*H[2])++ << " (post)" << endl;
        cout << "H[2] after post++ = " << *H[2] << endl;
        cout << "--H[0] = " << --(*H[0]) << endl;
        cout << "H[2]-- = " << (*H[2])-- << " (post)" << endl;
        cout << "H[2] after post-- = " << *H[2] << endl;

        // Compound Assignment
        cout << "\n--- Compound Assignment ---" << endl;
        *H[0] += *H[2];
        cout << "H[0] += H[2] = " << *H[0] << endl;
        *H[0] -= *H[2];
        cout << "H[0] -= H[2] = " << *H[0] << endl;

        cout << "=== HugeNum Objects into File ===" << endl;
        for (int i = 0; i < size; i++) {
            wtr << "H[" << i << "] = " << *H[i] << endl;
        }

       
    }
    
    // === Clean Up ===
    for (int i = 0; i < size; i++)
        delete H[i];
    delete[] H;

    return 0;
}
