/*
 * Tools item_file type test program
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

#include "../nk2tools/item_file.h"
#include "../nk2tools/nk2tools_libfdatetime.h"
#include "../nk2tools/nk2tools_libfguid.h"
#include "../nk2tools/nk2tools_libnk2.h"

#if defined( __GNUC__ ) && !defined( LIBNK2_DLL_IMPORT )
#include "../libnk2/libnk2_record_entry.h"
#endif

/* The source file contains a single item with the record entries:
 *  0: boolean false
 *  1: boolean true
 *  2: 32-bit integer 0
 *  3: 32-bit integer 1
 *  4: 32-bit integer 90
 *  5: 32-bit floating point 1.5
 *  6: 64-bit floating point -2.25
 *  7: FILETIME Jan 01, 2010 12:34:56.1234567
 *  8: ASCII string "Joe"
 *  9: Unicode string "Joe"
 * 10: binary data
 * 11: Unicode string with an unpaired low surrogate
 */
uint8_t nk2_test_tools_item_file_data1[ 260 ] = {
	/* File header */
	0x0d, 0xf0, 0xad, 0xba, 0x0a, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
	/* Number of record entries */
	0x0c, 0x00, 0x00, 0x00,
	/* Record entries */
	0x0b, 0x00, 0x15, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x0b, 0x00, 0x15, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x03, 0x00, 0x15, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x03, 0x00, 0x15, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x03, 0x00, 0x15, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x5a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x15, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x3f, 0x00, 0x00, 0x00, 0x00,
	0x05, 0x00, 0x15, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0xc0,
	0x40, 0x00, 0x15, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x87, 0xee, 0x05, 0xd3, 0xde, 0x8a, 0xca, 0x01,
	0x1e, 0x00, 0x01, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x00, 0x00, 0x4a, 0x6f, 0x65, 0x00,
	0x1f, 0x00, 0x01, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x08, 0x00, 0x00, 0x00, 0x4a, 0x00, 0x6f, 0x00, 0x65, 0x00, 0x00, 0x00,
	0x02, 0x01, 0x15, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x00, 0x00, 0x01, 0x02, 0x03, 0x04,
	0x1f, 0x00, 0x01, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x00, 0x00, 0x00, 0xdc, 0x00, 0x00,
	/* File footer */
	0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* Writes the source file
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_item_file_write_source_file(
     void )
{
	FILE *file_stream  = NULL;
	size_t write_count = 0;

	file_stream = file_stream_open(
	               "nk2_test_item_file.nk2",
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	write_count = file_stream_write(
	               file_stream,
	               nk2_test_tools_item_file_data1,
	               260 );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( 0 );
	}
	return( write_count == 260 );
}

/* Writes and opens the source file and retrieves its item
 * Returns 1 if successful or -1 on error
 */
int nk2_test_tools_item_file_open_source(
     libnk2_file_t **file,
     libnk2_item_t **item,
     libcerror_error_t **error )
{
	if( nk2_test_tools_item_file_write_source_file() != 1 )
	{
		return( -1 );
	}
	if( libnk2_file_initialize(
	     file,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libnk2_file_open(
	     *file,
	     "nk2_test_item_file.nk2",
	     LIBNK2_OPEN_READ,
	     error ) != 1 )
	{
		return( -1 );
	}
	return( libnk2_file_get_item(
	         *file,
	         0,
	         item,
	         error ) );
}

/* Compares the contents of the output file with the expected string
 * New lines in the expected string are converted into those of the platform
 * Returns 1 if equal or 0 if not
 */
int nk2_test_tools_item_file_compare_output(
     const char *expected_string )
{
	system_character_t expected_data[ 1024 ];
	uint8_t output_data[ 1024 * sizeof( system_character_t ) ];

	FILE *file_stream     = NULL;
	size_t expected_index = 0;
	size_t output_size    = 0;

	while( *expected_string != 0 )
	{
#if defined( WINAPI )
		if( *expected_string == '\n' )
		{
			expected_data[ expected_index++ ] = (system_character_t) '\r';
		}
#endif
		expected_data[ expected_index++ ] = (system_character_t) *expected_string;

		expected_string++;
	}
	file_stream = file_stream_open(
	               "nk2_test_item_file.txt",
	               FILE_STREAM_BINARY_OPEN_READ );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	output_size = file_stream_read(
	               file_stream,
	               output_data,
	               1024 * sizeof( system_character_t ) );

	file_stream_close(
	 file_stream );

	if( output_size != ( expected_index * sizeof( system_character_t ) ) )
	{
		return( 0 );
	}
	if( memory_compare(
	     output_data,
	     expected_data,
	     output_size ) != 0 )
	{
		return( 0 );
	}
	return( 1 );
}

/* Creates and opens an item file for the output file
 * Returns 1 if successful or -1 on error
 */
int nk2_test_tools_item_file_open_output(
     item_file_t **item_file,
     libcerror_error_t **error )
{
	(void) remove(
	        "nk2_test_item_file.txt" );

	if( item_file_initialize(
	     item_file,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( item_file_open(
	     *item_file,
	     _SYSTEM_STRING( "nk2_test_item_file.txt" ),
	     error ) != 1 )
	{
		item_file_free(
		 item_file,
		 NULL );

		return( -1 );
	}
	return( 1 );
}

/* Performs one of the write operations
 * Returns 1 if successful or -1 on error
 */
int nk2_test_tools_item_file_write_operation(
     item_file_t *item_file,
     int operation,
     libnk2_item_t *item,
     libfdatetime_filetime_t *filetime,
     libfguid_identifier_t *guid,
     libcerror_error_t **error )
{
	uint8_t data[ 20 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46,
		0x47, 0x48, 0x49, 0x7f };

	libnk2_record_entry_t *record_entry = NULL;
	uint32_t format_flags               = 0;
	int entry_index                     = 0;
	int result                          = -1;

	switch( operation )
	{
		case 0:
			return( item_file_write_buffer_as_hexdump(
			         item_file,
			         data,
			         20,
			         error ) );

		case 1:
			return( item_file_write_value_integer_32bit_as_decimal(
			         item_file,
			         _SYSTEM_STRING( "D: " ),
			         1234,
			         error ) );

		case 2:
			return( item_file_write_value_integer_32bit_as_hexadecimal(
			         item_file,
			         _SYSTEM_STRING( "H: " ),
			         0x1234abcdUL,
			         error ) );

		case 3:
			return( item_file_write_floating_point(
			         item_file,
			         1.5,
			         error ) );

		case 4:
			return( item_file_write_value_filetime(
			         item_file,
			         _SYSTEM_STRING( "F: " ),
			         filetime,
			         error ) );

		case 5:
			return( item_file_write_guid(
			         item_file,
			         guid,
			         error ) );

		case 6:
			return( item_file_write_value_description(
			         item_file,
			         _SYSTEM_STRING( "Description" ),
			         error ) );

		case 7:
			return( item_file_write_value_string(
			         item_file,
			         _SYSTEM_STRING( "S: " ),
			         _SYSTEM_STRING( "string" ),
			         6,
			         error ) );

		/* Operations 8 and higher write a record entry
		 */
		case 8:
			entry_index = 0;
			break;

		case 9:
			entry_index = 1;
			break;

		case 10:
			entry_index = 2;
			break;

		case 11:
			entry_index  = 3;
			format_flags = ITEM_FILE_FORMAT_FLAG_DURATION_IN_MINUTES;
			break;

		case 12:
			entry_index  = 4;
			format_flags = ITEM_FILE_FORMAT_FLAG_DURATION_IN_MINUTES;
			break;

		case 13:
			entry_index  = 4;
			format_flags = ITEM_FILE_FORMAT_FLAG_HEXADECIMAL;
			break;

		case 14:
			entry_index  = 2;
			format_flags = ITEM_FILE_FORMAT_FLAG_DURATION_IN_MINUTES;
			break;

		default:
			/* Operations 15 to 21 write the record entries 5 to 11
			 */
			entry_index = operation - 10;
			break;
	}
	if( libnk2_item_get_entry_by_index(
	     item,
	     entry_index,
	     &record_entry,
	     error ) != 1 )
	{
		return( -1 );
	}
	result = item_file_write_record_entry(
	          item_file,
	          _SYSTEM_STRING( "V: " ),
	          record_entry,
	          format_flags,
	          error );

	if( libnk2_record_entry_free(
	     &record_entry,
	     NULL ) != 1 )
	{
		return( -1 );
	}
	return( result );
}

/* Tests the item_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_item_file_initialize(
     void )
{
	item_file_t *item_file          = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_NK2_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = item_file_initialize(
	          &item_file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "item_file",
	 item_file );

	result = item_file_free(
	          &item_file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	NK2_TEST_ASSERT_IS_NULL(
	 "item_file",
	 item_file );

	/* Test error cases
	 */
	result = item_file_initialize(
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

	item_file = (item_file_t *) 0x12345678UL;

	result = item_file_initialize(
	          &item_file,
	          &error );

	item_file = NULL;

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
		/* Test item_file_initialize with malloc failing
		 */
		nk2_test_malloc_attempts_before_fail = test_number;

		result = item_file_initialize(
		          &item_file,
		          &error );

		if( nk2_test_malloc_attempts_before_fail != -1 )
		{
			nk2_test_malloc_attempts_before_fail = -1;

			if( item_file != NULL )
			{
				item_file_free(
				 &item_file,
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
			 "item_file",
			 item_file );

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
		/* Test item_file_initialize with memset failing
		 */
		nk2_test_memset_attempts_before_fail = test_number;

		result = item_file_initialize(
		          &item_file,
		          &error );

		if( nk2_test_memset_attempts_before_fail != -1 )
		{
			nk2_test_memset_attempts_before_fail = -1;

			if( item_file != NULL )
			{
				item_file_free(
				 &item_file,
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
			 "item_file",
			 item_file );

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
	if( item_file != NULL )
	{
		item_file_free(
		 &item_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the item_file_free, item_file_open and item_file_close functions
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_item_file_open_close(
     void )
{
	item_file_t *item_file   = NULL;
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = item_file_initialize(
	          &item_file,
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
	result = item_file_free(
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

	result = item_file_open(
	          NULL,
	          _SYSTEM_STRING( "nk2_test_item_file.txt" ),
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

	result = item_file_open(
	          item_file,
	          _SYSTEM_STRING( "nk2_test_non_existing_directory/item_file.txt" ),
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

	result = item_file_close(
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
	result = item_file_open(
	          item_file,
	          _SYSTEM_STRING( "nk2_test_item_file.txt" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = item_file_close(
	          item_file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_NK2_TEST_MEMORY )
	/* Test item_file_close with close failing
	 */
	result = item_file_open(
	          item_file,
	          _SYSTEM_STRING( "nk2_test_item_file.txt" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	nk2_test_close_attempts_before_fail = 0;

	result = item_file_close(
	          item_file,
	          &error );

	nk2_test_close_attempts_before_fail = -1;

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test item_file_free with closing the open file failing
	 */
	result = item_file_close(
	          item_file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = item_file_open(
	          item_file,
	          _SYSTEM_STRING( "nk2_test_item_file.txt" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	nk2_test_close_attempts_before_fail = 0;

	result = item_file_free(
	          &item_file,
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

	NK2_TEST_ASSERT_IS_NULL(
	 "item_file",
	 item_file );

	result = item_file_initialize(
	          &item_file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_NK2_TEST_MEMORY ) */

	/* Clean up
	 */
	result = item_file_free(
	          &item_file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	(void) remove(
	        "nk2_test_item_file.txt" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( item_file != NULL )
	{
		item_file_free(
		 &item_file,
		 NULL );
	}
	return( 0 );
}

/* Tests the item_file write functions
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_item_file_write(
     void )
{
	uint8_t data[ 20 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46,
		0x47, 0x48, 0x49, 0x7f };

	uint8_t guid_data[ 16 ] = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10 };

	item_file_t *item_file            = NULL;
	libcerror_error_t *error          = NULL;
	libfdatetime_filetime_t *filetime = NULL;
	libfguid_identifier_t *guid       = NULL;
	int result                        = 0;

	/* Initialize test
	 */
	result = libfdatetime_filetime_initialize(
	          &filetime,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdatetime_filetime_copy_from_64bit(
	          filetime,
	          (uint64_t) 0x01ca8aded305ee87ULL,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfguid_identifier_initialize(
	          &guid,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfguid_identifier_copy_from_byte_stream(
	          guid,
	          guid_data,
	          16,
	          LIBFGUID_ENDIAN_LITTLE,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = nk2_test_tools_item_file_open_output(
	          &item_file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = item_file_write_value_description(
	          item_file,
	          _SYSTEM_STRING( "Description" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = item_file_write_value_integer_32bit_as_decimal(
	          item_file,
	          _SYSTEM_STRING( "D: " ),
	          1234,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = item_file_write_value_integer_32bit_as_hexadecimal(
	          item_file,
	          _SYSTEM_STRING( "H: " ),
	          0x1234abcdUL,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = item_file_write_value_string(
	          item_file,
	          _SYSTEM_STRING( "S: " ),
	          _SYSTEM_STRING( "string" ),
	          4,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = item_file_write_value_filetime(
	          item_file,
	          _SYSTEM_STRING( "F: " ),
	          filetime,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = item_file_write_guid(
	          item_file,
	          guid,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = item_file_write_new_line(
	          item_file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = item_file_write_buffer(
	          item_file,
	          (uint8_t *) _SYSTEM_STRING( "raw" ),
	          3 * sizeof( system_character_t ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = item_file_write_new_line(
	          item_file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = item_file_write_buffer_as_hexdump(
	          item_file,
	          data,
	          20,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = item_file_write_buffer_as_hexdump(
	          item_file,
	          data,
	          16,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = item_file_write_buffer_as_hexdump(
	          item_file,
	          NULL,
	          16,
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
	result = item_file_write_buffer(
	          NULL,
	          data,
	          16,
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

	result = item_file_write_buffer(
	          item_file,
	          NULL,
	          16,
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

	result = item_file_write_buffer(
	          item_file,
	          data,
	          (size_t) SSIZE_MAX + 1,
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

	result = item_file_write_buffer_as_hexdump(
	          NULL,
	          data,
	          16,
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

#if SIZEOF_SIZE_T > 4
	result = item_file_write_buffer_as_hexdump(
	          item_file,
	          data,
	          (size_t) UINT32_MAX + 1,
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

#endif
	result = item_file_write_string(
	          item_file,
	          NULL,
	          1,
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

	result = item_file_write_filetime(
	          item_file,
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

	result = item_file_write_guid(
	          item_file,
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

	result = item_file_write_record_entry(
	          item_file,
	          _SYSTEM_STRING( "V: " ),
	          NULL,
	          0,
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

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = item_file_write_string(
	          item_file,
	          _SYSTEM_STRING( "string" ),
	          (size_t) SSIZE_MAX + 1,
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

#endif
	/* Clean up
	 */
	result = item_file_free(
	          &item_file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = nk2_test_tools_item_file_compare_output(
	          "Description\n"
	          "D: 1234\n"
	          "H: 0x1234abcd\n"
	          "S: stri\n"
	          "F: Jan 01, 2010 12:34:56.123456700 UTC\n"
	          "04030201-0605-0807-090a-0b0c0d0e0f10\n"
	          "raw\n"
	          "0x00000000: 00 01 02 03 04 05 06 07  08 09 41 42 43 44 45 46   ........ ..ABCDEF\n"
	          "0x00000010: 47 48 49 7f                                        GHI.\n"
	          "\n"
	          "0x00000000: 00 01 02 03 04 05 06 07  08 09 41 42 43 44 45 46   ........ ..ABCDEF\n"
	          "\n" );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	(void) remove(
	        "nk2_test_item_file.txt" );

	result = libfguid_identifier_free(
	          &guid,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdatetime_filetime_free(
	          &filetime,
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
	if( item_file != NULL )
	{
		item_file_free(
		 &item_file,
		 NULL );
	}
	if( guid != NULL )
	{
		libfguid_identifier_free(
		 &guid,
		 NULL );
	}
	if( filetime != NULL )
	{
		libfdatetime_filetime_free(
		 &filetime,
		 NULL );
	}
	return( 0 );
}

/* Tests the item_file_write_record_entry function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_item_file_write_record_entry(
     void )
{
	item_file_t *item_file            = NULL;
	libcerror_error_t *error          = NULL;
	libnk2_file_t *file               = NULL;
	libnk2_item_t *item               = NULL;
	int result                        = 0;
	int operation                     = 0;

	/* Initialize test
	 */
	result = nk2_test_tools_item_file_open_source(
	          &file,
	          &item,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = nk2_test_tools_item_file_open_output(
	          &item_file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	for( operation = 8;
	     operation < 21;
	     operation++ )
	{
		/* Skip the floating point record entries
		 */
		if( ( operation == 15 )
		 || ( operation == 16 ) )
		{
			continue;
		}
		result = nk2_test_tools_item_file_write_operation(
		          item_file,
		          operation,
		          item,
		          NULL,
		          NULL,
		          &error );

		NK2_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		NK2_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error case: Unicode string that cannot be converted
	 */
	result = nk2_test_tools_item_file_write_operation(
	          item_file,
	          21,
	          item,
	          NULL,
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

	result = item_file_free(
	          &item_file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = nk2_test_tools_item_file_compare_output(
	          "V: false\n"
	          "V: true\n"
	          "V: 0\n"
	          "V: 1 minute\n"
	          "V: 90 minutes\n"
	          "V: 0x0000005a\n"
	          "V: 0\n"
	          "V: Jan 01, 2010 12:34:56.123456700 UTC\n"
	          "V: Joe\n"
	          "V: Joe\n"
	          "V: \n"
	          "V: " );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libnk2_item_free(
	          &item,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnk2_file_free(
	          &file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	(void) remove(
	        "nk2_test_item_file.txt" );

	(void) remove(
	        "nk2_test_item_file.nk2" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( item_file != NULL )
	{
		item_file_free(
		 &item_file,
		 NULL );
	}
	if( item != NULL )
	{
		libnk2_item_free(
		 &item,
		 NULL );
	}
	if( file != NULL )
	{
		libnk2_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the item_file write functions with failing writes and memory functions
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_item_file_write_failures(
     void )
{
	libfdatetime_filetime_t *filetime = NULL;
	libfguid_identifier_t *guid       = NULL;
	item_file_t *item_file            = NULL;
	libcerror_error_t *error          = NULL;
	libnk2_file_t *file               = NULL;
	libnk2_item_t *item               = NULL;
	int result                        = 0;
	int operation                     = 0;

#if defined( HAVE_NK2_TEST_MEMORY )
	int *attempts_before_fail[ 3 ]    = {
		&nk2_test_write_attempts_before_fail,
		&nk2_test_malloc_attempts_before_fail,
		&nk2_test_memcpy_attempts_before_fail };

#if defined( OPTIMIZATION_DISABLED )
	int number_of_functions           = 3;
#else
	int number_of_functions           = 2;
#endif
	int function_index                = 0;
	int test_number                   = 0;
#endif

	/* Initialize test
	 */
	result = nk2_test_tools_item_file_open_source(
	          &file,
	          &item,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdatetime_filetime_initialize(
	          &filetime,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfguid_identifier_initialize(
	          &guid,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases: item file that is not open
	 */
	result = item_file_initialize(
	          &item_file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( operation = 0;
	     operation < 21;
	     operation++ )
	{
		result = nk2_test_tools_item_file_write_operation(
		          item_file,
		          operation,
		          item,
		          filetime,
		          guid,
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
	}
	result = item_file_free(
	          &item_file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_NK2_TEST_MEMORY )

	result = nk2_test_tools_item_file_open_output(
	          &item_file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases: fail every write, memory allocation and memory copy in turn
	 */
	for( function_index = 0;
	     function_index < number_of_functions;
	     function_index++ )
	{
		for( operation = 0;
		     operation < 21;
		     operation++ )
		{
			/* Skip the floating point values
			 */
			if( ( operation == 3 )
			 || ( operation == 15 )
			 || ( operation == 16 ) )
			{
				continue;
			}
			for( test_number = 0;
			     test_number < 512;
			     test_number++ )
			{
				*( attempts_before_fail[ function_index ] ) = test_number;

				result = nk2_test_tools_item_file_write_operation(
				          item_file,
				          operation,
				          item,
				          filetime,
				          guid,
				          &error );

				/* The operation completed without reaching the failing function
				 */
				if( *( attempts_before_fail[ function_index ] ) != -1 )
				{
					*( attempts_before_fail[ function_index ] ) = -1;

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
			 512 );

			NK2_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			NK2_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
	}
	/* Test error cases: fail the creation of the floating point value
	 */
	nk2_test_malloc_attempts_before_fail = 0;

	result = item_file_write_floating_point(
	          item_file,
	          1.5,
	          &error );

	if( nk2_test_malloc_attempts_before_fail != -1 )
	{
		nk2_test_malloc_attempts_before_fail = -1;

		libcerror_error_free(
		 &error );
	}
	else
	{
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

	result = item_file_free(
	          &item_file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_NK2_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfguid_identifier_free(
	          &guid,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfdatetime_filetime_free(
	          &filetime,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnk2_item_free(
	          &item,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnk2_file_free(
	          &file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	(void) remove(
	        "nk2_test_item_file.txt" );

	(void) remove(
	        "nk2_test_item_file.nk2" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( item_file != NULL )
	{
		item_file_free(
		 &item_file,
		 NULL );
	}
	if( guid != NULL )
	{
		libfguid_identifier_free(
		 &guid,
		 NULL );
	}
	if( filetime != NULL )
	{
		libfdatetime_filetime_free(
		 &filetime,
		 NULL );
	}
	if( item != NULL )
	{
		libnk2_item_free(
		 &item,
		 NULL );
	}
	if( file != NULL )
	{
		libnk2_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBNK2_DLL_IMPORT )

/* Tests the item_file_write_record_entry function with a damaged record entry
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_item_file_write_damaged_record_entry(
     void )
{
	/* The indexes of the boolean, 32-bit integer, floating point and FILETIME record entries
	 */
	int entry_indexes[ 4 ] = {
		0, 2, 5, 7 };

	item_file_t *item_file              = NULL;
	libcerror_error_t *error            = NULL;
	libnk2_file_t *file                 = NULL;
	libnk2_item_t *item                 = NULL;
	libnk2_record_entry_t *record_entry = NULL;
	size_t value_data_size              = 0;
	int result                          = 0;
	int test_number                     = 0;

	/* Initialize test
	 */
	result = nk2_test_tools_item_file_open_source(
	          &file,
	          &item,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = nk2_test_tools_item_file_open_output(
	          &item_file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases: the value data size does not match the value type
	 */
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		result = libnk2_item_get_entry_by_index(
		          item,
		          entry_indexes[ test_number ],
		          &record_entry,
		          &error );

		NK2_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		NK2_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		value_data_size = ( (libnk2_internal_record_entry_t *) record_entry )->value_data_size;

		( (libnk2_internal_record_entry_t *) record_entry )->value_data_size = 3;

		result = item_file_write_record_entry(
		          item_file,
		          _SYSTEM_STRING( "V: " ),
		          record_entry,
		          0,
		          &error );

		( (libnk2_internal_record_entry_t *) record_entry )->value_data_size = value_data_size;

		NK2_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		NK2_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libnk2_record_entry_free(
		          &record_entry,
		          &error );

		NK2_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		NK2_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Clean up
	 */
	result = item_file_free(
	          &item_file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnk2_item_free(
	          &item,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libnk2_file_free(
	          &file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	(void) remove(
	        "nk2_test_item_file.txt" );

	(void) remove(
	        "nk2_test_item_file.nk2" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( record_entry != NULL )
	{
		libnk2_record_entry_free(
		 &record_entry,
		 NULL );
	}
	if( item_file != NULL )
	{
		item_file_free(
		 &item_file,
		 NULL );
	}
	if( item != NULL )
	{
		libnk2_item_free(
		 &item,
		 NULL );
	}
	if( file != NULL )
	{
		libnk2_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBNK2_DLL_IMPORT ) */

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
	 "item_file_initialize",
	 nk2_test_tools_item_file_initialize );

	NK2_TEST_RUN(
	 "item_file_open_close",
	 nk2_test_tools_item_file_open_close );

	NK2_TEST_RUN(
	 "item_file_write",
	 nk2_test_tools_item_file_write );

	NK2_TEST_RUN(
	 "item_file_write_record_entry",
	 nk2_test_tools_item_file_write_record_entry );

	NK2_TEST_RUN(
	 "item_file_write_failures",
	 nk2_test_tools_item_file_write_failures );

#if defined( __GNUC__ ) && !defined( LIBNK2_DLL_IMPORT )

	NK2_TEST_RUN(
	 "item_file_write_damaged_record_entry",
	 nk2_test_tools_item_file_write_damaged_record_entry );

#endif /* defined( __GNUC__ ) && !defined( LIBNK2_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

