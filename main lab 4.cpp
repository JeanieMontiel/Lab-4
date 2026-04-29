#include <iostream>
#include <cmath>
#include <exception>
using namespace std;
 
// Custom exception class that returns an error message when division by zero is attempted
class DivisionByZero : public exception
{
public:
    const char* what() const noexcept override
    {
        return "DivisionByZero: Cannot divide a fraction by zero.";
    }
};
 
// Fraction class — stores numerator/denominator, both always non-negative
class Fraction
{
private:
    int numerator;
    int denominator;
 
public:
 
    // Constructor — abs() ensures values are non-negative; defaults to 0/1
    Fraction(int num = 0, int den = 1)
    {
        numerator   = abs(num);
        denominator = abs(den);
 
        if (denominator == 0)
        {
            cout << "Warning: denominator cannot be 0 -- setting to 1.\n";
            denominator = 1;
        }
    }
 
    // Subtraction: a/b - c/d = (a*d - c*b)/(b*d); returns 0/1 if result is negative
    const Fraction operator-(const Fraction& other) const
    {
        int newNum = (numerator * other.denominator)
                   - (other.numerator * denominator);
        int newDen = denominator * other.denominator;
 
        if (newNum < 0)
            return Fraction(0, 1);
 
        return Fraction(newNum, newDen);
    }
 
    // Division: multiplies by the reciprocal; throws DivisionByZero if dividing by zero
    const Fraction operator/(const Fraction& other) const
    {
        if (other.numerator == 0)
            throw DivisionByZero();
 
        int newNum = numerator   * other.denominator;
        int newDen = denominator * other.numerator;
 
        return Fraction(newNum, newDen);
    }
 
    // Multiplication Frac*Frac: (a/b)*(c/d) = (a*c)/(b*d) — member function
    const Fraction operator*(const Fraction& other) const
    {
        int newNum = numerator   * other.numerator;
        int newDen = denominator * other.denominator;
        return Fraction(newNum, newDen);
    }
 
    // Multiplication Frac*int — member function since left operand is a Fraction
    const Fraction operator*(int n) const
    {
        return Fraction(numerator * abs(n), denominator);
    }
 
    // Multiplication int*Frac — nonmember friend since left operand is an int, not a Fraction
    friend const Fraction operator*(int n, const Fraction& frac);
 
    // Equality: uses cross-multiplication (a*d == b*c) so unreduced fractions still compare correctly
    bool operator==(const Fraction& other) const
    {
        return (numerator * other.denominator)
            == (other.numerator * denominator);
    }
 
    // Assignment — must be a member; uses 'this' pointer to guard against self-assignment
    const Fraction& operator=(const Fraction& other)
    {
        if (this != &other)
        {
            numerator   = other.numerator;
            denominator = other.denominator;
        }
        return *this;
    }
 
    // << and >> must be nonmember friends since the left operand is a stream, not a Fraction
    friend ostream& operator<<(ostream& out, const Fraction& frac);
    friend istream& operator>>(istream& in, Fraction& frac);
 
}; // end class Fraction
 
 
// 'friend' does not appear in the definitions, only in the class prototypes above
 
const Fraction operator*(int n, const Fraction& frac)
{
    return Fraction(abs(n) * frac.numerator, frac.denominator);
}
 
ostream& operator<<(ostream& out, const Fraction& frac)
{
    out << frac.numerator << "/" << frac.denominator;
    return out;
}
 
istream& operator>>(istream& in, Fraction& frac)
{
    cout << "  Enter numerator  : ";
    in >> frac.numerator;
 
    cout << "  Enter denominator: ";
    in >> frac.denominator;
 
    frac.numerator   = abs(frac.numerator);
    frac.denominator = abs(frac.denominator);
 
    if (frac.denominator == 0)
    {
        cout << "  Warning: denominator cannot be 0 -- setting to 1.\n";
        frac.denominator = 1;
    }
 
    return in;
}
 
 
int main()
{
    // Test constructor and <<
    Fraction f1(3, 4);
    Fraction f2(1, 2);
    Fraction f3;
    cout << "f1 = " << f1 << "\n";
    cout << "f2 = " << f2 << "\n";
    cout << "f3 = " << f3 << "\n";
 
    // Test assignment =
    Fraction f4;
    f4 = f1;
    cout << "f4 = f1 => " << f4 << "\n";
    f4 = f4;
    cout << "f4 = f4 (self) => " << f4 << "\n";
 
    // Test subtraction -
    cout << f1 << " - " << f2 << " = " << (f1 - f2) << "\n";
    cout << f2 << " - " << f1 << " = " << (f2 - f1) << " (clamped to 0/1)\n";
 
    // Test division /
    cout << f1 << " / " << f2 << " = " << (f1 / f2) << "\n";
    try
    {
        Fraction zero(0, 1);
        Fraction bad = f1 / zero;
    }
    catch (const DivisionByZero& e)
    {
        cout << "Caught: " << e.what() << "\n";
    }
 
    // Test multiplication * (all three versions)
    cout << f1 << " * " << f2 << " = " << (f1 * f2) << " (Frac * Frac)\n";
    cout << f1 << " * 2 = "            << (f1 * 2)  << " (Frac * int)\n";
    cout << "3 * " << f2 << " = "      << (3 * f2)  << " (int * Frac)\n";
 
    // Test equality ==
    Fraction f5(2, 4);
    cout << f2 << " == " << f5 << " => " << (f2 == f5 ? "true" : "false") << "\n";
    cout << f1 << " == " << f2 << " => " << (f1 == f2 ? "true" : "false") << "\n";
 
    // Test >>
    Fraction f6;
    cout << "Enter a fraction:\n";
    cin >> f6;
    cout << "You entered: " << f6 << "\n";
 
    return 0;
}