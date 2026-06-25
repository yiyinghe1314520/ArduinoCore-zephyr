/*
 * Mock api/itoa.h for unit testing
 */

#ifndef API_ITOA_H
#define API_ITOA_H

#ifdef __cplusplus
extern "C" {
#endif

extern char *itoa(int value, char *string, int radix);
extern char *ltoa(long value, char *string, int radix);
extern char *utoa(unsigned int value, char *string, int radix);
extern char *ultoa(unsigned long value, char *string, int radix);

#ifdef __cplusplus
}
#endif

#endif // API_ITOA_H
