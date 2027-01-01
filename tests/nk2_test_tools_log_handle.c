/*
 * Tools log_handle test program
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
#include <file_stream.h>
#include <memory.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "nk2_test_libcerror.h"
#include "nk2_test_macros.h"
#include "nk2_test_memory.h"
#include "nk2_test_unused.h"

#include "../nk2tools/log_handle.h"

/* Tests the log_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_log_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	log_handle_t *log_handle        = NULL;
	int result                      = 0;

#if defined( HAVE_NK2_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = log_handle_initialize(
	          &log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "log_handle",
	 log_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_free(
	          &log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "log_handle",
	 log_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = log_handle_initialize(
	          NULL,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	log_handle = (log_handle_t *) 0x12345678UL;

	result = log_handle_initialize(
	          &log_handle,
	          &error );

	log_handle = NULL;

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_NK2_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test log_handle_initialize with malloc failing
		 */
		nk2_test_malloc_attempts_before_fail = test_number;

		result = log_handle_initialize(
		          &log_handle,
		          &error );

		if( nk2_test_malloc_attempts_before_fail != -1 )
		{
			nk2_test_malloc_attempts_before_fail = -1;

			if( log_handle != NULL )
			{
				log_handle_free(
				 &log_handle,
				 NULL );
			}
		}
		else
		{
			NK2_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			NK2_TEST_ASSERT_IS_NULL(
			 "log_handle",
			 log_handle );

			NK2_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test log_handle_initialize with memset failing
		 */
		nk2_test_memset_attempts_before_fail = test_number;

		result = log_handle_initialize(
		          &log_handle,
		          &error );

		if( nk2_test_memset_attempts_before_fail != -1 )
		{
			nk2_test_memset_attempts_before_fail = -1;

			if( log_handle != NULL )
			{
				log_handle_free(
				 &log_handle,
				 NULL );
			}
		}
		else
		{
			NK2_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			NK2_TEST_ASSERT_IS_NULL(
			 "log_handle",
			 log_handle );

			NK2_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_NK2_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the log_handle_free function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_log_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	log_handle_t *log_handle = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = log_handle_free(
	          NULL,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = log_handle_initialize(
	          &log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "log_handle",
	 log_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_free(
	          &log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "log_handle",
	 log_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the log_handle_open function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_log_handle_open(
     void )
{
	libcerror_error_t *error = NULL;
	log_handle_t *log_handle = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = log_handle_open(
	          NULL,
	          _SYSTEM_STRING( "log_handle_test.log" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = log_handle_initialize(
	          &log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "log_handle",
	 log_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_open(
	          log_handle,
	          _SYSTEM_STRING( "log_handle_test.log" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_close(
	          log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_free(
	          &log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "log_handle",
	 log_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test opening a file that cannot be opened
	 */
	result = log_handle_initialize(
	          &log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "log_handle",
	 log_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_open(
	          log_handle,
	          _SYSTEM_STRING( "log_handle_test_non_existing_directory/log_handle_test.log" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = log_handle_free(
	          &log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "log_handle",
	 log_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( log_handle != NULL )
	{
		log_handle_close(
		 log_handle,
		 NULL );

		log_handle_free(
		 &log_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the log_handle_close function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_log_handle_close(
     void )
{
	libcerror_error_t *error = NULL;
	log_handle_t *log_handle = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = log_handle_close(
	          NULL,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = log_handle_initialize(
	          &log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "log_handle",
	 log_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test closing a handle without an open stream
	 */
	result = log_handle_close(
	          log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_free(
	          &log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "log_handle",
	 log_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( log_handle != NULL )
	{
		log_handle_close(
		 log_handle,
		 NULL );

		log_handle_free(
		 &log_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the log_handle_printf function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_log_handle_printf(
     void )
{
	uint8_t file_data[ 1024 ];

	uint8_t expected_file_data[ 19 ] = {
		'l', 'o', 'g', '_', 'h', 'a', 'n', 'd', 'l', 'e',
		'_', 't', 'e', 's', 't', ':', ' ', '1', '\n' };

	FILE *log_file_stream       = NULL;
	log_handle_t *log_handle    = NULL;
	libcerror_error_t *error    = NULL;
	size_t number_of_bytes_read = 0;
	int result                  = 0;

	/* Test invocation with a NULL log handle
	 */
	log_handle_printf(
	 NULL,
	 "%s",
	 "log_handle_test.log" );

	/* Test regular cases
	 */
	result = log_handle_initialize(
	          &log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "log_handle",
	 log_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test invocation with a log handle without an open stream
	 */
	log_handle_printf(
	 log_handle,
	 "%s",
	 "log_handle_test.log" );

	result = log_handle_open(
	          log_handle,
	          _SYSTEM_STRING( "log_handle_test.log" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	log_handle_printf(
	 log_handle,
	 "%s: %d\n",
	 "log_handle_test",
	 1 );

	result = log_handle_close(
	          log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_free(
	          &log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "log_handle",
	 log_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the contents of the log file
	 * The log file is opened in append mode hence it may contain the
	 * contents of previous test runs
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	log_file_stream = file_stream_open_wide(
	                   _SYSTEM_STRING( "log_handle_test.log" ),
	                   _SYSTEM_STRING( FILE_STREAM_OPEN_READ ) );
#else
	log_file_stream = file_stream_open(
	                   _SYSTEM_STRING( "log_handle_test.log" ),
	                   FILE_STREAM_OPEN_READ );
#endif

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "log_file_stream",
	 log_file_stream );

	number_of_bytes_read = file_stream_read(
	                        log_file_stream,
	                        file_data,
	                        sizeof( file_data ) );

	NK2_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_bytes_read",
	 (int) number_of_bytes_read,
	 (int) sizeof( expected_file_data ) - 1 );

	result = memory_compare(
	          &( file_data[ number_of_bytes_read - sizeof( expected_file_data ) ] ),
	          expected_file_data,
	          sizeof( expected_file_data ) );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = file_stream_close(
	          log_file_stream );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( log_handle != NULL )
	{
		log_handle_close(
		 log_handle,
		 NULL );

		log_handle_free(
		 &log_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_NK2_TEST_MEMORY )

/* Tests the log_handle_close function with fclose failing
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_log_handle_close_failure(
     void )
{
	libcerror_error_t *error = NULL;
	log_handle_t *log_handle = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = log_handle_initialize(
	          &log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_open(
	          log_handle,
	          _SYSTEM_STRING( "log_handle_test.log" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	nk2_test_fclose_attempts_before_fail = 0;

	result = log_handle_close(
	          log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = log_handle_close(
	          log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = log_handle_free(
	          &log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_NK2_TEST_MEMORY ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc NK2_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] NK2_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc NK2_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] NK2_TEST_ATTRIBUTE_UNUSED )
#endif
{
	NK2_TEST_UNREFERENCED_PARAMETER( argc )
	NK2_TEST_UNREFERENCED_PARAMETER( argv )

	NK2_TEST_RUN(
	 "log_handle_initialize",
	 nk2_test_tools_log_handle_initialize );

	NK2_TEST_RUN(
	 "log_handle_free",
	 nk2_test_tools_log_handle_free );

	NK2_TEST_RUN(
	 "log_handle_open",
	 nk2_test_tools_log_handle_open );

	NK2_TEST_RUN(
	 "log_handle_close",
	 nk2_test_tools_log_handle_close );

	NK2_TEST_RUN(
	 "log_handle_printf",
	 nk2_test_tools_log_handle_printf );

#if defined( HAVE_NK2_TEST_MEMORY )

	NK2_TEST_RUN(
	 "log_handle_close_failure",
	 nk2_test_tools_log_handle_close_failure );

#endif /* defined( HAVE_NK2_TEST_MEMORY ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
