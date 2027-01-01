/*
 * Tools nk2info program test program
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

/* The main function of nk2info is renamed to nk2tools_main by the build of this program
 */
#include <common.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#undef main
#undef wmain

#include "nk2_test_libcerror.h"
#include "nk2_test_macros.h"
#include "nk2_test_memory.h"
#include "nk2_test_unused.h"

#if defined( HAVE_NK2_TEST_MEMORY )
#include <unistd.h>
#endif

#include "../nk2tools/info_handle.h"
#include "../nk2tools/nk2tools_getopt.h"
#include "../nk2tools/nk2tools_libcnotify.h"
#include "../nk2tools/nk2tools_signal.h"

extern info_handle_t *nk2info_info_handle;
extern int nk2info_abort;

void nk2info_signal_handler(
      nk2tools_signal_t signal );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int nk2tools_wmain(
     int argc,
     wchar_t * const argv[] );
#else
int nk2tools_main(
     int argc,
     char * const argv[] );
#endif

/* The source file contains a single item with a boolean record entry
 */
uint8_t nk2_test_tools_nk2info_data1[ 48 ] = {
	/* File header */
	0x0d, 0xf0, 0xad, 0xba, 0x0a, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
	/* Number of record entries and record entry */
	0x01, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x15, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00,
	/* File footer */
	0x0c, 0x00, 0x00, 0x00, 0x87, 0xee, 0x05, 0xd3, 0xde, 0x8a, 0xca, 0x01 };

/* Writes the source file
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_nk2info_write_source_file(
     void )
{
	FILE *file_stream  = NULL;
	size_t write_count = 0;

	file_stream = file_stream_open(
	               "nk2_test_nk2info.nk2",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	write_count = file_stream_write(
	               file_stream,
	               nk2_test_tools_nk2info_data1,
	               48 );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( 0 );
	}
	return( write_count == 48 );
}

/* Runs the main function of nk2info
 * Returns the exit code
 */
int nk2_test_tools_nk2info_run_main(
     void )
{
	system_character_t *arguments[ 3 ] = {
		_SYSTEM_STRING( "nk2info" ),
		_SYSTEM_STRING( "nk2_test_nk2info.nk2" ),
		NULL };

	/* Reset getopt so that the arguments are parsed again
	 */
	optind = 1;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	return( nk2tools_wmain(
	         2,
	         arguments ) );
#else
	return( nk2tools_main(
	         2,
	         arguments ) );
#endif
}

/* Tests the main function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_nk2info_main_function(
     void )
{
	int result = 0;

	/* Initialize test
	 */
	result = nk2_test_tools_nk2info_write_source_file();

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = nk2_test_tools_nk2info_run_main();

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "handle_is_set",
	 ( nk2info_info_handle != NULL ),
	 0 );

	(void) remove(
	        "nk2_test_nk2info.nk2" );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the nk2info_signal_handler function
 * Note that the signal handler closes stdin
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_nk2info_signal_handler(
     void )
{
#if ( !defined( WINAPI ) || defined( __CYGWIN__ ) ) && !defined( __MINGW32__ )
	uint64_t empty_input[ 64 ];
	char output_data[ 512 ];

	libnk2_file_t *input     = NULL;
	size_t read_count        = 0;
#endif
	libcerror_error_t *error = NULL;
	FILE *notify_stream      = NULL;
	int result               = 0;

	/* Initialize test
	 */
	notify_stream = tmpfile();

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = libcnotify_stream_set(
	          notify_stream,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases: without and with a handle
	 */
	nk2info_signal_handler(
	 0 );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "nk2info_abort",
	 nk2info_abort,
	 1 );

/* Closing stdin again is considered an invalid parameter by the Windows C run-time
 */
#if ( !defined( WINAPI ) || defined( __CYGWIN__ ) ) && !defined( __MINGW32__ )
	result = info_handle_initialize(
	          &nk2info_info_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	nk2info_signal_handler(
	 0 );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "nk2info_info_handle->abort",
	 nk2info_info_handle->abort,
	 1 );

	/* Test error case: the handle cannot be signalled to abort
	 * The input does not have an IO handle
	 */
	memory_set(
	 empty_input,
	 0,
	 sizeof( empty_input ) );

	input = nk2info_info_handle->input;

	nk2info_info_handle->input = (libnk2_file_t *) empty_input;

	nk2info_signal_handler(
	 0 );

	nk2info_info_handle->input = input;

	result = file_stream_seek_offset(
	          notify_stream,
	          0,
	          SEEK_SET );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	read_count = file_stream_read(
	              notify_stream,
	              output_data,
	              511 );

	output_data[ read_count ] = 0;

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "message",
	 narrow_string_search_string(
	  output_data,
	  "nk2info_signal_handler: unable to signal info handle to abort.",
	  read_count ) );

	/* Stdin was closed by the first call, so closing it again fails
	 */
	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "message",
	 narrow_string_search_string(
	  output_data,
	  "nk2info_signal_handler: unable to close stdin.",
	  read_count ) );

#endif /* ( !defined( WINAPI ) || defined( __CYGWIN__ ) ) && !defined( __MINGW32__ ) */

	/* Clean up
	 */
	result = libcnotify_stream_set(
	          NULL,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( nk2info_info_handle != NULL )
	{
		result = info_handle_free(
		          &nk2info_info_handle,
		          &error );

		NK2_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		NK2_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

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
	libcnotify_stream_set(
	 NULL,
	 NULL );

	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	if( nk2info_info_handle != NULL )
	{
		info_handle_free(
		 &nk2info_info_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_NK2_TEST_MEMORY )

/* Runs the main function of nk2info with stdout and stderr redirected into output_data
 * The function of attempts_before_fail fails after test_number calls and
 * has_failed is set to 1 if that call was reached or 0 if not
 * Returns the exit code or -1 on error
 */
int nk2_test_tools_nk2info_run_main_captured(
     int *attempts_before_fail,
     int test_number,
     char *output_data,
     size_t output_data_size,
     int *has_failed )
{
	FILE *output_stream = NULL;
	size_t read_count   = 0;
	int stderr_copy     = -1;
	int stdout_copy     = -1;
	int result          = -1;

	*has_failed = 0;

	output_stream = tmpfile();

	if( output_stream == NULL )
	{
		return( -1 );
	}
	fflush(
	 stdout );

	stdout_copy = dup(
	               1 );
	stderr_copy = dup(
	               2 );

	if( ( stdout_copy != -1 )
	 && ( stderr_copy != -1 )
	 && ( dup2(
	       fileno( output_stream ),
	       1 ) != -1 )
	 && ( dup2(
	       fileno( output_stream ),
	       2 ) != -1 ) )
	{
		*attempts_before_fail = test_number;

		result = nk2_test_tools_nk2info_run_main();

		if( *attempts_before_fail == -1 )
		{
			*has_failed = 1;
		}
		*attempts_before_fail = -1;

		fflush(
		 stdout );
	}
	dup2(
	 stdout_copy,
	 1 );
	dup2(
	 stderr_copy,
	 2 );
	close(
	 stdout_copy );
	close(
	 stderr_copy );

	fseek(
	 output_stream,
	 0,
	 SEEK_SET );

	read_count = file_stream_read(
	              output_stream,
	              output_data,
	              output_data_size - 1 );

	output_data[ read_count ] = 0;

	file_stream_close(
	 output_stream );

	return( result );
}

/* Tests the main function with functions that fail
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_nk2info_main_failures(
     void )
{
	const char *messages[ 5 ] = {
		"Unable to initialize output settings.",
		"Unable to initialize info handle.",
		"Unable to open source file.",
		"Unable to print file information.",
		"Unable to close info handle." };

	/* The index of the hooked function that causes the message
	 */
	int message_hooks[ 5 ] = {
		2, 0, 0, 0, 1 };

	int *attempts_before_fail[ 3 ] = {
		&nk2_test_malloc_attempts_before_fail,
		&nk2_test_memset_attempts_before_fail,
		&nk2_test_setvbuf_attempts_before_fail };

	char output_data[ 4096 ];
	int message_seen[ 5 ];
	int number_of_hits[ 3 ];

	int has_failed    = 0;
	int hook_index    = 0;
	int message_index = 0;
	int result        = 0;
	int test_number   = 0;

	/* Initialize test
	 */
	result = nk2_test_tools_nk2info_write_source_file();

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_set(
	 message_seen,
	 0,
	 sizeof( message_seen ) );

	memory_set(
	 number_of_hits,
	 0,
	 sizeof( number_of_hits ) );

	/* Test error cases: fail every call of the hooked functions in turn
	 */
	for( hook_index = 0;
	     hook_index < 3;
	     hook_index++ )
	{
		for( test_number = 0;
		     test_number < 512;
		     test_number++ )
		{
			result = nk2_test_tools_nk2info_run_main_captured(
			          attempts_before_fail[ hook_index ],
			          test_number,
			          output_data,
			          4096,
			          &has_failed );

			NK2_TEST_ASSERT_NOT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			if( has_failed == 0 )
			{
				break;
			}
			number_of_hits[ hook_index ] += 1;

			for( message_index = 0;
			     message_index < 5;
			     message_index++ )
			{
				if( narrow_string_search_string(
				     output_data,
				     messages[ message_index ],
				     4096 ) != NULL )
				{
					message_seen[ message_index ] = 1;

					/* A reported error must result in a failure exit code
					 */
					NK2_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 EXIT_FAILURE );
				}
			}
		}
		NK2_TEST_ASSERT_LESS_THAN_INT(
		 "test_number",
		 test_number,
		 512 );

		/* Without failures the main function succeeds
		 */
		NK2_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_SUCCESS );
	}
	/* A hook has no effect if the function is inlined or replaced, by valgrind for example
	 */
	for( message_index = 0;
	     message_index < 5;
	     message_index++ )
	{
		hook_index = message_hooks[ message_index ];

#if !defined( OPTIMIZATION_DISABLED )
		/* Optimization can combine malloc and memset into calloc, which is not hooked
		 */
		if( ( attempts_before_fail[ hook_index ] == &nk2_test_malloc_attempts_before_fail )
		 || ( attempts_before_fail[ hook_index ] == &nk2_test_memset_attempts_before_fail ) )
		{
			continue;
		}
#endif
		if( number_of_hits[ hook_index ] > 0 )
		{
			NK2_TEST_ASSERT_EQUAL_INT(
			 "message_seen[ message_index ]",
			 message_seen[ message_index ],
			 1 );
		}
	}
	/* Clean up
	 */
	(void) remove(
	        "nk2_test_nk2info.nk2" );

	return( 1 );

on_error:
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

/* The output is only checked with narrow system characters
 */
#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )

	NK2_TEST_RUN(
	 "nk2info_main",
	 nk2_test_tools_nk2info_main_function );

#if defined( HAVE_NK2_TEST_MEMORY )

	NK2_TEST_RUN(
	 "nk2info_main_failures",
	 nk2_test_tools_nk2info_main_failures );

#endif /* defined( HAVE_NK2_TEST_MEMORY ) */

#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	NK2_TEST_RUN(
	 "nk2info_signal_handler",
	 nk2_test_tools_nk2info_signal_handler );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

