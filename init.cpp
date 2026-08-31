/* ************************************************************************** */
/*                                                                            */
/*   init.cpp - test suite for libasm functions                             */
/*                                                                            */
/* ************************************************************************** */

#include "libasm.h"
#include <iostream>
#include <cstring>
#include <cstdlib>
#include <unistd.h>
#include <fcntl.h>

static int runned = 0;
static int failed = 0;

static void check(const char *name, bool passed)
{
    runned++;
    if (passed)
        std::cout << "[PASS] " << name << std::endl;
    else
    {
        failed++;
        std::cout << "[FAIL] " << name << std::endl;
    }
}

static void test_strlen()
{
    const char *cases[] = {"", "a", "hello", "hello world", "1234567890"};
    int n = 5;

    for (int i = 0; i < n; i++)
        check("ft_strlen", ft_strlen(cases[i]) == strlen(cases[i]));
}

static void test_strcmp()
{
    check("ft_strcmp equal", ft_strcmp("abc", "abc") == strcmp("abc", "abc"));
    check("ft_strcmp less", (ft_strcmp("abc", "abd") < 0) == (strcmp("abc", "abd") < 0));
    check("ft_strcmp greater", (ft_strcmp("abd", "abc") > 0) == (strcmp("abd", "abc") > 0));
    check("ft_strcmp empty", ft_strcmp("", "") == strcmp("", ""));
    check("ft_strcmp prefix", (ft_strcmp("ab", "abc") < 0) == (strcmp("ab", "abc") < 0));
}

static void test_strcpy()
{
    char dst1[32];
    char dst2[32];
    char *ret1 = ft_strcpy(dst1, "hello world");
    char *ret2 = strcpy(dst2, "hello world");

    check("ft_strcpy content", ft_strcmp(dst1, dst2) == 0);
    check("ft_strcpy return value", ret1 == dst1);
    (void)ret2;

    char dst3[8];
    char *ret3 = ft_strcpy(dst3, "");
    check("ft_strcpy empty content", strcmp(dst3, "") == 0);
    check("ft_strcpy empty return", ret3 == dst3);
}

static void test_strdup()
{
    const char *src = "test string";
    char *dup = static_cast<char *>(ft_strdup(src));

    check("ft_strdup not null", dup != NULL);
    check("ft_strdup content", dup != NULL && ft_strcmp(dup, src) == 0);
    check("ft_strdup different pointer", static_cast<void *>(dup) != static_cast<const void *>(src));
    free(dup);

    char *empty_dup = static_cast<char *>(ft_strdup(""));
    check("ft_strdup empty content", empty_dup != NULL && ft_strcmp(empty_dup, "") == 0);
    free(empty_dup);
}

static void test_write()
{
    const char *path = "/tmp/ft_write_test.txt";
    const char *msg = "hello ft_write";
    size_t len = ft_strlen(msg);

    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    ssize_t ret = ft_write(fd, msg, len);
    close(fd);

    check("ft_write return value", ret == static_cast<ssize_t>(len));

    fd = open(path, O_RDONLY);
    char buf[64] = {0};
    read(fd, buf, len);
    close(fd);
    unlink(path);

    check("ft_write content", strncmp(buf, msg, len) == 0);
}

int main()
{
    std::cout << "=== libasm test suite ===" << std::endl;

    test_strlen();
    test_strcmp();
    test_strcpy();
    test_strdup();
    test_write();

    std::cout << "===========================" << std::endl;
    std::cout << "Tests run: " << runned << std::endl;
    std::cout << "Tests failed: " << failed << std::endl;

    if (failed == 0)
        std::cout << "RESULT: OK" << std::endl;
    else
        std::cout << "RESULT: FAILURE" << std::endl;

    return failed == 0 ? 0 : 1;
}
