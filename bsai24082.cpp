#include"HugeNum.h"
using namespace std;

int main1() {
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
int main54() {
    // Create test numbers
    HugeNum a(1, 5);      // a = 5
    HugeNum b(2, 2);      // b = 22
    HugeNum c = a + b;    // 5 + 22 = 27
    HugeNum d = b - a;    // 22 - 5 = 17
    HugeNum e = c - b;    // 27 - 22 = 5

    cout << "== BASIC OPERATIONS ==" << endl;
    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "c = a + b = " << c << endl;
    cout << "d = b - a = " << d << endl;
    cout << "e = c - b = " << e << endl;

    // Comparison tests
    cout << "\n== COMPARISONS ==" << endl;
    cout << boolalpha;
    cout << "a == e: " << (a == e) << endl;
    cout << "a != b: " << (a != b) << endl;
    cout << "a < b: " << (a < b) << endl;
    cout << "a > b: " << (a > b) << endl;
    cout << "a <= e: " << (a <= e) << endl;
    cout << "b >= d: " << (b >= d) << endl;

    // Pre/post increment
    HugeNum f = a;
    cout << "\n== INCREMENT / DECREMENT ==" << endl;
    cout << "f (initial): " << f << endl;
    cout << "++f = " << ++f << endl;  // 6
    cout << "f++ = " << f++ << endl;  // 6, then 7
    cout << "f (after f++): " << f << endl;
    cout << "--f = " << --f << endl;  // 6
    cout << "f-- = " << f-- << endl;  // 6, then 5
    cout << "f (after f--): " << f << endl;

    // Compound assignment
    HugeNum g(1, 9);
    HugeNum h(1, 2);
    cout << "\n== COMPOUND ASSIGNMENTS ==" << endl;
    cout << "g = " << g << ", h = " << h << endl;
    g += h;  // 9 + 2 = 11
    cout << "g += h = " << g << endl;
    g -= HugeNum(1, 1);  // 11 - 1 = 10
    cout << "g -= 1 = " << g << endl;

    // Negative numbers test (requires input with '-' from file or extended constructor)
    cout << "\n== NEGATIVE RESULT TEST ==" << endl;
    HugeNum m(1, 3);   // 3
    HugeNum n(1, 5);   // 5
    HugeNum z = m - n; // 3 - 5 = -2
    cout << "m = " << m << ", n = " << n << endl;
    cout << "z = m - n = " << z << endl; // should show -2 if sign is handled

    return 0;
}





int main() {
    // === File Input ===
    ifstream rdr("a.txt");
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
        cout << "\n=== Sample Operations Between H[0] and H[1] ===" << endl;

        // Basic Arithmetic
        HugeNum sum = *H[0] + *H[1];
        HugeNum diff = *H[0] - *H[1];
        HugeNum neg = -(*H[0]);

        cout << "H[0] + H[1] = " << sum << endl;
        cout << "H[0] - H[1] = " << diff << endl;
        cout << "-H[0] = " << neg << endl;

        // Comparisons
        cout << boolalpha;
        cout << "H[0] == H[1]: " << (*H[0] == *H[1]) << endl;
        cout << "H[0] < H[1]: " << (*H[0] < *H[1]) << endl;
        cout << "H[0] > H[1]: " << (*H[0] > *H[1]) << endl;
        cout << "H[0] <= H[1]: " << (*H[0] <= *H[1]) << endl;
        cout << "H[0] >= H[1]: " << (*H[0] >= *H[1]) << endl;

        // Increment/Decrement
        cout << "\n--- Increment/Decrement ---" << endl;
        cout << "++H[0] = " << ++(*H[0]) << endl;
        cout << "H[1]++ = " << (*H[1])++ << " (post)" << endl;
        cout << "H[1] after post++ = " << *H[1] << endl;
        cout << "--H[0] = " << --(*H[0]) << endl;
        cout << "H[1]-- = " << (*H[1])-- << " (post)" << endl;
        cout << "H[1] after post-- = " << *H[1] << endl;

        // Compound Assignment
        cout << "\n--- Compound Assignment ---" << endl;
        *H[0] += *H[1];
        cout << "H[0] += H[1] = " << *H[0] << endl;
        *H[0] -= *H[1];
        cout << "H[0] -= H[1] = " << *H[0] << endl;

        

       
    }

    // === Clean Up ===
    for (int i = 0; i < size; i++)
        delete H[i];
    delete[] H;

    return 0;
}
