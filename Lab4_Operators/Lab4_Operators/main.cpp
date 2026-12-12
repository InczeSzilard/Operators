#include"Tort.h"
#include"iostream"
using namespace std;

int main() {

	Tort a(1, 2);
	Tort b(1, 3);
	cout << "a = " << a << ", b = " << b << endl;

	// ===== + - * / =====
	cout << endl << "===== Aritmetikai operatorok =====" << endl;
	cout << "a + b = " << a + b << endl;
	cout << "a - b = " << a - b << endl;
	cout << "a * b = " << a * b << endl;
	cout << "a / b = " << a / b << endl;

	// ===== < > <= >= == != =====
	cout << endl << "===== Osszehasonlito operatorok =====" << endl;
	Tort c(2, 4);   // equal to 1/2
	cout << boolalpha;   // prints true/false instead of 1/0
	cout << "a < b  : " << (a < b) << endl;
	cout << "a > b  : " << (a > b) << endl;
	cout << "a <= c : " << (a <= c) << endl;
	cout << "a >= b : " << (a >= b) << endl;
	cout << "a == c : " << (a == c) << "   (1/2 es 2/4)" << endl;
	cout << "a != b : " << (a != b) << endl;

	// ===== = += -= *= /= =====
	cout << endl << "===== Hozzarendeles es osszetett operatorok =====" << endl;
	Tort t;
	t = a;          cout << "t = a      -> " << t << endl;
	t += b;         cout << "t += 1/3   -> " << t << endl;
	t -= b;         cout << "t -= 1/3   -> " << t << endl;
	t *= b;         cout << "t *= 1/3   -> " << t << endl;
	t /= b;         cout << "t /= 1/3   -> " << t << endl;

	// ===== ++ -- (pre and post) =====
	cout << endl << "===== ++ es -- =====" << endl;
	Tort x(1, 4);
	Tort y;
	cout << "x = " << x << endl;

	y = ++x;   // pre: x grows first, y gets the NEW value
	cout << "y = ++x  ->  y = " << y << ", x = " << x << endl;

	y = x++;   // post: y gets the OLD value, then x grows
	cout << "y = x++  ->  y = " << y << ", x = " << x << endl;

	y = --x;
	cout << "y = --x  ->  y = " << y << ", x = " << x << endl;

	y = x--;
	cout << "y = x--  ->  y = " << y << ", x = " << x << endl;

	// ===== Type conversion =====
	cout << endl << "===== Tipuskonverzio =====" << endl;
	Tort h(3, 4);
	double d = (double)h;
	cout << h << " = " << d << endl;
	cout << b << " = " << (double)b << endl;

	// ===== >> =====
	cout << endl << "===== Beolvasas =====" << endl;
	Tort be;
	cout << "Adj meg egy tortet (pl. 3/4): ";
	cin >> be;
	cout << "Beolvasott tort: " << be << " = " << (double)be << endl;
	cout << be << " + " << a << " = " << be + a << endl;

	return 0;
}