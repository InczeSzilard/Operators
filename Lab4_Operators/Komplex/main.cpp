#include"Komplex.h"
#include<iostream>
using namespace std;

int main() {
	Komplex z1(3, 4);    // 3 + 4i
	Komplex z2(1, -2);   // 1 - 2i
	Komplex z3;          // 0 + 0i
	Komplex z4(z1);      // copy constructor

	cout << "z1 = " << z1 << endl;
	cout << "z2 = " << z2 << endl;
	cout << "z3 = " << z3 << endl;
	cout << "z4 (z1 masolata) = " << z4 << endl;

	// ===== + - * / =====
	cout << endl << "===== Aritmetikai operatorok =====" << endl;
	cout << "z1 + z2 = " << z1 + z2 << endl;
	cout << "z1 - z2 = " << z1 - z2 << endl;
	cout << "z1 * z2 = " << z1 * z2 << endl;
	cout << "z1 / z2 = " << z1 / z2 << endl;

	Komplex hiba = z1 / z3;   // division by zero
	cout << "z1 / z3 = " << hiba << endl;

	// ===== < > <= >= == != =====
	cout << endl << "===== Osszehasonlito operatorok (modulus szerint) =====" << endl;
	cout << boolalpha;
	cout << "|z1| = " << modulusz(z1) << ", |z2| = " << modulusz(z2) << endl;
	cout << "z1 < z2  : " << (z1 < z2) << endl;
	cout << "z1 > z2  : " << (z1 > z2) << endl;
	cout << "z1 <= z4 : " << (z1 <= z4) << endl;
	cout << "z1 >= z2 : " << (z1 >= z2) << endl;
	cout << "z1 == z4 : " << (z1 == z4) << endl;
	cout << "z1 != z2 : " << (z1 != z2) << endl;

	// ===== = += -= *= /= =====
	cout << endl << "===== Hozzarendeles es osszetett operatorok =====" << endl;
	Komplex t;
	t = z1;     cout << "t = z1     -> " << t << endl;
	t += z2;    cout << "t += z2    -> " << t << endl;
	t -= z2;    cout << "t -= z2    -> " << t << endl;
	t *= z2;    cout << "t *= z2    -> " << t << endl;
	t /= z2;    cout << "t /= z2    -> " << t << endl;

	// ===== ++ -- (pre and post) =====
	cout << endl << "===== ++ es -- (a valos resz valtozik) =====" << endl;
	Komplex x(1, 1);
	Komplex y;
	cout << "x = " << x << endl;

	y = ++x;
	cout << "y = ++x  ->  y = " << y << ", x = " << x << endl;

	y = x++;
	cout << "y = x++  ->  y = " << y << ", x = " << x << endl;

	y = --x;
	cout << "y = --x  ->  y = " << y << ", x = " << x << endl;

	y = x--;
	cout << "y = x--  ->  y = " << y << ", x = " << x << endl;

	// ===== Friend functions: modulus and conjugate =====
	cout << endl << "===== Modulus es konjugalt =====" << endl;
	cout << "|z1| = " << modulusz(z1) << endl;
	cout << "z1 konjugaltja = " << konjugalt(z1) << endl;
	cout << "z2 konjugaltja = " << konjugalt(z2) << endl;

	// ===== Type conversion =====
	cout << endl << "===== Tipuskonverzio (Komplex -> double) =====" << endl;
	double d = (double)z1;
	cout << z1 << " -> " << d << endl;

	// ===== >> =====
	cout << endl << "===== Beolvasas =====" << endl;
	Komplex be;
	cout << "Adj meg egy komplex szamot (valos es kepzetes resz, pl. 2 -1): ";
	cin >> be;
	cout << "Beolvasott szam: " << be << endl;
	cout << be << " + " << z1 << " = " << be + z1 << endl;



	return 0;
}