#include "ft_printf.h"
#include <assert.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static int saved_stdout;
static FILE *capture;

static void start_capture(void)
{
    fflush(stdout);
    saved_stdout = dup(STDOUT_FILENO);
    capture = tmpfile();
    assert(saved_stdout >= 0 && capture != NULL);
    assert(dup2(fileno(capture), STDOUT_FILENO) >= 0);
}

static void expect_output(const char *expected, int result)
{
    char actual[512];
    size_t count;

    assert(dup2(saved_stdout, STDOUT_FILENO) >= 0);
    close(saved_stdout);
    rewind(capture);
    count = fread(actual, 1, sizeof(actual), capture);
    fclose(capture);
    assert(count == strlen(expected));
    assert(memcmp(actual, expected, count) == 0);
    assert(result == (int)count);
}

int main(void)
{
    char expected[512];
    int result;
    int n = 42;
    char *null_string = NULL;
    const char *invalid = "%";

    snprintf(expected, sizeof(expected), "%s: %d %u %x %X %c %%\n",
        "42", INT_MIN, UINT_MAX, 42u, 255u, 'Z');
    start_capture();
    result = ft_printf("%s: %d %u %x %X %c %%\n",
        "42", INT_MIN, UINT_MAX, 42u, 255u, 'Z');
    expect_output(expected, result);
    puts("PASS: mixed specifiers and integer boundaries");

    snprintf(expected, sizeof(expected), "%p %i", (void *)&n, -7);
    start_capture();
    result = ft_printf("%p %i", (void *)&n, -7);
    expect_output(expected, result);
    puts("PASS: pointer followed by another argument");

    start_capture();
    result = ft_printf("%s %p", null_string, (void *)NULL);
    expect_output("(null) 0x0", result);
    puts("PASS: null string and pointer");

    start_capture();
    result = ft_printf("%c%s", 0, "A");
    assert(dup2(saved_stdout, STDOUT_FILENO) >= 0);
    close(saved_stdout);
    rewind(capture);
    assert(fgetc(capture) == 0 && fgetc(capture) == 'A');
    assert(fgetc(capture) == EOF && result == 2);
    fclose(capture);
    puts("PASS: embedded NUL and exact byte count");

    start_capture();
    result = ft_printf(invalid, 0);
    assert(result == -1);
    assert(dup2(saved_stdout, STDOUT_FILENO) >= 0);
    close(saved_stdout);
    fclose(capture);
    puts("PASS: invalid/trailing format safely rejected");

    fflush(stdout);
    saved_stdout = dup(STDOUT_FILENO);
    int fd = open("/dev/null", O_RDONLY);
    assert(fd >= 0 && dup2(fd, STDOUT_FILENO) >= 0);
    close(fd);
    result = ft_printf("write error");
    assert(dup2(saved_stdout, STDOUT_FILENO) >= 0);
    close(saved_stdout);
    assert(result == -1);
    puts("PASS: write error propagation");
    puts("All 6 printf regression tests passed.");
    return 0;
}
