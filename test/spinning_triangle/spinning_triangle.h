#ifndef SPINNING_TRIANGLE_H
#define SPINNING_TRIANGLE_H

#ifdef _USRDLL
#define API __declspec(dllexport)
#else
#define API __declspec(dllimport)
#endif

API void test();

#endif // SPINNING_TRIANGLE_H