#pragma once

#include <tchar.h>
#include <cstdio>

// Number of failed assertions so far, used for the process exit code.
inline int& FailureCount()
{
    static int count = 0;
    return count;
}

// Active in all configurations. Each expression is evaluated exactly once.
inline void AssertEqual(const long long a, const long long b, const TCHAR* const expr_a, const TCHAR* const expr_b, const TCHAR* const file, const int line)
{
    if (a != b)
    {
        ++FailureCount();
        _tprintf(_T("%s(%d): FAILED %s [%lld] == %s [%lld]\n"), file, line, expr_a, a, expr_b, b);
    }
}

#define ASSERT_EQUAL(expr_a, expr_b) \
            AssertEqual(static_cast<long long>(expr_a), static_cast<long long>(expr_b), _T(#expr_a), _T(#expr_b), _T(__FILE__), __LINE__)

inline const TCHAR* BoolStr(const bool b) { return b ? _T("true") : _T("false"); }
