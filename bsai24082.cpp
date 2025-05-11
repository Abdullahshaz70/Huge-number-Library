#include"HugeNum.h"
#include"HugeNumFloat.h"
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

    cout << R << endl << endl;

    HugeNum S = *H[0] * *H[1];

    cout << "S: " << S << endl << endl;

    HugeNum T = -(*H[0]);

    cout << T << endl << endl;

  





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
int main2() {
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

    // === Print All Numbers ===
    cout << "=== HugeNum Objects from File ===" << endl;
    for (int i = 0; i < size; i++) {
        cout << "H[" << i << "] = " << *H[i] << endl;
    }

    if (size >= 2) {
        cout << "\n=== Sample Operations Between H[0] and H[1] ===" << endl;

        // Basic Arithmetic
        HugeNum sum = *H[0] + *H[1];
        HugeNum diff = *H[0] - *H[1];
        HugeNum product = *H[0] * *H[1];
        HugeNum neg = -(*H[0]);

        cout << "H[0] + H[1] = " << sum << endl;
        cout << "H[0] - H[1] = " << diff << endl;
        cout << "H[0] * H[1] = " << product << endl;
        cout << "-H[0] = " << neg << endl;

        // Division and Modulus
        cout << "\n=== Division and Modulus ===" << endl;
      
            HugeNum quotient = *H[0] / *H[1];
            HugeNum remainder = *H[0] % *H[1];
            cout << "H[0] / H[1] = " << quotient << endl;
            cout << "H[0] % H[1] = " << remainder << endl;
      
           

        // Comparisons
        cout << "\n=== Comparisons ===" << endl;
        cout << boolalpha;
        cout << "H[0] == H[1]: " << (*H[0] == *H[1]) << endl;
        cout << "H[0] < H[1]: " << (*H[0] < *H[1]) << endl;
        cout << "H[0] > H[1]: " << (*H[0] > *H[1]) << endl;
        cout << "H[0] <= H[1]: " << (*H[0] <= *H[1]) << endl;
        cout << "H[0] >= H[1]: " << (*H[0] >= *H[1]) << endl;

        // Increment/Decrement
        cout << "\n=== Increment/Decrement ===" << endl;
        cout << "++H[0] = " << ++(*H[0]) << endl;
        cout << "H[1]++ = " << (*H[1])++ << " (post)" << endl;
        cout << "H[1] after post++ = " << *H[1] << endl;
        cout << "--H[0] = " << --(*H[0]) << endl;
        cout << "H[1]-- = " << (*H[1])-- << " (post)" << endl;
        cout << "H[1] after post-- = " << *H[1] << endl;

        // Compound Assignment
        cout << "\n=== Compound Assignment ===" << endl;
        *H[0] += *H[1];
        cout << "H[0] += H[1] = " << *H[0] << endl;
        *H[0] -= *H[1];
        cout << "H[0] -= H[1] = " << *H[0] << endl;
        *H[0] *= *H[1];
        cout << "H[0] *= H[1] = " << *H[0] << endl;

        
            *H[0] /= *H[1];
            cout << "H[0] /= H[1] = " << *H[0] << endl;
       
            cout << "Division by zero error in '/=': " << endl;
        

    
            *H[0] %= *H[1];
            cout << "H[0] %= H[1] = " << *H[0] << endl;
        
      
            cout << "Modulo by zero error in '%=': " << endl;
        

        // Writing results to file
        cout << "\n=== Writing to Output File ===" << endl;
        for (int i = 0; i < size; i++) {
            wtr << "H[" << i << "] = " << *H[i] << endl;
        }
    }

    // === Clean Up ===
    for (int i = 0; i < size; i++)
        delete H[i];
    delete[] H;

    rdr.close();
    wtr.close();

    cout << "\n=== Program Completed Successfully ===" << endl;
    return 0;
}

int main3() {

    ifstream rdr("a.txt");
    int size;
    HugeNumFloat** H;
    rdr >> size;
    H = new HugeNumFloat * [size] {};
    for (int i = 0; i < size; i++)
        H[i] = new HugeNumFloat(rdr);


    cout << "HugeFloat Objects from File:" << endl;
    for (int i = 0; i < size; i++) 
        cout << "H[" << i << "] = " << *H[i] << endl;
    

    HugeNumFloat R = *H[0];
    cout <<"R: " << R << endl;


    HugeNumFloat F;
    cin >> F;

    cout << "F: " << F << endl;


    if (*H[0] < *H[1]) 
        cout << "0 < 1" << endl;
  
    if (*H[0] > *H[1])
        cout << "0 > 1" << endl;

    if (*H[0] == *H[1])
        cout << "0 == 1" << endl;

    if (*H[0] != *H[1])
        cout << "0 != 1" << endl;

    if (*H[0] <= *H[1])
        cout << "0 <= 1" << endl;

    if (*H[0] >= *H[1])
        cout << "0 >= 1" << endl;


    
    //Cleaning 
    for (int i = 0; i < size; i++) 
        delete H[i];
    delete[] H;

    rdr.close();
    return 0;
}

void testOperators(HugeNumFloat A, HugeNumFloat B) {
    
    cout << "Testing Addition and Assignment Operators" << endl;
    HugeNumFloat result = A + B;
    cout << "A + B = " << result << endl;

    cout << "Testing Subtraction and Assignment Operators" << endl;
    result = A - B;
    cout << "A - B = " << result << endl;

    cout << "Testing Multiplication and Assignment Operators" << endl;
    result = A * B;
    cout << "A * B = " << result << endl;

    if (B != HugeNumFloat(1,0)) {
        result = A / B;
        cout << "A / B = " << result << endl;
    }
    else {
        cout << "Division by zero encountered." << endl;
    }

    A += B;
    cout << "A += B: " << A << endl;


    A /= B;
    cout << "A /= B: " << A << endl;


    cout << "Testing Increment Operators" << endl;
    ++A;
    cout << "++A: " << A << endl;
    A++;
    cout << "A++: " << A << endl;

    A -= B;
    cout << "A -= B: " << A << endl;

    cout << "Testing Decrement Operators" << endl;
    --A;
    cout << "--A: " << A << endl;
    A--;
    cout << "A--: " << A << endl;

    
  
    A *= B;
    cout << "A *= B: " << A << endl;

    cout << "Testing Division and Assignment Operators" << endl;
   

    cout << "Testing Comparison Operators" << endl;
    cout << "A == B: " << (A == B) << endl;
    cout << "A != B: " << (A != B) << endl;
    cout << "A < B: " << (A < B) << endl;
    cout << "A > B: " << (A > B) << endl;
    cout << "A <= B: " << (A <= B) << endl;
    cout << "A >= B: " << (A >= B) << endl;
}

int main() {
    ifstream inputFile("a.txt");
    if (!inputFile) {
        cerr << "Error opening file." << endl;
        return 1;
    }

    HugeNumFloat A, B;
    while (inputFile >> A >> B) {
        cout << "Testing with A = " << A << " and B = " << B << endl;
        testOperators(A, B);
        cout << "----------------------------------------" << endl;
    }

    inputFile.close();
    return 0;
}

int main5() {
    ifstream rdr("a.txt");
    HugeNumFloat A;
    rdr >> A;

    cout << A;

    return 0;
}