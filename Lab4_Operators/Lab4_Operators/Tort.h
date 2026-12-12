#pragma once
#include<iostream>
using namespace std;

class Tort {
private:
	int szamlalo;
	int nevezo;
public:
	Tort(int szamlalo=0, int nevezo=1);
	Tort(const Tort& masik);
	~Tort();

	int getSzamalao() const{ return szamlalo; }
	int getNevezo() const { return nevezo; }

	Tort osszead(const Tort& masik) const;
	Tort kivon(const Tort& masik) const;
	Tort szoroz(const Tort& masik) const;
	Tort oszt(const Tort& masik) const;

	static int lnko(int a, int b);
	Tort egyszerusites() const;
	Tort forditott() const;
	bool egyenlo(const Tort& masik) const;
	void print() const;

	// ===== Arithmetic and comparison operators: MEMBER version =====
	Tort operator+(const Tort& masik) const;
	Tort operator-(const Tort& masik) const;
	Tort operator*(const Tort& masik) const;
	Tort operator/(const Tort& masik) const;

	bool operator<(const Tort& masik) const;
	bool operator>(const Tort& masik) const;
	bool operator<=(const Tort& masik) const;
	bool operator>=(const Tort& masik) const;
	bool operator==(const Tort& masik) const;
	bool operator!=(const Tort& masik) const;

	// ===== Arithmetic and comparison operators: FRIEND version (in comment) =====
	// friend Tort operator+(const Tort& a, const Tort& b);
	// friend Tort operator-(const Tort& a, const Tort& b);
	// friend Tort operator*(const Tort& a, const Tort& b);
	// friend Tort operator/(const Tort& a, const Tort& b);
	//
	// friend bool operator<(const Tort& a, const Tort& b);
	// friend bool operator>(const Tort& a, const Tort& b);
	// friend bool operator<=(const Tort& a, const Tort& b);
	// friend bool operator>=(const Tort& a, const Tort& b);
	// friend bool operator==(const Tort& a, const Tort& b);
	// friend bool operator!=(const Tort& a, const Tort& b);

	// ===== Member operators only =====
	Tort& operator = (const Tort& masik);
	Tort& operator += (const Tort& masik);
	Tort& operator -= (const Tort& masik);
	Tort& operator *= (const Tort& masik);
	Tort& operator /= (const Tort& masik);

	Tort& operator++();
	Tort& operator++(int);
	Tort& operator--();
	Tort& operator--(int);

	// ===== Type conversion operator =====
	explicit operator double()const;	

	// ===== Reading and printing (only friend is possible) =====
	friend ostream& operator<<(ostream& ki, const Tort& t);
	friend istream& operator>>(istream& be, Tort& t);
};