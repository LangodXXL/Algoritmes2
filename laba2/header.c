#include "header.h"
#include <errno.h>
#ifdef __APPLE__
    static const char *error_messages[] = {
        "Success",
        "Operation not permitted",
        "No such file or directory",
        "No such process",
        "Interrupted system call",
        "Input/output error",
        "Device not configured",
    };
#elif __linux__
    static const char *error_messages[] = {
        "Success",
        "Operation not permitted", 
        "No such file or directory",
        "No such process",
        "Interrupted system call",
        "Input/output error",
        "No such device or address",
    };
#else
    #error "Unsupported operating system"
#endif



void *memchr(const void *str, int c, size_t n) {
    const unsigned char *p = str;
    unsigned char uc = (unsigned char)c;
    
    for (size_t i = 0; i < n; i++) {
        if (p[i] == uc) {
            return (void *)(p + i);
        }
    }
    
    return NULL;
}


int memcmp(const void *str1, const void *str2, size_t n) {
    const unsigned char *p1 = str1;
    const unsigned char *p2 = str2;

    for (int i = 0; i < n; i++) {
        if (p1[i] < p2[i]) return -1;
        if (p1[i] > p2[i]) return 1;
    }

    return 0;
}


void *memcpy(void *dest, const void *src, size_t n) {
    unsigned char *d = dest;
    const unsigned char *s = src;
    
    for (size_t i = 0; i < n; i++) {
        d[i] = s[i];
    }
    
    return dest;
}

void *memset(void *str, int c, size_t n) {
    unsigned char *s = str;
    unsigned char num = (unsigned char)c;
    
    for (size_t i = 0; i < n; i++) {
        s[i] = num;
    }
    
    return str;
}


char *strncat(char *dest, const char *src, size_t n) {
    char *end = dest;

    while (*end != '\0') {
        end++;
    }

    while (*src != '\0' && n > 0) {
        *end++ = *src++;
        n--;
    }
    *end = '\0';
    return dest;
}


char *strchr(const char *str, int c) {
    const char *res = str;

    while (*res != '\0') {
        if (*res == c) return (char *)res;
        res++;
    }

    return NULL;
}

int strncmp(const char *str1, const char *str2, size_t n) {
    const char *s1 = str1;
    const char *s2 = str2;

    while (*s1 != '\0' && *s2 != '\0' && n > 0) {
        if (*s1 < *s2) return -1;
        if (*s1 > *s2) return 1;
        n--;
        s1++;
        s2++;
    }
    return 0;
}



char *strncpy(char *dest, const char *src, size_t n) {
    unsigned char *d = dest;
    const unsigned char *s = src;
    
    for (int i = 0; i < n && s[i] != '\0'; i++) {
        d[i] = s[i];
    }
    
    return dest;
}


size_t strcspn(const char *str1, const char *str2) {
    const char *p1 = str1;
    
    while (*p1 != '\0') {
        const char *p2 = str2;
        while (*p2 != '\0') {
            if (*p1 == *p2) {
                return p1 - str1;
            }
            p2++;
        }
        p1++;
    }
    
    return p1 - str1;
}



char *strerror(int errnum) {
    if (errnum < 0 || errnum >= sizeof(error_messages) / sizeof(error_messages[0])) {
        return "Unknown error";
    }
    
    return (char *)error_messages[errnum];
}


size_t strlen(const char *str) {
    int i = 0;
    while (str[i] != '\0') {
        i++;
    }
    return i;
}


char *strpbrk(const char *str1, const char *str2) {
    const char *s1 = str1;
    
    while (*s1 != '\0') {
        const char *s2 = str2;
        while (*s2 != '\0') {
            if (*s1 == *s2) {
                return (char *)s1;
            }
            s2++;
        }
        s1++;
    }
    
    return NULL;
}


char *strrchr(const char *str, int c) {
    const char *last = NULL;
    unsigned char uc = (unsigned char)c;
    
    while (*str != '\0') {
        if (*str == uc) {
            last = str;
        }
        str++;
    }
    
    return (char *)last;
}


char *strstr(const char *haystack, const char *needle) {
    if (*needle == '\0') {
        return (char *)haystack;
    }
    
    while (*haystack != '\0') {
        const char *h = haystack;
        const char *n = needle;
        
        while (*h != '\0' && *n != '\0' && *h == *n) {
            h++;
            n++;
        }
        
        if (*n == '\0') {
            return (char *)haystack;
        }
        
        haystack++;
    }
    
    return NULL;
}

char *strtok(char *str, const char *delim) {
    static char *save_ptr = NULL;
    char *token_start;
    
    if (str != NULL) {
        save_ptr = str;
    }
    
    while (*save_ptr != '\0' && strchr(delim, *save_ptr) != NULL) {
        save_ptr++;
    }
    
    if (*save_ptr == '\0') {
        return NULL;
    }
    
    token_start = save_ptr;
    
    while (*save_ptr != '\0' && strchr(delim, *save_ptr) == NULL) {
        save_ptr++;
    }
    
    if (*save_ptr != '\0') {
        *save_ptr = '\0';
        save_ptr++;
    }
    
    return token_start;
}