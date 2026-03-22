#include <stdlib.h>
#include <stdint.h>

size_t my_strlen(const char *s) {
	size_t i;
	for(i = 0; s[i] != '\0'; i++);
	return i;
}

char *my_strncpy(char *dst, const char *src, size_t sz) {
	size_t ssrc = my_strlen(src);
	size_t max = (ssrc < sz) ? ssrc : sz;
	for(size_t i = 0; i < max; i++)
		dst[i] = src[i];
	return dst;
}

char *my_strncat(char *dst, const char *src, size_t sz) {
	size_t ssrc = my_strlen(src), offset = my_strlen(dst);
	size_t max = (ssrc < sz) ? ssrc : sz;
	for(size_t i = 0; i < max; i++)
		dst[offset + i] = src[i];
	return dst;
}

