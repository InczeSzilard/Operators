#include"Tort.h"



Tort::Tort(int szamlalo, int nevezo) : szamlalo(szamlalo), nevezo(nevezo) {
	if (this->nevezo == 0) {
		cout << "Hiba: a nevezo nem lehet 0! A nevezo 1 lesz." << endl;
		this->nevezo = 1;
	}
	if (this->nevezo < 0) {   // keep the sign in the numerator: 3/-4 -> -3/4
		this->szamlalo = -this->szamlalo;
		this->nevezo = -this->nevezo;
	}
}

Tort::Tort(const Tort& masik) : szamlalo(masik.szamlalo), nevezo(masik.nevezo) {
}

Tort::~Tort() {
}

Tort Tort::osszead(const Tort& masik) const {
	return Tort(szamlalo * masik.nevezo + masik.szamlalo * nevezo,
		nevezo * masik.nevezo).egyszerusites();
}

Tort Tort::kivon(const Tort& masik) const {
	return Tort(szamlalo * masik.nevezo - masik.szamlalo * nevezo,
		nevezo * masik.nevezo).egyszerusites();
}

Tort Tort::szoroz(const Tort& masik) const {
	return Tort(szamlalo * masik.szamlalo, nevezo * masik.nevezo).egyszerusites();
}

Tort Tort::oszt(const Tort& masik) const {
	if (masik.szamlalo == 0) {
		cout << "Hiba: osztas nullaval!" << endl;
		return Tort(0, 1);
	}
	return szoroz(masik.forditott());
}

int Tort::lnko(int a, int b) {
	if (a < 0) a = -a;
	if (b < 0) b = -b;
	while (b != 0) {
		int maradek = a % b;
		a = b;
		b = maradek;
	}
	return a;
}

Tort Tort::egyszerusites() const {
	int d = lnko(szamlalo, nevezo);
	return Tort(szamlalo / d, nevezo / d);
}

Tort Tort::forditott() const {
	if (szamlalo == 0) {
		cout << "Hiba: a 0 tortnek nincs forditottja!" << endl;
		return Tort(0, 1);
	}
	return Tort(nevezo, szamlalo).egyszerusites();
}

bool Tort::egyenlo(const Tort& masik) const {
	return szamlalo * masik.nevezo == masik.szamlalo * nevezo;
}

void Tort::print() const {
	cout << szamlalo << "/" << nevezo;
}

// ======================================================
// ====== Arithmetic and comparison: MEMBER version =====
// ======================================================


Tort Tort::operator+(const Tort& masik) const {
	return osszead(masik);
}

Tort Tort::operator-(const Tort& masik) const {
	return kivon(masik);
}

Tort Tort::operator*(const Tort& masik) const {
	return szoroz(masik);
}

Tort Tort::operator/(const Tort& masik) const {
	return oszt(masik);
}

bool Tort::operator<(const Tort& masik) const {
	return szamlalo * masik.nevezo < masik.szamlalo * nevezo;
}

bool Tort::operator>(const Tort& masik) const {
	return masik < *this;
}

bool Tort::operator<=(const Tort& masik) const {
	return !(*this > masik);
}

bool Tort::operator>=(const Tort& masik) const {
	return !(*this < masik);
}

bool Tort::operator==(const Tort& masik) const {
	return egyenlo(masik);
}

bool Tort::operator!=(const Tort& masik) const {
	return!(*this == masik);
}

// ======================================================
// ====== Arithmetic and comparison: FRIEND version =====
// ====== (in comment, only one version can be active) ==
// ======================================================

/*
Tort operator+(const Tort& a, const Tort& b) {
	return a.osszead(b);
}

Tort operator-(const Tort& a, const Tort& b) {
	return a.kivon(b);
}

Tort operator*(const Tort& a, const Tort& b) {
	return a.szoroz(b);
}

Tort operator/(const Tort& a, const Tort& b) {
	return a.oszt(b);
}

bool operator<(const Tort& a, const Tort& b) {
	return a.szamlalo * b.nevezo < b.szamlalo * a.nevezo;
}

bool operator>(const Tort& a, const Tort& b) {
	return b < a;
}

bool operator<=(const Tort& a, const Tort& b) {
	return !(a > b);
}

bool operator>=(const Tort& a, const Tort& b) {
	return !(a < b);
}

bool operator==(const Tort& a, const Tort& b) {
	return a.szamlalo * b.nevezo == b.szamlalo * a.nevezo;
}

bool operator!=(const Tort& a, const Tort& b) {
	return !(a == b);
}
*/

// ======================================================
// =============== Member operators only ================
// ======================================================

Tort& Tort::operator=(const Tort& masik) {
	if (this != &masik) {
		szamlalo = masik.szamlalo;
		nevezo = masik.nevezo;
	}
	return *this;
}

Tort& Tort::operator+=(const Tort& masik) {
	*this = *this + masik;
	return*this;
}


Tort& Tort::operator-=(const Tort& masik) {
	*this = *this - masik;
	return*this;
}


Tort& Tort::operator*=(const Tort& masik) {
	*this = *this * masik;
	return*this;
}


Tort& Tort::operator/=(const Tort& masik) {
	*this = *this / masik;
	return*this;
}
// ++t : increase by 1, then return the NEW value
Tort& Tort::operator++() {
	szamlalo += nevezo;          // a/b + 1 = (a + b)/b
	return *this;
}

// t++ : save the OLD value, increase by 1, return the OLD value
Tort& Tort::operator++(int) {
	Tort regi(*this);
	szamlalo += nevezo;
	return regi;
}

// --t
Tort& Tort::operator--() {
	szamlalo -= nevezo;          // a/b - 1 = (a - b)/b
	return *this;
}

// t--
Tort& Tort::operator--(int) {
	Tort regi(*this);
	szamlalo -= nevezo;
	return regi;
}

// ======================================================
// =============== Type conversion ======================
// ======================================================

Tort::operator double() const {
	return (double)szamlalo / nevezo;
}

// ======================================================
// =============== Reading and printing =================
// ======================================================

ostream& operator<<(ostream& ki, const Tort& t) {
	ki << t.szamlalo << "/" << t.nevezo;
	return ki;
}

// reads in the form 3/4
istream& operator>>(istream& be, Tort& t) {
	int sz, n;
	char perjel;
	be >> sz >> perjel >> n;
	t = Tort(sz, n);   // the constructor checks n == 0 and the sign
	return be;
}
