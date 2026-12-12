#include"Komplex.h"
#include<cmath>

Komplex::Komplex(double re, double im) : re(re), im(im) {
}

Komplex::Komplex(const Komplex& masik) : re(masik.re), im(masik.im) {
}

Komplex::~Komplex() {
	// no dynamic memory, nothing to free
}

void Komplex::print() const {
	cout << *this;
}

// ======================================================
// ====== Arithmetic and comparison: MEMBER version =====
// ======================================================

// (a + bi) + (c + di) = (a + c) + (b + d)i
Komplex Komplex::operator+(const Komplex& masik) const {
	return Komplex(re + masik.re, im + masik.im);
}

// (a + bi) - (c + di) = (a - c) + (b - d)i
Komplex Komplex::operator-(const Komplex& masik) const {
	return Komplex(re - masik.re, im - masik.im);
}

// (a + bi) * (c + di) = (ac - bd) + (ad + bc)i
Komplex Komplex::operator*(const Komplex& masik) const {
	return Komplex(re * masik.re - im * masik.im,
		re * masik.im + im * masik.re);
}

// (a + bi) / (c + di) = [(ac + bd) + (bc - ad)i] / (c^2 + d^2)
Komplex Komplex::operator/(const Komplex& masik) const {
	double nevezo = masik.re * masik.re + masik.im * masik.im;
	if (nevezo == 0) {
		cout << "Hiba: osztas nullaval!" << endl;
		return Komplex(0, 0);
	}
	return Komplex((re * masik.re + im * masik.im) / nevezo,
		(im * masik.re - re * masik.im) / nevezo);
}

// Complex numbers have no natural order, so < > <= >= compare the MODULUS
bool Komplex::operator<(const Komplex& masik) const {
	return modulusz(*this) < modulusz(masik);
}

bool Komplex::operator>(const Komplex& masik) const {
	return masik < *this;
}

bool Komplex::operator<=(const Komplex& masik) const {
	return !(*this > masik);
}

bool Komplex::operator>=(const Komplex& masik) const {
	return !(*this < masik);
}

// == and != compare both parts
bool Komplex::operator==(const Komplex& masik) const {
	return re == masik.re && im == masik.im;
}

bool Komplex::operator!=(const Komplex& masik) const {
	return !(*this == masik);
}

// ======================================================
// ====== Arithmetic and comparison: FRIEND version =====
// ====== (in comment, only one version can be active) ==
// ======================================================

/*
Komplex operator+(const Komplex& a, const Komplex& b) {
	return Komplex(a.re + b.re, a.im + b.im);
}

Komplex operator-(const Komplex& a, const Komplex& b) {
	return Komplex(a.re - b.re, a.im - b.im);
}

Komplex operator*(const Komplex& a, const Komplex& b) {
	return Komplex(a.re * b.re - a.im * b.im,
				   a.re * b.im + a.im * b.re);
}

Komplex operator/(const Komplex& a, const Komplex& b) {
	double nevezo = b.re * b.re + b.im * b.im;
	if (nevezo == 0) {
		cout << "Hiba: osztas nullaval!" << endl;
		return Komplex(0, 0);
	}
	return Komplex((a.re * b.re + a.im * b.im) / nevezo,
				   (a.im * b.re - a.re * b.im) / nevezo);
}

bool operator<(const Komplex& a, const Komplex& b) {
	return modulusz(a) < modulusz(b);
}

bool operator>(const Komplex& a, const Komplex& b) {
	return b < a;
}

bool operator<=(const Komplex& a, const Komplex& b) {
	return !(a > b);
}

bool operator>=(const Komplex& a, const Komplex& b) {
	return !(a < b);
}

bool operator==(const Komplex& a, const Komplex& b) {
	return a.re == b.re && a.im == b.im;
}

bool operator!=(const Komplex& a, const Komplex& b) {
	return !(a == b);
}
*/

// ======================================================
// =============== Member operators only ================
// ======================================================

Komplex& Komplex::operator=(const Komplex& masik) {
	if (this != &masik) {
		re = masik.re;
		im = masik.im;
	}
	return *this;
}

Komplex& Komplex::operator+=(const Komplex& masik) {
	*this = *this + masik;
	return *this;
}

Komplex& Komplex::operator-=(const Komplex& masik) {
	*this = *this - masik;
	return *this;
}

Komplex& Komplex::operator*=(const Komplex& masik) {
	*this = *this * masik;
	return *this;
}

Komplex& Komplex::operator/=(const Komplex& masik) {
	*this = *this / masik;
	return *this;
}

// ++z : real part + 1, return the NEW value
Komplex& Komplex::operator++() {
	re += 1;
	return *this;
}

// z++ : save the OLD value, real part + 1, return the OLD value
Komplex Komplex::operator++(int) {
	Komplex regi(*this);
	re += 1;
	return regi;
}

// --z
Komplex& Komplex::operator--() {
	re -= 1;
	return *this;
}

// z--
Komplex Komplex::operator--(int) {
	Komplex regi(*this);
	re -= 1;
	return regi;
}

// ======================================================
// =============== Type conversion ======================
// ======================================================

// Komplex -> double: the modulus, e.g. 3 + 4i -> 5
Komplex::operator double() const {
	return modulusz(*this);
}

// ======================================================
// =============== Friend functions =====================
// ======================================================

// |a + bi| = sqrt(a^2 + b^2)
double modulusz(const Komplex& z) {
	return sqrt(z.re * z.re + z.im * z.im);
}

// conjugate of (a + bi) is (a - bi)
Komplex konjugalt(const Komplex& z) {
	return Komplex(z.re, -z.im);
}

// ======================================================
// =============== Reading and printing =================
// ======================================================

// prints in the form: 3 + 4i  or  3 - 4i
ostream& operator<<(ostream& ki, const Komplex& z) {
	if (z.im >= 0) {
		ki << z.re << " + " << z.im << "i";
	}
	else {
		ki << z.re << " - " << -z.im << "i";
	}
	return ki;
}

// reads two numbers: real part, then imaginary part
istream& operator>>(istream& be, Komplex& z) {
	be >> z.re >> z.im;
	return be;
}