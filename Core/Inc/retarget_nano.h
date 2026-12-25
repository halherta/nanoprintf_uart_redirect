#ifndef RETARGET_H
#define RETARGET_H
int printf(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
#endif