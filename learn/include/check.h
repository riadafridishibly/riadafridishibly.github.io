/* Checks for the hidden tests of course exercises
   (layouts/_shortcodes/exercise.html). A test file includes this header,
   declares the functions it tests and calls them from main:

       #include "check.h"

       int gcd(int a, int b);

       int main(void)
       {
           TEST("gcd of 12 and 18");
           CHECK_INT(gcd(12, 18), 6);
           CHECK_INT(gcd(18, 12), 6);

           TEST("gcd with 1");
           CHECK_INT(gcd(7, 1), 1);
       }

   TEST starts a test; it passes if none of its checks fail. Checks don't
   stop the test, so a test can report several failures. Results go to the
   page through the learn.report import (assets/learn/runner-worker.js), not
   stdout, so whatever the reader's code prints doesn't get in the way.

   The page knows the tests from the TEST("...") calls in the file, so it can
   list them before they run; use string literals there.

   CHECK(cond)                      cond is true
   CHECK_INT(actual, expected)      integers are equal
   CHECK_NEAR(actual, expected, tol)  |actual - expected| <= tol
   CHECK_CLOSE(actual, expected, rel) |actual - expected| <= rel * |expected|
   CHECK_STR(actual, expected)      strings are equal (actual may be NULL)
   FAIL(fmt, ...)                   fails with a printf-style message */

#ifndef LEARN_CHECK_H
#define LEARN_CHECK_H

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

__attribute__((import_module("learn"), import_name("report")))
void learn_report_(int kind, const char *text);

enum { LEARN_TEST_, LEARN_FAIL_, LEARN_DONE_ };

__attribute__((unused)) static void learn_test_(const char *name)
{
    learn_report_(LEARN_TEST_, name);
}

__attribute__((unused, format(printf, 1, 2))) static void learn_fail_(const char *fmt, ...)
{
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    learn_report_(LEARN_FAIL_, buf);
}

#define TEST(name) learn_test_(name)
#define FAIL(...) learn_fail_(__VA_ARGS__)

#define CHECK(cond) \
    do { if (!(cond)) learn_fail_("%s is false", #cond); } while (0)

#define CHECK_INT(actual, expected) do { \
    long long a_ = (actual), e_ = (expected); \
    if (a_ != e_) learn_fail_("%s is %lld; expected %lld", #actual, a_, e_); \
} while (0)

#define CHECK_NEAR(actual, expected, tol) do { \
    double a_ = (actual), e_ = (expected), t_ = (tol); \
    if (!(fabs(a_ - e_) <= t_)) \
        learn_fail_("%s is %.10g; expected %.10g (within %g)", #actual, a_, e_, t_); \
} while (0)

#define CHECK_CLOSE(actual, expected, rel) do { \
    double a_ = (actual), e_ = (expected), r_ = (rel); \
    if (!(fabs(a_ - e_) <= r_ * fabs(e_))) \
        learn_fail_("%s is %.10g; expected %.10g (within %g%%)", #actual, a_, e_, r_ * 100); \
} while (0)

#define CHECK_STR(actual, expected) do { \
    const char *a_ = (actual), *e_ = (expected); \
    if (!a_) learn_fail_("%s is NULL; expected \"%s\"", #actual, e_); \
    else if (strcmp(a_, e_) != 0) learn_fail_("%s is \"%s\"; expected \"%s\"", #actual, a_, e_); \
} while (0)

/* The test file's main runs inside this one, which reports when it returns.
   If the reader's code calls exit() or crashes, that report never comes, and
   the page blames the test that was running. */
int learn_tests_main_(void);

int main(void)
{
    learn_tests_main_();
    learn_report_(LEARN_DONE_, "");
    return 0;
}

#define main learn_tests_main_

/* Test files often leave out "return 0;" at the end of main. */
#pragma clang diagnostic ignored "-Wreturn-type"

#endif
