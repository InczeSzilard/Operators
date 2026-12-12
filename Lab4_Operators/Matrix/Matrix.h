#pragma once
#include <iostream>
using namespace std;

class Matrix {
private:
	int sorokszama;
	int oszlopokszama;
	double** elemek;

	void lefoglal();
	void felszabadit();
	double osszeg() const;

public:
	Matrix(int sorokszama = 0, int oszlopokszama = 0);
	Matrix(const Matrix& masik);
	~Matrix();

	int getSorokSzama() { return sorokszama; }
	int getOszlopokSzama() { return oszlopokszama; }

	// ===== Arithmetic and comparison operators: MEMBER version =====
	Matrix operator+(const Matrix& masik) const;
	Matrix operator-(const Matrix& masik) const;
	Matrix operator*(const Matrix& masik) const;
	Matrix operator/(const Matrix& masik) const;

	bool operator<(const Matrix& masik) const;
	bool operator>(const Matrix& masik) const;
	bool operator<=(const Matrix& masik) const;
	bool operator>=(const Matrix& masik) const;
	bool operator==(const Matrix& masik) const;
	bool operator!=(const Matrix& masik) const;

	// ===== Arithmetic and comparison operators: FRIEND version (in comment) =====
	// friend Matrix operator+(const Matrix& a, const Matrix& b);
	// friend Matrix operator-(const Matrix& a, const Matrix& b);
	// friend Matrix operator*(const Matrix& a, const Matrix& b);
	// friend Matrix operator/(const Matrix& a, const Matrix& b);
	//
	// friend bool operator<(const Matrix& a, const Matrix& b);
	// friend bool operator>(const Matrix& a, const Matrix& b);
	// friend bool operator<=(const Matrix& a, const Matrix& b);
	// friend bool operator>=(const Matrix& a, const Matrix& b);
	// friend bool operator==(const Matrix& a, const Matrix& b);
	// friend bool operator!=(const Matrix& a, const Matrix& b);

	// ===== Member operators only =====
	Matrix& operator=(const Matrix& masik);
	Matrix& operator+=(const Matrix& masik);
	Matrix& operator-=(const Matrix& masik);
	Matrix& operator*=(const Matrix& masik);
	Matrix& operator/=(const Matrix& masik);

	Matrix& operator++();      // ++M : M + I
	Matrix operator++(int);    // M++
	Matrix& operator--();      // --M : M - I
	Matrix operator--(int);    // M--

	// ===== Indexing operator: M[i][j] =====
	double* operator[](int i);
	const double* operator[](int i) const;

	// ===== Reading and printing =====
	friend ostream& operator<<(ostream& ki, const Matrix& m);
	friend istream& operator>>(istream& be, Matrix& m);
};

