/*!*****************************************************************************
 * @file    NMEA0183_TestHelpers.h
 * @brief   Helpers of the NMEA0183 tests (ported from the CppUnitTest assertions of the Visual Studio project)
 * @details Test functions are registered at start-up by TEST_METHOD() and run by RunAllTests()
 ******************************************************************************/
#ifndef NMEA0183_TESTHELPERS_H_INC
#define NMEA0183_TESTHELPERS_H_INC

#include <math.h>

//! Check that 'act' equals 'exp' (same order as Assert::AreEqual of CppUnitTest)
#define CHECKEQ(exp, act, msg)         CHECK((exp) == (act), "%s", msg)
//! Check that 'act' is at 'tol' of 'exp'
#define CHECKNEAR(exp, act, tol, msg)  CHECK(fabs((double)(exp) - (double)(act)) <= (double)(tol), "%s", msg)

typedef void (*TestFunction)(void);

//! Registration of a test function (linked list built by the static constructors)
struct TestRegistrar
{
  const char* Name; TestFunction Function; TestRegistrar* Next;
  static TestRegistrar*& Head(void) { static TestRegistrar* head = 0; return head; }
  TestRegistrar(const char* name, TestFunction function) : Name(name), Function(function), Next(0)
  {
    TestRegistrar** p = &Head();
    while (*p != 0) p = &(*p)->Next; // Keep the order of declaration
    *p = this;
  }
};

//! Run all the registered tests, returns a non zero value if a check failed
static int RunAllTests(void)
{
  for (TestRegistrar* t = TestRegistrar::Head(); t != 0; t = t->Next)
  {
    printf("[%s]\n", t->Name);
    t->Function();
  }
  return Fails != 0;
}

#endif /* NMEA0183_TESTHELPERS_H_INC */
