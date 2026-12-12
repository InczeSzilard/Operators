#include <iostream>
#include <string>
#include "Matrix.h"
using namespace std;

// prints a section title
void cim(string szoveg) {
	cout << endl << "==================================================" << endl;
	cout << "  " << szoveg << endl;
	cout << "==================================================" << endl;
}

// prints a name and a matrix below it
void kiir(string nev, const Matrix& m) {
	cout << nev << ":" << endl << m << endl;
}

int main() {
	// ===== Constructor and [] =====
	Matrix A(2, 2);
	A[0][0] = 1;  A[0][1] = 2;
	A[1][0] = 3;  A[1][1] = 4;

	Matrix B(2, 2);
	B[0][0] = 5;  B[0][1] = 6;
	B[1][0] = 7;  B[1][1] = 8;

	Matrix C(A);   // copy constructor

	cim("1. A matrixok (konstruktor, masolo konstruktor, [])");
	kiir("A", A);
	kiir("B", B);
	kiir("C = A masolata", C);
	cout << "A[1][0] = " << A[1][0] << "   (1. sor, 0. oszlop)" << endl;

	// ===== + - * / =====
	cim("2. Muveletek");
	kiir("A + B   (azonos helyen levo elemek osszege)", A + B);
	kiir("A - B   (azonos helyen levo elemek kulonbsege)", A - B);
	kiir("A * B   (matrixszorzas: sor x oszlop)", A * B);
	kiir("B / A   (azonos helyen levo elemek hanyadosa)", B / A);

	cout << "A + D, ahol D merete 2x3:" << endl << "  ";
	Matrix D(2, 3);
	Matrix hiba = A + D;

	// ===== < > <= >= == != =====
	cim("3. Osszehasonlitas (az elemek osszege szerint)");
	cout << "  A elemeinek osszege: 1 + 2 + 3 + 4 = 10" << endl;
	cout << "  B elemeinek osszege: 5 + 6 + 7 + 8 = 26" << endl << endl;
	cout << boolalpha;
	cout << "  A <  B : " << (A < B) << endl;
	cout << "  A >  B : " << (A > B) << endl;
	cout << "  A <= C : " << (A <= C) << endl;
	cout << "  A >= B : " << (A >= B) << endl;
	cout << "  A == C : " << (A == C) << "   (minden elem egyenlo)" << endl;
	cout << "  A != B : " << (A != B) << endl;

	// ===== = += -= *= /= =====
	cim("4. Hozzarendeles es osszetett operatorok");
	Matrix T;
	T = A;   kiir("T = A", T);
	T += B;  kiir("T += B   (T = T + B)", T);
	T -= B;  kiir("T -= B   (T = T - B)", T);
	T *= B;  kiir("T *= B   (T = T * B)", T);
	T /= B;  kiir("T /= B   (T = T / B)", T);

	// ===== ++ -- (pre and post) =====
	cim("5. ++ es --  (++ : M + I,  -- : M - I)");
	Matrix X(A);
	Matrix Y;
	kiir("Kiindulas: X", X);

	Y = ++X;
	cout << "Y = ++X   (X no, Y az UJ erteket kapja)" << endl;
	kiir("X", X);
	kiir("Y", Y);

	Y = X++;
	cout << "Y = X++   (Y a REGI erteket kapja, utana X no)" << endl;
	kiir("X", X);
	kiir("Y", Y);

	Y = --X;
	cout << "Y = --X   (X csokken, Y az UJ erteket kapja)" << endl;
	kiir("X", X);
	kiir("Y", Y);

	Y = X--;
	cout << "Y = X--   (Y a REGI erteket kapja, utana X csokken)" << endl;
	kiir("X", X);
	kiir("Y", Y);

	// ===== >> =====
	cim("6. Beolvasas");
	Matrix M;
	cout << "Add meg a sorok es oszlopok szamat, majd az elemeket soronkent" << endl;
	cout << "(pl. 2 2   1 0   0 1): ";
	cin >> M;
	cout << endl;
	kiir("A beolvasott matrix (M)", M);
	kiir("M * A", M * A);

	return 0;
}