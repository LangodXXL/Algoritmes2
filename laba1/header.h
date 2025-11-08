#ifndef HEADER_H
#define HEADER_H

#include <limits.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdarg.h>

void has_finite_representation(int base, int count, ...);
bool is_finite_fraction(double fraction, int base);

#endif