#include <stdarg.h>
#include <stdint.h>

#define OUTPORT 0x10000000

int printf(const char *format, ...)
{
	va_list ap;
	va_start(ap, format);

	const char *p = format;
	while (*p) {
		if (*p == '%') {
			p++;
			if (*p == 's') {
				char *s = va_arg(ap, char*);
				while (*s != 0) {
					*((volatile uint32_t*)OUTPORT) = *(s++);
				}
			} else if (*p == 'c') {
				char c = (char)va_arg(ap, int);
				*((volatile uint32_t*)OUTPORT) = c;
			} else if (*p == '%') {
				*((volatile uint32_t*)OUTPORT) = '%';
			}
			// Add more formats here if needed
		} else {
			*((volatile uint32_t*)OUTPORT) = *p;
		}
		p++;
	}

	va_end(ap);
	return 0;
}
