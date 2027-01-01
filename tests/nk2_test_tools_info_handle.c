/*
 * Tools info_handle type test program
 *
 * Copyright (C) 2014-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "nk2_test_libcerror.h"
#include "nk2_test_macros.h"
#include "nk2_test_memory.h"
#include "nk2_test_unused.h"

#include "../nk2tools/info_handle.h"
#include "../nk2tools/nk2input.h"

#if defined( __GNUC__ ) && !defined( LIBNK2_DLL_IMPORT ) && defined( HAVE_LOCAL_LIBCDATA )
#include "../libcdata/libcdata_array.h"
#include "../libnk2/libnk2_file.h"
#endif

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_NK2_TEST_MEMORY )
	int number_of_malloc_fail_tests = 5;
	int number_of_memset_fail_tests = 5;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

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
		/* Test info_handle_initialize with malloc failing
		 */
		nk2_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( nk2_test_malloc_attempts_before_fail != -1 )
		{
			nk2_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
		/* Test info_handle_initialize with memset failing
		 */
		nk2_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( nk2_test_memset_attempts_before_fail != -1 )
		{
			nk2_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the nk2input_determine_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_nk2input_determine_ascii_codepage(
     void )
{
	int ascii_codepage         = 0;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = nk2input_determine_ascii_codepage(
	          NULL,
	          &ascii_codepage,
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

	result = nk2input_determine_ascii_codepage(
	          _SYSTEM_STRING( "ascii" ),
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
	result = nk2input_determine_ascii_codepage(
	          _SYSTEM_STRING( "ascii" ),
	          &ascii_codepage,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBNK2_CODEPAGE_ASCII );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = nk2input_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-874" ),
	          &ascii_codepage,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBNK2_CODEPAGE_WINDOWS_874 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = nk2input_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows_874" ),
	          &ascii_codepage,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBNK2_CODEPAGE_WINDOWS_874 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = nk2input_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows-1252" ),
	          &ascii_codepage,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBNK2_CODEPAGE_WINDOWS_1252 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = nk2input_determine_ascii_codepage(
	          _SYSTEM_STRING( "windows_1252" ),
	          &ascii_codepage,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBNK2_CODEPAGE_WINDOWS_1252 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_ISO_CODEPAGES )

	result = nk2input_determine_ascii_codepage(
	          _SYSTEM_STRING( "iso-8859-1" ),
	          &ascii_codepage,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 ascii_codepage,
	 LIBNK2_CODEPAGE_ISO_8859_1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_ISO_CODEPAGES ) */

	/* Test unsupported value
	 */
	result = nk2input_determine_ascii_codepage(
	          _SYSTEM_STRING( "unsupported" ),
	          &ascii_codepage,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	return( 0 );
}

/* Tests the info_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_info_handle_signal_abort(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	libnk2_file_t *input       = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_signal_abort(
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

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: input file without an opened file IO handle
	 */
	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "abort",
	 info_handle->abort,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: no input file set
	 */
	input = info_handle->input;
	info_handle->input = NULL;

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	info_handle->input = input;

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "abort",
	 info_handle->abort,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_info_handle_set_ascii_codepage(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "ascii" ),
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

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case
	 */
	result = info_handle_set_ascii_codepage(
	          info_handle,
	          _SYSTEM_STRING( "ascii" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 info_handle->ascii_codepage,
	 LIBNK2_CODEPAGE_ASCII );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test case with an unsupported codepage string
	 */
	result = info_handle_set_ascii_codepage(
	          info_handle,
	          _SYSTEM_STRING( "unsupported" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_open and info_handle_close functions
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_info_handle_open_close(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_open(
	          NULL,
	          _SYSTEM_STRING( "nonexistent" ),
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

	result = info_handle_close(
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

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: open a file that does not exist
	 */
	result = info_handle_open(
	          info_handle,
	          _SYSTEM_STRING( "nonexistent" ),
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

	/* Test error case: close a file that was not opened
	 */
	result = info_handle_close(
	          info_handle,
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
	result = info_handle_free(
	          &info_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_file_fprint function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_info_handle_file_fprint(
     void )
{
	FILE *notify_stream             = NULL;
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

	/* Test error cases
	 */
	result = info_handle_file_fprint(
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

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Redirect the notification output stream to prevent test output
	 */
	notify_stream = tmpfile();

	if( notify_stream == NULL )
	{
		goto on_error;
	}
	info_handle->notify_stream = notify_stream;

	/* Test error case: input file without an opened file IO handle
	 */
	result = info_handle_file_fprint(
	          info_handle,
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
	if( fclose( notify_stream ) != 0 )
	{
		goto on_error;
	}
	notify_stream = NULL;

	result = info_handle_free(
	          &info_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* The source file contains a single item with a boolean record entry
 */
uint8_t nk2_test_tools_info_handle_data1[ 48 ] = {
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
int nk2_test_tools_info_handle_write_source_file(
     void )
{
	FILE *file_stream  = NULL;
	size_t write_count = 0;

	file_stream = file_stream_open(
	               "nk2_test_info_handle.nk2",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	write_count = file_stream_write(
	               file_stream,
	               nk2_test_tools_info_handle_data1,
	               48 );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( 0 );
	}
	return( write_count == 48 );
}

/* Tests the nk2input_determine_ascii_codepage function with the Windows codepages
 * Returns 1 if successful or 0 if not
 */
int nk2_test_nk2input_determine_ascii_codepage_windows(
     void )
{
	const system_character_t *strings[ 18 ] = {
		_SYSTEM_STRING( "windows-1250" ),
		_SYSTEM_STRING( "windows_1250" ),
		_SYSTEM_STRING( "windows-1251" ),
		_SYSTEM_STRING( "windows_1251" ),
		_SYSTEM_STRING( "windows-1252" ),
		_SYSTEM_STRING( "windows_1252" ),
		_SYSTEM_STRING( "windows-1253" ),
		_SYSTEM_STRING( "windows_1253" ),
		_SYSTEM_STRING( "windows-1254" ),
		_SYSTEM_STRING( "windows_1254" ),
		_SYSTEM_STRING( "windows-1255" ),
		_SYSTEM_STRING( "windows_1255" ),
		_SYSTEM_STRING( "windows-1256" ),
		_SYSTEM_STRING( "windows_1256" ),
		_SYSTEM_STRING( "windows-1257" ),
		_SYSTEM_STRING( "windows_1257" ),
		_SYSTEM_STRING( "windows-1258" ),
		_SYSTEM_STRING( "windows_1258" ) };

	int codepages[ 18 ] = {
		LIBNK2_CODEPAGE_WINDOWS_1250,
		LIBNK2_CODEPAGE_WINDOWS_1250,
		LIBNK2_CODEPAGE_WINDOWS_1251,
		LIBNK2_CODEPAGE_WINDOWS_1251,
		LIBNK2_CODEPAGE_WINDOWS_1252,
		LIBNK2_CODEPAGE_WINDOWS_1252,
		LIBNK2_CODEPAGE_WINDOWS_1253,
		LIBNK2_CODEPAGE_WINDOWS_1253,
		LIBNK2_CODEPAGE_WINDOWS_1254,
		LIBNK2_CODEPAGE_WINDOWS_1254,
		LIBNK2_CODEPAGE_WINDOWS_1255,
		LIBNK2_CODEPAGE_WINDOWS_1255,
		LIBNK2_CODEPAGE_WINDOWS_1256,
		LIBNK2_CODEPAGE_WINDOWS_1256,
		LIBNK2_CODEPAGE_WINDOWS_1257,
		LIBNK2_CODEPAGE_WINDOWS_1257,
		LIBNK2_CODEPAGE_WINDOWS_1258,
		LIBNK2_CODEPAGE_WINDOWS_1258 };

	libcerror_error_t *error = NULL;
	int ascii_codepage       = 0;
	int result               = 0;
	int string_index         = 0;

	/* Test regular cases
	 */
	for( string_index = 0;
	     string_index < 18;
	     string_index++ )
	{
		ascii_codepage = 0;

		result = nk2input_determine_ascii_codepage(
		          strings[ string_index ],
		          &ascii_codepage,
		          &error );

		NK2_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		NK2_TEST_ASSERT_EQUAL_INT(
		 "ascii_codepage",
		 ascii_codepage,
		 codepages[ string_index ] );

		NK2_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the info_handle functions with a source file
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_info_handle_source_file(
     void )
{
#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	char output_data[ 256 ];

	size_t read_count          = 0;
#endif
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	FILE *notify_stream        = NULL;
	int result                 = 0;

#if defined( HAVE_NK2_TEST_MEMORY ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int test_number            = 0;
#endif

	/* Initialize test
	 */
	result = nk2_test_tools_info_handle_write_source_file();

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	notify_stream = tmpfile();

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	info_handle->notify_stream = notify_stream;

	/* Test regular cases
	 */
	result = info_handle_open(
	          info_handle,
	          _SYSTEM_STRING( "nk2_test_info_handle.nk2" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

/* The output is only checked with narrow system characters
 */
#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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
	              255 );

	output_data[ read_count ] = 0;

	result = narrow_string_compare(
	          output_data,
	          "Nickfile information:\n"
	          "\tLast modification time\t: Jan 01, 2010 12:34:56.123456700 UTC\n"
	          "\tNumber of aliases\t: 1\n"
	          "\n",
	          read_count + 1 );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_NK2_TEST_MEMORY )
	/* Test error cases: fail every memory allocation in turn
	 */
	for( test_number = 0;
	     test_number < 32;
	     test_number++ )
	{
		nk2_test_malloc_attempts_before_fail = test_number;

		result = info_handle_file_fprint(
		          info_handle,
		          &error );

		if( nk2_test_malloc_attempts_before_fail != -1 )
		{
			nk2_test_malloc_attempts_before_fail = -1;

			break;
		}
		NK2_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		NK2_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	NK2_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 32 );

#endif /* defined( HAVE_NK2_TEST_MEMORY ) */
#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	/* Test error cases
	 */
	result = info_handle_set_ascii_codepage(
	          info_handle,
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

	/* Clean up
	 */
	result = info_handle_close(
	          info_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	(void) remove(
	        "nk2_test_info_handle.nk2" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBNK2_DLL_IMPORT ) && defined( HAVE_LOCAL_LIBCDATA )

/* Tests the info_handle functions with a damaged input
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_info_handle_damaged_input(
     void )
{
	uint64_t empty_input[ 64 ];

	info_handle_t *info_handle    = NULL;
	libcdata_array_t *items_array = NULL;
	libcerror_error_t *error      = NULL;
	libnk2_file_t *input          = NULL;
	int result                    = 0;

	/* Initialize test
	 */
	result = nk2_test_tools_info_handle_write_source_file();

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: signal abort of an input without an IO handle
	 */
	memory_set(
	 empty_input,
	 0,
	 sizeof( empty_input ) );

	input              = info_handle->input;
	info_handle->input = (libnk2_file_t *) empty_input;

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	info_handle->input = input;

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_open(
	          info_handle,
	          _SYSTEM_STRING( "nk2_test_info_handle.nk2" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: the number of items cannot be retrieved
	 */
	items_array = ( (libnk2_internal_file_t *) info_handle->input )->items_array;

	( (libnk2_internal_file_t *) info_handle->input )->items_array = NULL;

	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	( (libnk2_internal_file_t *) info_handle->input )->items_array = items_array;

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
	/* Test error case: the input cannot be closed while freeing the info handle
	 */
	nk2_test_close_attempts_before_fail = 0;

	result = info_handle_free(
	          &info_handle,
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

	nk2_test_close_attempts_before_fail = -1;

#endif /* defined( HAVE_NK2_TEST_MEMORY ) */

	/* Clean up
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	(void) remove(
	        "nk2_test_info_handle.nk2" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBNK2_DLL_IMPORT ) && defined( HAVE_LOCAL_LIBCDATA ) */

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
	 "info_handle_initialize",
	 nk2_test_tools_info_handle_initialize );

	NK2_TEST_RUN(
	 "info_handle_free",
	 nk2_test_tools_info_handle_free );

	NK2_TEST_RUN(
	 "nk2input_determine_ascii_codepage",
	 nk2_test_nk2input_determine_ascii_codepage );

	NK2_TEST_RUN(
	 "info_handle_signal_abort",
	 nk2_test_tools_info_handle_signal_abort );

	NK2_TEST_RUN(
	 "info_handle_set_ascii_codepage",
	 nk2_test_tools_info_handle_set_ascii_codepage );

	NK2_TEST_RUN(
	 "info_handle_open_close",
	 nk2_test_tools_info_handle_open_close );

	NK2_TEST_RUN(
	 "info_handle_file_fprint",
	 nk2_test_tools_info_handle_file_fprint );

	NK2_TEST_RUN(
	 "nk2input_determine_ascii_codepage_windows",
	 nk2_test_nk2input_determine_ascii_codepage_windows );

	NK2_TEST_RUN(
	 "info_handle_source_file",
	 nk2_test_tools_info_handle_source_file );

#if defined( __GNUC__ ) && !defined( LIBNK2_DLL_IMPORT ) && defined( HAVE_LOCAL_LIBCDATA )

	NK2_TEST_RUN(
	 "info_handle_damaged_input",
	 nk2_test_tools_info_handle_damaged_input );

#endif /* defined( __GNUC__ ) && !defined( LIBNK2_DLL_IMPORT ) && defined( HAVE_LOCAL_LIBCDATA ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

