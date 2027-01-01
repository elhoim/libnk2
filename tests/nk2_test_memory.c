/*
 * Memory allocation functions for testing
 *
 * Copyright (C) 2009-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#define __USE_GNU
#include <dlfcn.h>
#undef __USE_GNU
#endif

#include "nk2_test_memory.h"

#if defined( HAVE_NK2_TEST_MEMORY )

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <unistd.h>

static void *(*nk2_test_real_malloc)(size_t) = NULL;
int nk2_test_malloc_attempts_before_fail     = -1;

/* Custom malloc for testing memory error cases
 * Note this function might fail if compiled with optimization
 * Returns a pointer to newly allocated data or NULL
 */
void *malloc(
       size_t size )
{
	void *ptr = NULL;

	if( nk2_test_real_malloc == NULL )
	{
		nk2_test_real_malloc = dlsym(
		                        RTLD_NEXT,
		                        "malloc" );

		if( nk2_test_real_malloc == NULL )
		{
			return( NULL );
		}
	}
	if( nk2_test_malloc_attempts_before_fail == 0 )
	{
		nk2_test_malloc_attempts_before_fail = -1;

		return( NULL );
	}
	else if( nk2_test_malloc_attempts_before_fail > 0 )
	{
		nk2_test_malloc_attempts_before_fail--;
	}
	ptr = nk2_test_real_malloc(
	       size );

	return( ptr );
}

static void *(*nk2_test_real_memcpy)(void *, const void *, size_t) = NULL;
int nk2_test_memcpy_attempts_before_fail                           = -1;

/* Custom memcpy for testing memory error cases
 * Note this function might fail if compiled with optimization and as a shared library
 * Returns a pointer to newly allocated data or NULL
 */
void *memcpy(
       void *destination,
       const void *source,
       size_t size )
{
	if( nk2_test_real_memcpy == NULL )
	{
		nk2_test_real_memcpy = dlsym(
		                        RTLD_NEXT,
		                        "memcpy" );

		if( nk2_test_real_memcpy == NULL )
		{
			return( NULL );
		}
	}
	if( nk2_test_memcpy_attempts_before_fail == 0 )
	{
		nk2_test_memcpy_attempts_before_fail = -1;

		return( NULL );
	}
	else if( nk2_test_memcpy_attempts_before_fail > 0 )
	{
		nk2_test_memcpy_attempts_before_fail--;
	}
	destination = nk2_test_real_memcpy(
	               destination,
	               source,
	               size );

	return( destination );
}

static void *(*nk2_test_real_memset)(void *, int, size_t) = NULL;
int nk2_test_memset_attempts_before_fail                  = -1;

/* Custom memset for testing memory error cases
 * Note this function might fail if compiled with optimization and as a shared library
 * Returns a pointer to newly allocated data or NULL
 */
void *memset(
       void *ptr,
       int constant,
       size_t size )
{
	if( nk2_test_real_memset == NULL )
	{
		nk2_test_real_memset = dlsym(
		                        RTLD_NEXT,
		                        "memset" );

		if( nk2_test_real_memset == NULL )
		{
			return( NULL );
		}
	}
	if( nk2_test_memset_attempts_before_fail == 0 )
	{
		nk2_test_memset_attempts_before_fail = -1;

		return( NULL );
	}
	else if( nk2_test_memset_attempts_before_fail > 0 )
	{
		nk2_test_memset_attempts_before_fail--;
	}
	ptr = nk2_test_real_memset(
	       ptr,
	       constant,
	       size );

	return( ptr );
}

static void *(*nk2_test_real_realloc)(void *, size_t) = NULL;
int nk2_test_realloc_attempts_before_fail             = -1;

/* Custom realloc for testing memory error cases
 * Note this function might fail if compiled with optimization
 * Returns a pointer to reallocated data or NULL
 */
void *realloc(
       void *ptr,
       size_t size )
{
	if( nk2_test_real_realloc == NULL )
	{
		nk2_test_real_realloc = dlsym(
		                         RTLD_NEXT,
		                         "realloc" );

		if( nk2_test_real_realloc == NULL )
		{
			return( NULL );
		}
	}
	if( nk2_test_realloc_attempts_before_fail == 0 )
	{
		nk2_test_realloc_attempts_before_fail = -1;

		return( NULL );
	}
	else if( nk2_test_realloc_attempts_before_fail > 0 )
	{
		nk2_test_realloc_attempts_before_fail--;
	}
	ptr = nk2_test_real_realloc(
	       ptr,
	       size );

	return( ptr );
}

static ssize_t (*nk2_test_real_write)(int, const void *, size_t) = NULL;
int nk2_test_write_attempts_before_fail = -1;

/* Custom write for testing write error cases
 * Returns the number of bytes written or -1 on error
 */
ssize_t write(
         int file_descriptor,
         const void *buffer,
         size_t size )
{
	if( nk2_test_real_write == NULL )
	{
		nk2_test_real_write = dlsym(
		                       RTLD_NEXT,
		                       "write" );

		if( nk2_test_real_write == NULL )
		{
			return( -1 );
		}
	}
	if( nk2_test_write_attempts_before_fail == 0 )
	{
		nk2_test_write_attempts_before_fail = -1;

		errno = EIO;

		return( -1 );
	}
	else if( nk2_test_write_attempts_before_fail > 0 )
	{
		nk2_test_write_attempts_before_fail--;
	}
	return( nk2_test_real_write(
	         file_descriptor,
	         buffer,
	         size ) );
}

static int (*nk2_test_real_close)(int) = NULL;
int nk2_test_close_attempts_before_fail = -1;

/* Custom close for testing close error cases
 * Returns 0 if successful or -1 on error
 * Note that the file descriptor remains open when the failure is simulated
 */
int close(
     int file_descriptor )
{
	if( nk2_test_real_close == NULL )
	{
		nk2_test_real_close = dlsym(
		                       RTLD_NEXT,
		                       "close" );

		if( nk2_test_real_close == NULL )
		{
			return( -1 );
		}
	}
	if( nk2_test_close_attempts_before_fail == 0 )
	{
		nk2_test_close_attempts_before_fail = -1;

		errno = EIO;

		return( -1 );
	}
	else if( nk2_test_close_attempts_before_fail > 0 )
	{
		nk2_test_close_attempts_before_fail--;
	}
	return( nk2_test_real_close(
	         file_descriptor ) );
}

static int (*nk2_test_real_fclose)(FILE *) = NULL;
int nk2_test_fclose_attempts_before_fail = -1;

/* Custom fclose for testing fclose error cases
 * Returns 0 if successful or EOF on error
 * Note that the stream remains open when the failure is simulated
 */
int fclose(
     FILE *stream )
{
	if( nk2_test_real_fclose == NULL )
	{
		nk2_test_real_fclose = dlsym(
		                        RTLD_NEXT,
		                        "fclose" );

		if( nk2_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( nk2_test_fclose_attempts_before_fail == 0 )
	{
		nk2_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( nk2_test_fclose_attempts_before_fail > 0 )
	{
		nk2_test_fclose_attempts_before_fail--;
	}
	return( nk2_test_real_fclose(
	         stream ) );
}

static int (*nk2_test_real_setvbuf)(FILE *, char *, int, size_t) = NULL;
int nk2_test_setvbuf_attempts_before_fail = -1;

/* Custom setvbuf for testing setvbuf error cases
 * Returns 0 if successful or a non-zero value on error
 */
int setvbuf(
     FILE *stream,
     char *buffer,
     int mode,
     size_t size )
{
	if( nk2_test_real_setvbuf == NULL )
	{
		nk2_test_real_setvbuf = dlsym(
		                         RTLD_NEXT,
		                         "setvbuf" );

		if( nk2_test_real_setvbuf == NULL )
		{
			return( -1 );
		}
	}
	if( nk2_test_setvbuf_attempts_before_fail == 0 )
	{
		nk2_test_setvbuf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( nk2_test_setvbuf_attempts_before_fail > 0 )
	{
		nk2_test_setvbuf_attempts_before_fail--;
	}
	return( nk2_test_real_setvbuf(
	         stream,
	         buffer,
	         mode,
	         size ) );
}

static void (*(*nk2_test_real_signal)(int, void (*)(int)))(int) = NULL;
int nk2_test_signal_attempts_before_fail = -1;

/* Custom signal for testing signal error cases
 * Returns the previous signal handler or SIG_ERR on error
 */
void (*signal(
       int signal_number,
       void (*signal_handler)(int) ))(int)
{
	if( nk2_test_real_signal == NULL )
	{
		nk2_test_real_signal = dlsym(
		                        RTLD_NEXT,
		                        "signal" );

		if( nk2_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( nk2_test_signal_attempts_before_fail == 0 )
	{
		nk2_test_signal_attempts_before_fail = -1;

		return( SIG_ERR );
	}
	else if( nk2_test_signal_attempts_before_fail > 0 )
	{
		nk2_test_signal_attempts_before_fail--;
	}
	return( nk2_test_real_signal(
	         signal_number,
	         signal_handler ) );
}

#endif /* defined( HAVE_NK2_TEST_MEMORY ) */

