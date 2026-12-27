/*
 * SPDX-License-Identifier: MIT
 *
 * For a build of neptune_umd without meson (natemu's tools/windows-driver):
 * the one function of u_printf.c that ralloc.c needs, so that the driver
 * does not take in the rest of Mesa's printf code.
 */
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>

size_t u_printf_length(const char *fmt, va_list ap);

size_t
u_printf_length(const char *fmt, va_list ap)
{
   return (size_t)vsnprintf(NULL, 0, fmt, ap);
}
