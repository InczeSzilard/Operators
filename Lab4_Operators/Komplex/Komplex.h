#pragma once
#include<iostream>
using namespace std;

class Komplex {
private:
	double re;
	double im;
public:
	Komplex(double re = 0, double m = 0);
	Komplex(const Komplex& masik);
	~Komplex();

	double getRe() const { return re; }
	double getIm() const { return im; }
	void setRe() { this->re = re; }
	void setIm() { this->im = im; }

	void print() const;

	// ===== Arithmetic and comparison operators: MEMBER version =====
	Komplex operator+(const Komplex& masik) const;
	Komplex operator-(const Komplex& masik) const;
	Komplex operator*(const Komplex& masik) const;
	Komplex operator/(const Komplex& masik) const;

	bool operator<(const Komplex& masik) const;
	bool operator>(const Komplex& masik) const;
	bool operator<=(const Komplex& masik) const;
	bool operator>=(const Komplex& masik) const;
	bool operator==(const Komplex& masik) const;
	bool operator!=(const Komplex& masik) const;

	// ===== Arithmetic and comparison operators: FRIEND version (in comment) =====
	// friend Komplex operator+(const Komplex& a, const Komplex& b);
	// friend Komplex operator-(const Komplex& a, const Komplex& b);
	// friend Komplex operator*(const Komplex& a, const Komplex& b);
	// friend Komplex operator/(const Komplex& a, const Komplex& b);
	//
	// friend bool operator<(const Komplex& a, const Komplex& b);
	// friend bool operator>(const Komplex& a, const Komplex& b);
	// friend bool operator<=(const Komplex& a, const Komplex& b);
	// friend bool operator>=(const Komplex& a, const Komplex& b);
	// friend bool operator==(const Komplex& a, const Komplex& b);
	// friend bool operator!=(const Komplex& a, const Komplex& b);

	// ===== Member operators only =====
	Komplex& operator=(const Komplex& masik);
	Komplex& operator+=(const Komplex& masik);
	Komplex& operator-=(const Komplex& masik);
	Komplex& operator*=(const Komplex& masik);
	Komplex& operator/=(const Komplex& masik);

	Komplex& operator++();       // ++z  (real part + 1)
	Komplex operator++(int);     // z++
	Komplex& operator--();       // --z  (real part - 1)
	Komplex operator--(int);     // z--

	// ===== Type conversion operator: Komplex -> double (the modulus) =====
	explicit operator double() const;

	// ===== Friend functions: modulus and conjugate =====
	friend double modulusz(const Komplex& z);
	friend Komplex konjugalt(const Komplex& z);

	// ===== Reading and printing =====
	friend ostream& operator<<(ostream& ki, const Komplex& z);
	friend istream& operator>>(istream& be, Komplex& z);
};
