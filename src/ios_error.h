#ifndef IOS_ERROR_H
#define IOS_ERROR_H

#include <stdio.h>

extern __thread FILE* thread_stdin;
extern __thread FILE* thread_stdout;
extern __thread FILE* thread_stderr;

#endif /* IOS_ERROR_H */
