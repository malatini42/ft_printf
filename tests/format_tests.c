#include "../project/includes/ft_printf.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int checks;
static int saved;
static FILE *capture;

static void require(int ok, int line)
{
	if (!ok)
	{
		fprintf(stderr, "Format regression at line %d, case %d\n", line, checks + 1);
		exit(1);
	}
}

#define REQUIRE(ok) require((ok), __LINE__)

static void compare(const char *expected, int length, int result, int line)
{
	char actual[1024];

	require(length >= 0 && length < (int)sizeof(actual), line);
	require(result == length && lseek(1, 0, SEEK_CUR) == length, line);
	require(lseek(1, 0, SEEK_SET) == 0, line);
	require(read(1, actual, length) == length, line);
	require(memcmp(actual, expected, length) == 0, line);
	require(lseek(1, 0, SEEK_SET) == 0, line);
	++checks;
}

#define COMPARE(...) do { \
	char expected[1024]; \
	int length = snprintf(expected, sizeof(expected), __VA_ARGS__); \
	compare(expected, length, ft_printf(__VA_ARGS__), __LINE__); \
} while (0)

static void dynamic_formats(void)
{
	const int widths[] = {-257, -12, -1, 0, 1, 6, 12, 129, 300};
	const int precisions[] = {-4, -1, 0, 1, 3, 10, 130};
	const int values[] = {INT_MIN, -42, -1, 0, 1, 42, INT_MAX};
	size_t i;
	size_t j;
	size_t k;

	for (i = 0; i < sizeof(widths) / sizeof(*widths); ++i)
	{
		int width = widths[i];
		COMPARE("[%*c]%%", width, 0);
		COMPARE("|%*p|", width, (void *)&saved);
		for (j = 0; j < sizeof(precisions) / sizeof(*precisions); ++j)
		{
			int precision = precisions[j];
			COMPARE("[%*.*s]", width, precision, "A long sentence");
			for (k = 0; k < sizeof(values) / sizeof(*values); ++k)
			{
				int n = values[k];
				COMPARE("%+*.*d", width, precision, n);
				COMPARE("% *.*i", width, precision, n);
				COMPARE("%*.*u", width, precision, (unsigned int)n);
				COMPARE("%#*.*x", width, precision, (unsigned int)n);
				COMPARE("%#*.*X", width, precision, (unsigned int)n);
			}
		}
	}
}

static void error_cases(void)
{
	REQUIRE(ft_printf(NULL) == -1);
	REQUIRE(ft_printf("%") == -1);
	REQUIRE(ft_printf("%q followed by d") == -1);
	REQUIRE(ft_printf("%2147483648u", 1u) == -1);
	REQUIRE(ft_printf("%.2147483648s", "hello") == -1);
	REQUIRE(ft_printf("%*d", INT_MIN, 1) == -1);
	REQUIRE(ft_printf("%+.*i", INT_MAX, 42) == -1);
	REQUIRE(ft_printf("!%*s", INT_MAX, "s") == -1);
	REQUIRE(ft_printf("!%*d", INT_MAX, 7) == -1);
	REQUIRE(close(1) == 0);
	REQUIRE(ft_printf("no output") == -1);
	REQUIRE(ft_printf("%#08x", 42u) == -1);
	REQUIRE(ft_printf("%300s", "fail") == -1);
	REQUIRE(dup2(saved, 1) == 1);
}

int main(void)
{
	const char raw[] = {'4', '2'};

	saved = dup(1);
	capture = tmpfile();
	REQUIRE(saved >= 0 && capture != NULL);
	REQUIRE(dup2(fileno(capture), 1) == 1);
	dynamic_formats();
	COMPARE("%.2s", raw);
	COMPARE("%c%c%+08d|%#010x|%%|%s", 0, 255, INT_MIN, UINT_MAX, "fin");
	COMPARE("%*.*s%*d%%%-*X", -10, 3, "abcdef", 9, -17, 7, 42u);
	COMPARE("%#.0x|%.0d|%+.0i", 0u, 0, 0);
	COMPARE("%-5c%5c", 0, 0);
	compare("", 0, ft_printf(""), __LINE__);
	compare("+7", 2, ft_printf("%+ d", 7), __LINE__);
	compare("42", 2, ft_printf("%#u", 42u), __LINE__);
	compare("42  ", 4, ft_printf("%-04d", 42), __LINE__);
	compare("  42", 4, ft_printf("%04.1d", 42), __LINE__);
	compare("(null)", 6, ft_printf("%s", (char *)NULL), __LINE__);
	compare("(null)", 6, ft_printf("%.6s", (char *)NULL), __LINE__);
#ifdef __APPLE__
	compare("(nu", 3, ft_printf("%.3s", (char *)NULL), __LINE__);
	compare("0x0", 3, ft_printf("%p", (void *)NULL), __LINE__);
#else
	compare("", 0, ft_printf("%.3s", (char *)NULL), __LINE__);
	compare("(nil)", 5, ft_printf("%p", (void *)NULL), __LINE__);
#endif
	error_cases();
	close(saved);
	fclose(capture);
	printf("%d byte comparisons and error checks passed.\n", checks);
	return 0;
}
