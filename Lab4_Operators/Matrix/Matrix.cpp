#include"Matrix.h"

void Matrix::lefoglal() {
	elemek = new double* [sorokszama];
	for (int i = 0; i < sorokszama; ++i) {
		elemek[i] = new double[oszlopokszama];
		for (int j = 0; j < oszlopokszama; ++j) {
			elemek[i][j]=0;
		}
	}
}

void Matrix::felszabadit() {
	for (int i = 0; i < sorokszama; ++i) {
		delete[] elemek[i];
	}
	delete[] elemek;
}

double Matrix::osszeg() const {
	double s = 0;
	for (int i = 0; i < sorokszama; ++i) {
		for (int j = 0; j < oszlopokszama; ++j) {
			s += elemek[i][j];
		}
	}
	return s;
}

Matrix::Matrix(int sorokszama, int oszlopokszama)
	: sorokszama(sorokszama), oszlopokszama(oszlopokszama) {
	lefoglal();
}

Matrix::Matrix(const Matrix& masik)
	: sorokszama(masik.sorokszama), oszlopokszama(masik.oszlopokszama) {
	lefoglal();
	for (int i = 0; i < sorokszama; i++) {
		for (int j = 0; j < oszlopokszama; j++) {
			elemek[i][j] = masik.elemek[i][j];
		}
	}
}

Matrix::~Matrix() {
	felszabadit();
}

// ======================================================
// ====== Arithmetic and comparison: MEMBER version =====
// ======================================================

// element by element, the sizes must be equal
Matrix Matrix::operator+(const Matrix& masik) const {
	if (sorokszama != masik.sorokszama || oszlopokszama != masik.oszlopokszama) {
		cout << "Hiba: a matrixok merete kulonbozik!" << endl;
		return Matrix();
	}
	Matrix eredmeny(sorokszama, oszlopokszama);
	for (int i = 0; i < sorokszama; i++) {
		for (int j = 0; j < oszlopokszama; j++) {
			eredmeny.elemek[i][j] = elemek[i][j] + masik.elemek[i][j];
		}
	}
	return eredmeny;
}

Matrix Matrix::operator-(const Matrix& masik) const {
	if (sorokszama != masik.sorokszama || oszlopokszama != masik.oszlopokszama) {
		cout << "Hiba: a matrixok merete kulonbozik!" << endl;
		return Matrix();
	}
	Matrix eredmeny(sorokszama, oszlopokszama);
	for (int i = 0; i < sorokszama; i++) {
		for (int j = 0; j < oszlopokszama; j++) {
			eredmeny.elemek[i][j] = elemek[i][j] - masik.elemek[i][j];
		}
	}
	return eredmeny;
}

// matrix multiplication: (n x m) * (m x p) = (n x p)
Matrix Matrix::operator*(const Matrix& masik) const {
	if (oszlopokszama != masik.sorokszama) {
		cout << "Hiba: az elso matrix oszlopainak szama nem egyenlo "
			<< "a masodik sorainak szamaval!" << endl;
		return Matrix();
	}
	Matrix eredmeny(sorokszama, masik.oszlopokszama);
	for (int i = 0; i < sorokszama; i++) {
		for (int j = 0; j < masik.oszlopokszama; j++) {
			for (int k = 0; k < oszlopokszama; k++) {
				eredmeny.elemek[i][j] += elemek[i][k] * masik.elemek[k][j];
			}
		}
	}
	return eredmeny;
}

// element by element division
Matrix Matrix::operator/(const Matrix& masik) const {
	if (sorokszama != masik.sorokszama || oszlopokszama != masik.oszlopokszama) {
		cout << "Hiba: a matrixok merete kulonbozik!" << endl;
		return Matrix();
	}
	Matrix eredmeny(sorokszama, oszlopokszama);
	for (int i = 0; i < sorokszama; i++) {
		for (int j = 0; j < oszlopokszama; j++) {
			if (masik.elemek[i][j] == 0) {
				cout << "Hiba: osztas nullaval!" << endl;
				return Matrix();
			}
			eredmeny.elemek[i][j] = elemek[i][j] / masik.elemek[i][j];
		}
	}
	return eredmeny;
}

// < > <= >= compare the SUM of the elements
bool Matrix::operator<(const Matrix& masik) const {
	return osszeg() < masik.osszeg();
}

bool Matrix::operator>(const Matrix& masik) const {
	return masik < *this;
}

bool Matrix::operator<=(const Matrix& masik) const {
	return !(*this > masik);
}

bool Matrix::operator>=(const Matrix& masik) const {
	return !(*this < masik);
}

// == : same size and every element is equal
bool Matrix::operator==(const Matrix& masik) const {
	if (sorokszama != masik.sorokszama || oszlopokszama != masik.oszlopokszama) {
		return false;
	}
	for (int i = 0; i < sorokszama; i++) {
		for (int j = 0; j < oszlopokszama; j++) {
			if (elemek[i][j] != masik.elemek[i][j]) {
				return false;
			}
		}
	}
	return true;
}

bool Matrix::operator!=(const Matrix& masik) const {
	return !(*this == masik);
}

// ======================================================
// ====== Arithmetic and comparison: FRIEND version =====
// ====== (in comment, only one version can be active) ==
// ======================================================

/*
Matrix operator+(const Matrix& a, const Matrix& b) {
	if (a.sorokszama != b.sorokszama || a.oszlopokszama != b.oszlopokszama) {
		cout << "Hiba: a matrixok merete kulonbozik!" << endl;
		return Matrix();
	}
	Matrix eredmeny(a.sorokszama, a.oszlopokszama);
	for (int i = 0; i < a.sorokszama; i++) {
		for (int j = 0; j < a.oszlopokszama; j++) {
			eredmeny.elemek[i][j] = a.elemek[i][j] + b.elemek[i][j];
		}
	}
	return eredmeny;
}

Matrix operator-(const Matrix& a, const Matrix& b) {
	if (a.szorokszama != b.sorokszama || a.oszlopokszama != b.oszlopokszama) {
		cout << "Hiba: a matrixok merete kulonbozik!" << endl;
		return Matrix();
	}
	Matrix eredmeny(a.sorokszama, a.oszlopokszama);
	for (int i = 0; i < a.sorokszama; i++) {
		for (int j = 0; j < a.oszlopokszama; j++) {
			eredmeny.elemek[i][j] = a.elemek[i][j] - b.elemek[i][j];
		}
	}
	return eredmeny;
}

Matrix operator*(const Matrix& a, const Matrix& b) {
	if (a.oszlopokszama != b.sorokszama) {
		cout << "Hiba: az elso matrix oszlopainak szama nem egyenlo "
			 << "a masodik sorainak szamaval!" << endl;
		return Matrix();
	}
	Matrix eredmeny(a.sz\orokszama, b.oszlopokszama);
	for (int i = 0; i < a.sorokszama; i++) {
		for (int j = 0; j < b.oszlopokszama; j++) {
			for (int k = 0; k < a.oszlopokszama; k++) {
				eredmeny.elemek[i][j] += a.elemek[i][k] * b.elemek[k][j];
			}
		}
	}
	return eredmeny;
}

Matrix operator/(const Matrix& a, const Matrix& b) {
	if (a.sorokszama != b.sorokszama || a.oszlopokszama != b.oszlopokszama) {
		cout << "Hiba: a matrixok merete kulonbozik!" << endl;
		return Matrix();
	}
	Matrix eredmeny(a.sorokszama, a.oszlopokszama);
	for (int i = 0; i < a.sorokszama; i++) {
		for (int j = 0; j < a.oszlopokszama; j++) {
			if (b.elemek[i][j] == 0) {
				cout << "Hiba: osztas nullaval!" << endl;
				return Matrix();
			}
			eredmeny.elemek[i][j] = a.elemek[i][j] / b.elemek[i][j];
		}
	}
	return eredmeny;
}

bool operator<(const Matrix& a, const Matrix& b) {
	return a.osszeg() < b.osszeg();
}

bool operator>(const Matrix& a, const Matrix& b) {
	return b < a;
}

bool operator<=(const Matrix& a, const Matrix& b) {
	return !(a > b);
}

bool operator>=(const Matrix& a, const Matrix& b) {
	return !(a < b);
}

bool operator==(const Matrix& a, const Matrix& b) {
	if (a.sorokszama != b.sorokszama || a.oszlopokszama != b.oszlopokszama) {
		return false;
	}
	for (int i = 0; i < a.sorokszama; i++) {
		for (int j = 0; j < a.oszlopokszama; j++) {
			if (a.elemek[i][j] != b.elemek[i][j]) {
				return false;
			}
		}
	}
	return true;
}

bool operator!=(const Matrix& a, const Matrix& b) {
	return !(a == b);
}
*/

// ======================================================
// =============== Member operators only ================
// ======================================================

Matrix& Matrix::operator=(const Matrix& masik) {
	if (this != &masik) {
		felszabadit();                       // free the old array
		sorokszama = masik.sorokszama;
		oszlopokszama = masik.oszlopokszama;
		lefoglal();                          // allocate a new one
		for (int i = 0; i < sorokszama; i++) {
			for (int j = 0; j < oszlopokszama; j++) {
				elemek[i][j] = masik.elemek[i][j];
			}
		}
	}
	return *this;
}

Matrix& Matrix::operator+=(const Matrix& masik) {
	*this = *this + masik;
	return *this;
}

Matrix& Matrix::operator-=(const Matrix& masik) {
	*this = *this - masik;
	return *this;
}

Matrix& Matrix::operator*=(const Matrix& masik) {
	*this = *this * masik;
	return *this;
}

Matrix& Matrix::operator/=(const Matrix& masik) {
	*this = *this / masik;
	return *this;
}

// ++M : M + I (add 1 to every element of the main diagonal)
Matrix& Matrix::operator++() {
	for (int i = 0; i < sorokszama && i < oszlopokszama; i++) {
		elemek[i][i] += 1;
	}
	return *this;
}

// M++ : save the OLD matrix, M + I, return the OLD matrix
Matrix Matrix::operator++(int) {
	Matrix regi(*this);
	++(*this);
	return regi;
}

// --M : M - I
Matrix& Matrix::operator--() {
	for (int i = 0; i < sorokszama && i < oszlopokszama; i++) {
		elemek[i][i] -= 1;
	}
	return *this;
}

// M--
Matrix Matrix::operator--(int) {
	Matrix regi(*this);
	--(*this);
	return regi;
}

// ======================================================
// =============== Indexing operator ====================
// ======================================================

// M[i] returns the i-th row, so M[i][j] is the element
double* Matrix::operator[](int i) {
	return elemek[i];
}

const double* Matrix::operator[](int i) const {
	return elemek[i];
}

// ======================================================
// =============== Reading and printing =================
// ======================================================

ostream& operator<<(ostream& ki, const Matrix& m) {
	for (int i = 0; i < m.sorokszama; i++) {
		for (int j = 0; j < m.oszlopokszama; j++) {
			ki << m.elemek[i][j] << "\t";
		}
		ki << endl;
	}
	return ki;
}

// reads: number of rows, number of columns, then the elements row by row
istream& operator>>(istream& be, Matrix& m) {
	m.felszabadit();
	be >> m.sorokszama >> m.oszlopokszama;
	m.lefoglal();
	for (int i = 0; i < m.sorokszama; i++) {
		for (int j = 0; j < m.oszlopokszama; j++) {
			be >> m.elemek[i][j];
		}
	}
	return be;
}