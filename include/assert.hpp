#ifndef ASSERT_HPP
#define ASSERT_HPP

#include <cstdlib>
#include <cstdio>

void assertCall(const char *file, unsigned int line, const char *func, const char *expr);
void where(const char *file, unsigned int line, const char *func);
#ifdef NDEBUG
#define assert(...) ((void)0)
#else
#define assert(...) (void)((!!(__VA_ARGS__)) || (assertCall(__FILE__, __LINE__, __func__, #__VA_ARGS__), 0))
#endif

#endif // !ASSERT_HPP
