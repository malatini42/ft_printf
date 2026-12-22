#include "../project/includes/ft_printf.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>

static int calls;
static char bytes[16];
static size_t used;
static int stop_after;

ssize_t test_write(int fd, const void *buf, size_t count)
{
	size_t size;

	if (fd != 1 || ++calls > 10)
		return -1;
	if (calls == 1)
	{
		errno = EINTR;
		return -1;
	}
	if (calls == stop_after)
		return 0;
	size = count > 2 ? 2 : count;
	if (size > sizeof(bytes) - used)
		return -1;
	memcpy(bytes + used, buf, size);
	used += size;
	return size;
}

int main(void)
{
	t_output out = {INT_MAX};

	t_format f = {0};

	f.precision = -1;
	pf_string(&out, &f, "a");
	if (out.count != -1 || calls)
		return 1;
	out.count = INT_MAX;
	pf_text(&out, &f, "a", 1);
	if (out.count != -1 || calls)
		return 1;
	out.count = INT_MAX;
	pf_write(&out, "x", 1);
	if (out.count != -1 || calls)
		return 1;
	if (ft_printf("abcdef%d", 42) != 8 || calls != 5
		|| used != 8 || memcmp(bytes, "abcdef42", 8))
		return 1;
	calls = 0;
	used = 0;
	stop_after = 3;
	if (ft_printf("abcd%08d", 42) != -1 || calls != 3 || used != 2)
		return 1;
	puts("Interrupted, short, stalled and overflowing writes passed.");
	return 0;
}
