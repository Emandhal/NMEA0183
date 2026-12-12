/*!*****************************************************************************
 * @file    UnitTest.h
 * @brief   Tiny unit test helpers for the drivers (no dependency, C99 and C++)
 * @details Each test is a console program: it prints the checks and returns a non
 * zero code when one failed. Build and run all of them with 'build_tests.py'
 ******************************************************************************/
#ifndef UNITTEST_H_INC
#define UNITTEST_H_INC

#include <stdio.h>

#ifndef ERR_ERROR_Get
#  define ERR_ERROR_Get(error)  (error) //!< Without USE_ERROR_CONTEXT, the error has no context
#endif

static int Fails = 0; //!< Count of failed checks

//! Check a condition, the message (printf format) tells what is checked
#define CHECK(cond, ...) do { if (!(cond)) { ++Fails; printf("  FAIL: "); printf(__VA_ARGS__); printf("\n"); } else { printf("  ok  : "); printf(__VA_ARGS__); printf("\n"); } } while (0)

#endif /* UNITTEST_H_INC */
