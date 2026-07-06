// Include test_Fixed.hpp in the Makefile.
// Add run_Fixed_tests() to your main.

#ifndef TEST_FIXED_HPP
#define TEST_FIXED_HPP

#include "Fixed.hpp"
#include <iostream>
#include <sstream>
#include <cmath>
#include <string>

static int tf_total_tests = 0;
static int tf_passed_tests = 0;

static void tf_pass(const char* msg)
{
    ++tf_total_tests;
    ++tf_passed_tests;
    std::cout << "[OK] " << msg << '\n';
}

static void tf_fail(const char* msg)
{
    ++tf_total_tests;
    std::cout << "[FAIL] " << msg << '\n';
}

static void tf_expectEqInt(int a, int b, const char* msg)
{
    if (a == b)
        tf_pass(msg);
    else {
        tf_fail(msg);
        std::cout << "  got " << a << " expected " << b << '\n';
    }
}

static void tf_expectAlmost(float a, float b, float eps, const char* msg)
{
    double diff = a - b;
    if (diff < 0)
        diff = -diff;
    if (diff <= eps)
        tf_pass(msg);
    else {
        tf_fail(msg);
        std::cout << "  got " << a << " expected " << b << " (eps=" << eps << ")\n";
    }
}

static void run_Fixed_tests()
{
    /* reset counters */
    tf_total_tests = 0;
    tf_passed_tests = 0;

    const float EPS = 1e-3f;

    // constructors
    {
        Fixed d;
        tf_expectEqInt(d.getRawBits(), 0, "default ctor raw == 0");
        tf_expectEqInt(d.toInt(), 0, "default ctor toInt == 0");
        tf_expectAlmost(d.toFloat(), 0.0f, EPS, "default ctor toFloat == 0");
    }

    {
        Fixed i(5);
        tf_expectEqInt(i.toInt(), 5, "int ctor toInt == 5");
        tf_expectEqInt(i.getRawBits(), (5 << 8), "int ctor raw == 5 << frac");
    }

    {
        Fixed f(5.25f);
        tf_expectAlmost(f.toFloat(), 5.25f, 1e-2f, "float ctor preserves approx value");
    }

    // copy / assign
    {
        Fixed a(3.5f);
        Fixed b(a);
        tf_expectAlmost(b.toFloat(), a.toFloat(), EPS, "copy ctor copies value");
        Fixed c;
        c = a;
        tf_expectAlmost(c.toFloat(), a.toFloat(), EPS, "operator= copies value");
    }

    // get/set raw
    {
        Fixed x;
        x.setRawBits(12345);
        tf_expectEqInt(x.getRawBits(), 12345, "set/get rawBits");
        tf_expectAlmost(x.toFloat(), 12345.0f / (1 << 8), EPS, "toFloat uses rawBits");
    }

    // arithmetic
    {
        Fixed a(2.5f);
        Fixed b(1.25f);
        Fixed sum = a + b;
        tf_expectAlmost(sum.toFloat(), 3.75f, 1e-2f, "operator+");
        Fixed diff = a - b;
        tf_expectAlmost(diff.toFloat(), 1.25f, 1e-2f, "operator-");
        Fixed prod = a * b;
        tf_expectAlmost(prod.toFloat(), 3.125f, 1e-2f, "operator*");
        Fixed quot = a / b;
        tf_expectAlmost(quot.toFloat(), 2.0f, 1e-2f, "operator/");
    }

    // comparisons
    {
        Fixed a(1.5f);
        Fixed b(2.0f);
        if (a < b) tf_pass("operator< works"); else tf_fail("operator<");
        if (b > a) tf_pass("operator> works"); else tf_fail("operator>");
        if (a <= a) tf_pass("operator<= works"); else tf_fail("operator<=");
        if (b >= b) tf_pass("operator>= works"); else tf_fail("operator>=");
        if (!(a == b)) tf_pass("operator== works for unequal"); else tf_fail("operator==");
        if (a != b) tf_pass("operator!= works for unequal"); else tf_fail("operator!=");
    }

    // increments / decrements (raw increments by 1 -> value changes by 1 / 256)
    {
        Fixed a(0.0f);
        int raw_before = a.getRawBits();
        Fixed pre = ++a;
        tf_expectEqInt(a.getRawBits(), raw_before + 1, "pre-increment increases raw by 1");
        tf_expectEqInt(pre.getRawBits(), a.getRawBits(), "pre-increment returns new value");
        Fixed post = a++;
        tf_expectEqInt(post.getRawBits(), a.getRawBits() - 1, "post-increment returns old value");
        --a;
		Fixed predec = a;
        tf_expectEqInt(predec.getRawBits(), a.getRawBits(), "pre-decrement decreases raw by 1");
 
		Fixed postdec = a--;
        tf_expectEqInt(postdec.getRawBits(), a.getRawBits() + 1, "post-decrement returns old value");
    }

    // min / max (non-const and const)
    {
        Fixed a(4.0f);
        Fixed b(7.0f);
        Fixed& m1 = Fixed::min(a, b);
        if (&m1 == &a) tf_pass("min(non-const) returns reference to smaller"); else tf_fail("min(non-const) reference");
        const Fixed ca(10.0f);
        const Fixed cb(2.0f);
        const Fixed& m2 = Fixed::min(ca, cb);
        if (&m2 == &cb) tf_pass("min(const) returns reference to smaller"); else tf_fail("min(const) reference");

        Fixed& M1 = Fixed::max(a, b);
        if (&M1 == &b) tf_pass("max(non-const) returns reference to larger"); else tf_fail("max(non-const) reference");
        const Fixed& M2 = Fixed::max(ca, cb);
        if (&M2 == &ca) tf_pass("max(const) returns reference to larger"); else tf_fail("max(const) reference");
    }

    // operator<<
    {
        Fixed f(3.75f);
        std::ostringstream oss;
        oss << f;
        std::string s = oss.str();
        std::istringstream iss(s);
        float parsed = 0.0f;
        if (iss >> parsed)
            tf_expectAlmost(parsed, f.toFloat(), 1e-2f, "operator<< prints float-like value");
        else
            tf_fail("operator<< output not parseable as float");
    }

    std::cout << "Fixed tests: " << tf_passed_tests << " / " << tf_total_tests << " passed\n\n";
}

#endif