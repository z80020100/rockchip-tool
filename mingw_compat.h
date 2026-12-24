#ifndef _MINGW_COMPAT_H
#define _MINGW_COMPAT_H

#ifdef __MINGW32__

#include <errno.h>
#include <io.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// MinGW has no <err.h>.
__attribute__(( noreturn, format( gnu_printf, 2, 3 ) ))
inline void err( int status, const char* format, ... )
{
    int     saved_errno = errno;
    va_list args;

    va_start( args, format );
    vfprintf( stderr, format, args );
    va_end( args );

    fprintf( stderr, ": %s\n", strerror( saved_errno ) );
    exit( status );
}


__attribute__(( noreturn, format( gnu_printf, 2, 3 ) ))
inline void errx( int status, const char* format, ... )
{
    va_list args;

    va_start( args, format );
    vfprintf( stderr, format, args );
    va_end( args );

    fputc( '\n', stderr );
    exit( status );
}


// mkdir() on Windows takes no mode and can report EACCES for the root of a drive.
inline int mkdir( const char* path, int )
{
    int ret = mkdir( path );

    if( ret != 0 && errno == EACCES && access( path, F_OK ) == 0 )
        errno = EEXIST;

    return ret;
}

#else

#include <err.h>

#endif  // __MINGW32__

#endif
