#include "libasm.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>

#define GREEN "\033[0;32m"
#define RED "\033[0;31m"
#define BLUE "\033[0;34m"
#define YELLOW "\033[1;33m"
#define RESET "\033[0m"

void print_test_header(const char *test_name) {
    printf("\n" BLUE "=== %s ===" RESET "\n", test_name);
}

void compare_results(const char *func, const char *input, long result1, long result2) {
    if (result1 == result2) {
        printf(GREEN "✓" RESET " %s(%s): %ld == %ld\n", func, input, result1, result2);
    } else {
        printf(RED "✗" RESET " %s(%s): %ld != %ld\n", func, input, result1, result2);
    }
}

void test_strlen() {
    print_test_header("ft_strlen tests");
    
    char *tests[] = {
        "",
        "a",
        "hello",
        "hello world",
        "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua.",
        "String with\ttabs\nand\nnewlines",
        "String with special chars: àáâãäåæçèéêëìíîïðñòóôõö",
        "1234567890123456789012345678901234567890123456789012345678901234567890",
        NULL
    };
    
    for (int i = 0; tests[i] != NULL; i++) {
        size_t ft_result = ft_strlen(tests[i]);
        size_t std_result = strlen(tests[i]);
        
        printf("String: \"%s\"\n", tests[i][0] ? tests[i] : "(empty)");
        compare_results("ft_strlen", tests[i], ft_result, std_result);
    }
}

void test_strcpy() {
    print_test_header("ft_strcpy tests");
    
    char *tests[] = {
        "",
        "a",
        "hello",
        "hello world",
        "String with\ttabs\nand\nnewlines",
        "Very long string to test strcpy with longer content that might cause issues",
        NULL
    };
    
    for (int i = 0; tests[i] != NULL; i++) {
        char ft_dst[1000] = {0};
        char std_dst[1000] = {0};
        
        char *ft_ret = ft_strcpy(ft_dst, tests[i]);
        char *std_ret = strcpy(std_dst, tests[i]);
        
        printf("Source: \"%s\"\n", tests[i][0] ? tests[i] : "(empty)");
        
        if (strcmp(ft_dst, std_dst) == 0 && ft_ret == ft_dst && std_ret == std_dst) {
            printf(GREEN "✓" RESET " ft_strcpy: dest=\"%s\", return=dest\n", ft_dst);
        } else {
            printf(RED "✗" RESET " ft_strcpy: dest=\"%s\" vs \"%s\"\n", ft_dst, std_dst);
        }
    }
}

void test_strcmp() {
    print_test_header("ft_strcmp tests");
    
    struct {
        char *s1, *s2;
    } tests[] = {
        {"", ""},
        {"a", "a"},
        {"a", "b"},
        {"b", "a"},
        {"abc", "abc"},
        {"abc", "abd"},
        {"abd", "abc"},
        {"hello", "hello"},
        {"hello", "world"},
        {"world", "hello"},
        {"", "a"},
        {"a", ""},
        {"abc", "abcd"},
        {"abcd", "abc"},
        {"Hello", "hello"},
        {"test123", "test124"},
        {"same", "same"},
        {NULL, NULL}
    };
    
    for (int i = 0; tests[i].s1 != NULL; i++) {
        int ft_result = ft_strcmp(tests[i].s1, tests[i].s2);
        int std_result = strcmp(tests[i].s1, tests[i].s2);
        
        int ft_sign = (ft_result > 0) - (ft_result < 0);
        int std_sign = (std_result > 0) - (std_result < 0);
        
        printf("Compare: \"%s\" vs \"%s\"\n", tests[i].s1, tests[i].s2);
        
        if (ft_sign == std_sign) {
            printf(GREEN "✓" RESET " ft_strcmp: %d (sign: %d) == %d (sign: %d)\n", 
                   ft_result, ft_sign, std_result, std_sign);
        } else {
            printf(RED "✗" RESET " ft_strcmp: %d (sign: %d) != %d (sign: %d)\n", 
                   ft_result, ft_sign, std_result, std_sign);
        }
    }
}

void test_write() {
    print_test_header("ft_write tests");
    
    printf("Testing normal write:\n");
    errno = 0;
    ssize_t ft_ret1 = ft_write(1, "Hello from ft_write\n", 20);
    int ft_errno1 = errno;
    
    errno = 0;
    ssize_t std_ret1 = write(1, "Hello from write\n", 17);
    int std_errno1 = errno;
    
    printf("ft_write(1, msg, 20): %zd, errno: %d\n", ft_ret1, ft_errno1);
    printf("write(1, msg, 17): %zd, errno: %d\n", std_ret1, std_errno1);
    
    printf("\nTesting write with size 0:\n");
    errno = 0;
    ssize_t ft_ret2 = ft_write(1, "test", 0);
    int ft_errno2 = errno;
    
    errno = 0;
    ssize_t std_ret2 = write(1, "test", 0);
    int std_errno2 = errno;
    
    printf("ft_write(1, \"test\", 0): %zd, errno: %d\n", ft_ret2, ft_errno2);
    printf("write(1, \"test\", 0): %zd, errno: %d\n", std_ret2, std_errno2);
    
    printf("\nTesting write with invalid fd:\n");
    errno = 0;
    ssize_t ft_ret3 = ft_write(-1, "test", 4);
    int ft_errno3 = errno;
    
    errno = 0;
    ssize_t std_ret3 = write(-1, "test", 4);
    int std_errno3 = errno;
    
    printf("ft_write(-1, \"test\", 4): %zd, errno: %d (%s)\n", ft_ret3, ft_errno3, strerror(ft_errno3));
    printf("write(-1, \"test\", 4): %zd, errno: %d (%s)\n", std_ret3, std_errno3, strerror(std_errno3));
    
    printf("\nTesting write with closed fd:\n");
    int temp_fd = open("/tmp/test_libasm", O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (temp_fd != -1) {
        close(temp_fd);
        
        errno = 0;
        ssize_t ft_ret4 = ft_write(temp_fd, "test", 4);
        int ft_errno4 = errno;
        
        errno = 0;
        ssize_t std_ret4 = write(temp_fd, "test", 4);
        int std_errno4 = errno;
        
        printf("ft_write(closed_fd, \"test\", 4): %zd, errno: %d (%s)\n", ft_ret4, ft_errno4, strerror(ft_errno4));
        printf("write(closed_fd, \"test\", 4): %zd, errno: %d (%s)\n", std_ret4, std_errno4, strerror(std_errno4));
        
        unlink("/tmp/test_libasm");
    }
}

void test_read() {
    print_test_header("ft_read tests");
    
    char ft_buffer[100];
    char std_buffer[100];
    
    printf("Testing read with size 0:\n");
    errno = 0;
    ssize_t ft_ret1 = ft_read(0, ft_buffer, 0);
    int ft_errno1 = errno;
    
    errno = 0;
    ssize_t std_ret1 = read(0, std_buffer, 0);
    int std_errno1 = errno;
    
    printf("ft_read(0, buffer, 0): %zd, errno: %d\n", ft_ret1, ft_errno1);
    printf("read(0, buffer, 0): %zd, errno: %d\n", std_ret1, std_errno1);
    
    printf("\nTesting read with invalid fd:\n");
    errno = 0;
    ssize_t ft_ret2 = ft_read(-1, ft_buffer, 10);
    int ft_errno2 = errno;
    
    errno = 0;
    ssize_t std_ret2 = read(-1, std_buffer, 10);
    int std_errno2 = errno;
    
    printf("ft_read(-1, buffer, 10): %zd, errno: %d (%s)\n", ft_ret2, ft_errno2, strerror(ft_errno2));
    printf("read(-1, buffer, 10): %zd, errno: %d (%s)\n", std_ret2, std_errno2, strerror(std_errno2));
    
    printf("\nTesting read from file:\n");
    int temp_fd = open("/tmp/test_libasm_read", O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (temp_fd != -1) {
        write(temp_fd, "Hello World!", 12);
        close(temp_fd);
        
        temp_fd = open("/tmp/test_libasm_read", O_RDONLY);
        if (temp_fd != -1) {
            errno = 0;
            ssize_t ft_ret3 = ft_read(temp_fd, ft_buffer, 5);
            ft_buffer[ft_ret3] = '\0';
            int ft_errno3 = errno;
            
            lseek(temp_fd, 0, SEEK_SET);
            errno = 0;
            ssize_t std_ret3 = read(temp_fd, std_buffer, 5);
            std_buffer[std_ret3] = '\0';
            int std_errno3 = errno;
            
            printf("ft_read(file, buffer, 5): %zd, errno: %d, data: \"%s\"\n", ft_ret3, ft_errno3, ft_buffer);
            printf("read(file, buffer, 5): %zd, errno: %d, data: \"%s\"\n", std_ret3, std_errno3, std_buffer);
            
            close(temp_fd);
        }
        unlink("/tmp/test_libasm_read");
    }
}

void test_strdup() {
    print_test_header("ft_strdup tests");
    
    char *tests[] = {
        "",
        "a",
        "hello",
        "hello world",
        "Very long string to test strdup with longer content that might cause issues if memory allocation fails",
        "String with special chars: àáâãäåæçèéêëìíîïðñòóôõö",
        NULL
    };
    
    for (int i = 0; tests[i] != NULL; i++) {
        errno = 0;
        char *ft_result = ft_strdup(tests[i]);
        int ft_errno = errno;
        
        errno = 0;
        char *std_result = strdup(tests[i]);
        int std_errno = errno;
        
        printf("Source: \"%s\"\n", tests[i][0] ? tests[i] : "(empty)");
        
        if (ft_result && std_result) {
            if (strcmp(ft_result, std_result) == 0) {
                printf(GREEN "✓" RESET " ft_strdup: \"%s\" (ptr: %p), errno: %d\n", ft_result, ft_result, ft_errno);
                printf(GREEN "✓" RESET " strdup: \"%s\" (ptr: %p), errno: %d\n", std_result, std_result, std_errno);
            } else {
                printf(RED "✗" RESET " ft_strdup: \"%s\" vs strdup: \"%s\"\n", ft_result, std_result);
            }
        } else if (!ft_result && !std_result) {
            printf(GREEN "✓" RESET " Both returned NULL, ft_errno: %d, std_errno: %d\n", ft_errno, std_errno);
        } else {
            printf(RED "✗" RESET " ft_strdup: %p, strdup: %p\n", ft_result, std_result);
        }
        
        free(ft_result);
        free(std_result);
    }
    
    printf("\nTesting strdup with NULL:\n");
    errno = 0;
    char *ft_null = ft_strdup(NULL);
    int ft_errno_null = errno;
    
    printf("ft_strdup(NULL): %p, errno: %d (%s)\n", ft_null, ft_errno_null, strerror(ft_errno_null));
}

void test_edge_cases() {
    print_test_header("Edge cases and stress tests");
    
    printf("Testing very long string (1000 chars):\n");
    char *long_str = malloc(1001);
    memset(long_str, 'A', 1000);
    long_str[1000] = '\0';
    
    size_t ft_len = ft_strlen(long_str);
    size_t std_len = strlen(long_str);
    
    if (ft_len == std_len) {
        printf(GREEN "✓" RESET " Long string length: %zu\n", ft_len);
    } else {
        printf(RED "✗" RESET " Long string: ft_strlen=%zu, strlen=%zu\n", ft_len, std_len);
    }
    
    char *ft_dup_long = ft_strdup(long_str);
    if (ft_dup_long && strcmp(ft_dup_long, long_str) == 0) {
        printf(GREEN "✓" RESET " Long string strdup successful\n");
    } else {
        printf(RED "✗" RESET " Long string strdup failed\n");
    }
    
    free(long_str);
    free(ft_dup_long);
    
    printf("\nTesting strings with null bytes (strlen should stop at first \\0):\n");
    char test_null[] = {'h', 'e', 'l', 'l', 'o', '\0', 'w', 'o', 'r', 'l', 'd', '\0'};
    size_t ft_null_len = ft_strlen(test_null);
    size_t std_null_len = strlen(test_null);
    
    if (ft_null_len == std_null_len) {
        printf(GREEN "✓" RESET " Null byte handling: %zu\n", ft_null_len);
    } else {
        printf(RED "✗" RESET " Null byte: ft_strlen=%zu, strlen=%zu\n", ft_null_len, std_null_len);
    }
}

int main(void) {
    printf(YELLOW "LibASM - Comprehensive Test Suite\n" RESET);
    printf("Testing all functions against standard library implementations\n");
    
    test_strlen();
    test_strcpy();
    test_strcmp();
    test_write();
    test_read();
    test_strdup();
    test_edge_cases();
    
    printf(BLUE "\n=== Test Summary ===" RESET "\n");
    printf("All major functions and edge cases tested!\n");
    printf("Green ✓ = Test passed\n");
    printf("Red ✗ = Test failed\n");
    
    return 0;
}