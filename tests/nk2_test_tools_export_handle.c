/*
 * Tools export_handle type test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if ( defined( WINAPI ) && !defined( __CYGWIN__ ) ) || defined( __MINGW32__ )
#include <direct.h>
#endif

#include "nk2_test_libcerror.h"
#include "nk2_test_macros.h"
#include "nk2_test_memory.h"
#include "nk2_test_unused.h"

#include "../nk2tools/export_handle.h"
#include "../nk2tools/item_file.h"
#include "../nk2tools/log_handle.h"
#include "../nk2tools/nk2tools_libcnotify.h"

#if defined( __GNUC__ ) && !defined( LIBNK2_DLL_IMPORT ) && defined( HAVE_LOCAL_LIBCDATA )
#include "../libcdata/libcdata_array.h"
#include "../libnk2/libnk2_file.h"
#include "../libnk2/libnk2_item.h"
#include "../libnk2/libnk2_record_entry.h"
#endif

/* Tests the export_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_export_handle_initialize(
     void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_NK2_TEST_MEMORY )
	int number_of_malloc_fail_tests = 5;
	int number_of_memset_fail_tests = 5;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = export_handle_initialize(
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

	export_handle = (export_handle_t *) 0x12345678UL;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	export_handle = NULL;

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
		/* Test export_handle_initialize with malloc failing
		 */
		nk2_test_malloc_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( nk2_test_malloc_attempts_before_fail != -1 )
		{
			nk2_test_malloc_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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
			 "export_handle",
			 export_handle );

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
		/* Test export_handle_initialize with memset failing
		 */
		nk2_test_memset_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( nk2_test_memset_attempts_before_fail != -1 )
		{
			nk2_test_memset_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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
			 "export_handle",
			 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_free function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_export_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = export_handle_free(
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

/* Tests the export_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_export_handle_signal_abort(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_signal_abort(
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case
	 */
	result = export_handle_signal_abort(
	          export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "abort",
	 export_handle->abort,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_export_handle_set_ascii_codepage(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_set_ascii_codepage(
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case
	 */
	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "ascii" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 export_handle->ascii_codepage,
	 LIBNK2_CODEPAGE_ASCII );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test case with an unsupported codepage string
	 */
	result = export_handle_set_ascii_codepage(
	          export_handle,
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_target_path function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_export_handle_set_target_path(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_set_target_path(
	          NULL,
	          _SYSTEM_STRING( "." ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_target_path(
	          export_handle,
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

	/* Test regular case
	 */
	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "target_path",
	 export_handle->target_path );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_export_path function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_export_handle_set_export_path(
     void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	system_character_t *export_path = NULL;
	size_t export_path_size         = 0;
	int result                      = 0;

	/* Test error cases
	 */
	result = export_handle_set_export_path(
	          NULL,
	          _SYSTEM_STRING( "." ),
	          1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_path(
	          export_handle,
	          NULL,
	          1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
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

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          NULL,
	          7,
	          &export_path,
	          &export_path_size,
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

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          NULL,
	          &export_path_size,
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

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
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

	/* Test regular case
	 */
	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "export_path",
	 export_path );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 export_path );

	export_path      = NULL;
	export_path_size = 0;

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_path != NULL )
	{
		memory_free(
		 export_path );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_create_items_export_path function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_export_handle_create_items_export_path(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_create_items_export_path(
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: no target path set
	 */
	result = export_handle_create_items_export_path(
	          export_handle,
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_open and export_handle_close functions
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_export_handle_open_close(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_open(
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

	result = export_handle_close(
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: open a file that does not exist
	 */
	result = export_handle_open(
	          export_handle,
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
	result = export_handle_close(
	          export_handle,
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_export_file function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_export_handle_export_file(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = export_handle_export_file(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* The source file contains 2 items
 */
uint8_t nk2_test_tools_export_handle_data1[ 92 ] = {
	/* File header */
	0x0d, 0xf0, 0xad, 0xba, 0x0a, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
	/* Item: 0, number of record entries */
	0x02, 0x00, 0x00, 0x00,
	/* 32-bit integer */
	0x03, 0x00, 0x15, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x03, 0x04, 0x00, 0x00, 0x00, 0x00,
	/* ASCII string */
	0x1e, 0x00, 0x01, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x04, 0x00, 0x00, 0x00, 0x4a, 0x6f, 0x65, 0x00,
	/* Item: 1, number of record entries */
	0x01, 0x00, 0x00, 0x00,
	/* Boolean */
	0x0b, 0x00, 0x15, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* File footer */
	0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* The source file contains no items
 */
uint8_t nk2_test_tools_export_handle_data2[ 32 ] = {
	/* File header */
	0x0d, 0xf0, 0xad, 0xba, 0x0a, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* Number of record entries */
	0x00, 0x00, 0x00, 0x00,
	/* File footer */
	0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* Writes a source file
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_export_handle_write_source_file(
     const char *filename,
     const uint8_t *data,
     size_t data_size )
{
	FILE *file_stream  = NULL;
	size_t write_count = 0;

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	write_count = file_stream_write(
	               file_stream,
	               data,
	               data_size );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( 0 );
	}
	return( write_count == data_size );
}

/* Determines if a text file contains a string
 * Returns 1 if it does or 0 if not
 */
int nk2_test_tools_export_handle_file_contains(
     const char *filename,
     const char *string )
{
	char file_data[ 2048 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_OPEN_READ );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	read_count = file_stream_read(
	              file_stream,
	              file_data,
	              2047 );

	file_stream_close(
	 file_stream );

	file_data[ read_count ] = 0;

	return( narrow_string_search_string(
	         file_data,
	         string,
	         read_count ) != NULL );
}

/* Compares the contents of an item values file with the expected string
 * New lines in the expected string are converted into those of the platform
 * Returns 1 if equal or 0 if not
 */
int nk2_test_tools_export_handle_compare_item_values(
     const char *filename,
     const char *expected_string )
{
	system_character_t expected_data[ 1024 ];
	uint8_t file_data[ 1024 * sizeof( system_character_t ) ];

	FILE *file_stream     = NULL;
	size_t expected_index = 0;
	size_t read_count     = 0;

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
	               filename,
	               FILE_STREAM_BINARY_OPEN_READ );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	read_count = file_stream_read(
	              file_stream,
	              file_data,
	              1024 * sizeof( system_character_t ) );

	file_stream_close(
	 file_stream );

	if( read_count != ( expected_index * sizeof( system_character_t ) ) )
	{
		return( 0 );
	}
	if( memory_compare(
	     file_data,
	     expected_data,
	     read_count ) != 0 )
	{
		return( 0 );
	}
	return( 1 );
}

/* Removes an empty directory
 */
void nk2_test_tools_export_handle_remove_directory(
      const char *path )
{
#if ( defined( WINAPI ) && !defined( __CYGWIN__ ) ) || defined( __MINGW32__ )
	(void) _rmdir(
	        path );
#else
	(void) remove(
	        path );
#endif
}

/* Removes the files and directories created by the tests
 */
void nk2_test_tools_export_handle_clean_up(
      void )
{
	(void) remove(
	        "nk2_test_export.export/Alias00001/ItemValues.txt" );
	(void) remove(
	        "nk2_test_export.export/Alias00002/ItemValues.txt" );
	nk2_test_tools_export_handle_remove_directory(
	 "nk2_test_export.export/Alias00001" );
	nk2_test_tools_export_handle_remove_directory(
	 "nk2_test_export.export/Alias00002" );
	nk2_test_tools_export_handle_remove_directory(
	 "nk2_test_export.export" );
	(void) remove(
	        "nk2_test_export.nk2" );
	(void) remove(
	        "nk2_test_export_empty.nk2" );
	(void) remove(
	        "nk2_test_export.log" );
	(void) remove(
	        "nk2_test_export_notify.log" );
}

/* Tests the error cases of the export_handle functions
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_export_handle_arguments(
     void )
{
	export_handle_t *export_handle      = NULL;
	item_file_t *item_file              = NULL;
	libcerror_error_t *error            = NULL;
	libnk2_file_t *file                 = (libnk2_file_t *) 0x12345678UL;
	libnk2_item_t *item                 = (libnk2_item_t *) 0x12345678UL;
	system_character_t *export_path     = NULL;
	size_t export_path_size             = 0;
	int result                          = 0;

	/* Initialize test
	 */
	result = export_handle_initialize(
	          &export_handle,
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
	result = export_handle_set_ascii_codepage(
	          export_handle,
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

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          (size_t) SSIZE_MAX + 1,
	          _SYSTEM_STRING( "suffix" ),
	          6,
	          &export_path,
	          &export_path_size,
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

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          4,
	          _SYSTEM_STRING( "suffix" ),
	          (size_t) SSIZE_MAX + 1,
	          &export_path,
	          &export_path_size,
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

	NK2_TEST_ASSERT_IS_NULL(
	 "export_path",
	 export_path );

	result = export_handle_create_default_item_directory(
	          NULL,
	          0,
	          _SYSTEM_STRING( "Alias" ),
	          5,
	          _SYSTEM_STRING( "." ),
	          1,
	          &export_path,
	          &export_path_size,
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

	result = export_handle_create_default_item_directory(
	          export_handle,
	          -1,
	          _SYSTEM_STRING( "Alias" ),
	          5,
	          _SYSTEM_STRING( "." ),
	          1,
	          &export_path,
	          &export_path_size,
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

	result = export_handle_create_default_item_directory(
	          export_handle,
	          0,
	          NULL,
	          5,
	          _SYSTEM_STRING( "." ),
	          1,
	          &export_path,
	          &export_path_size,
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

	result = export_handle_create_default_item_directory(
	          export_handle,
	          0,
	          _SYSTEM_STRING( "Alias" ),
	          64,
	          _SYSTEM_STRING( "." ),
	          1,
	          &export_path,
	          &export_path_size,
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

	result = export_handle_create_default_item_directory(
	          export_handle,
	          0,
	          _SYSTEM_STRING( "Alias" ),
	          5,
	          _SYSTEM_STRING( "." ),
	          1,
	          NULL,
	          &export_path_size,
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

	result = export_handle_create_default_item_directory(
	          export_handle,
	          0,
	          _SYSTEM_STRING( "Alias" ),
	          5,
	          NULL,
	          1,
	          &export_path,
	          &export_path_size,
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

	/* The item number does not fit the item directory name
	 */
	result = export_handle_create_default_item_directory(
	          export_handle,
	          99999,
	          _SYSTEM_STRING( "Alias" ),
	          5,
	          _SYSTEM_STRING( "." ),
	          1,
	          &export_path,
	          &export_path_size,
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

	NK2_TEST_ASSERT_IS_NULL(
	 "export_path",
	 export_path );

	result = export_handle_create_item_file(
	          NULL,
	          _SYSTEM_STRING( "." ),
	          1,
	          _SYSTEM_STRING( "file" ),
	          4,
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

	result = export_handle_create_item_file(
	          export_handle,
	          NULL,
	          1,
	          _SYSTEM_STRING( "file" ),
	          4,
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

	result = export_handle_create_item_file(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          _SYSTEM_STRING( "file" ),
	          4,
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

	result = export_handle_create_item_file(
	          export_handle,
	          _SYSTEM_STRING( "nk2_test_non_existing_directory" ),
	          31,
	          _SYSTEM_STRING( "file" ),
	          4,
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

	NK2_TEST_ASSERT_IS_NULL(
	 "item_file",
	 item_file );

	result = export_handle_export_record_entry(
	          NULL,
	          NULL,
	          0,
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

	result = export_handle_export_record_entry(
	          export_handle,
	          NULL,
	          0,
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

	result = export_handle_export_item_values(
	          NULL,
	          item,
	          _SYSTEM_STRING( "ItemValues.txt" ),
	          14,
	          _SYSTEM_STRING( "." ),
	          1,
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

	result = export_handle_export_item_values(
	          export_handle,
	          NULL,
	          _SYSTEM_STRING( "ItemValues.txt" ),
	          14,
	          _SYSTEM_STRING( "." ),
	          1,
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

	result = export_handle_export_item_values(
	          export_handle,
	          item,
	          NULL,
	          14,
	          _SYSTEM_STRING( "." ),
	          1,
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

	result = export_handle_export_item_values(
	          export_handle,
	          item,
	          _SYSTEM_STRING( "ItemValues.txt" ),
	          14,
	          NULL,
	          1,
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

	result = export_handle_export_alias(
	          NULL,
	          item,
	          0,
	          _SYSTEM_STRING( "." ),
	          1,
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

	result = export_handle_export_alias(
	          export_handle,
	          NULL,
	          0,
	          _SYSTEM_STRING( "." ),
	          1,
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

	result = export_handle_export_alias(
	          export_handle,
	          item,
	          0,
	          NULL,
	          1,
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

	result = export_handle_export_items(
	          NULL,
	          file,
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

	result = export_handle_export_items(
	          export_handle,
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

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests exporting the items of a file
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_export_handle_export_items(
     void )
{
	export_handle_t *export_handle      = NULL;
	item_file_t *item_file              = NULL;
	libcerror_error_t *error            = NULL;
	libnk2_item_t *item                 = NULL;
	libnk2_record_entry_t *record_entry = NULL;
	log_handle_t *log_handle            = NULL;
	system_character_t *export_path     = NULL;
	FILE *file_stream                   = NULL;
	FILE *notify_stream                 = NULL;
	size_t export_path_size             = 0;
	int result                          = 0;

#if defined( HAVE_NK2_TEST_MEMORY )
	int *attempts_before_fail[ 3 ]      = {
		&nk2_test_write_attempts_before_fail,
		&nk2_test_malloc_attempts_before_fail,
		&nk2_test_memcpy_attempts_before_fail };

#if defined( OPTIMIZATION_DISABLED )
	int number_of_functions             = 3;
#else
	int number_of_functions             = 2;
#endif
	int function_index                  = 0;
	int test_number                     = 0;
#endif

	/* Initialize test
	 */
	nk2_test_tools_export_handle_clean_up();

	result = nk2_test_tools_export_handle_write_source_file(
	          "nk2_test_export.nk2",
	          nk2_test_tools_export_handle_data1,
	          92 );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = nk2_test_tools_export_handle_write_source_file(
	          "nk2_test_export_empty.nk2",
	          nk2_test_tools_export_handle_data2,
	          32 );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	notify_stream = file_stream_open(
	                 "nk2_test_export_notify.log",
	                 FILE_STREAM_OPEN_WRITE );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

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
	          _SYSTEM_STRING( "nk2_test_export.log" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	export_handle->notify_stream = notify_stream;

	/* Test a file without items
	 */
	result = export_handle_open(
	          export_handle,
	          _SYSTEM_STRING( "nk2_test_export_empty.nk2" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_close(
	          export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	export_handle->notify_stream = notify_stream;

	/* Test regular cases
	 */
	result = export_handle_open(
	          export_handle,
	          _SYSTEM_STRING( "nk2_test_export.nk2" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "other" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "nk2_test_export" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_create_items_export_path(
	          export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = nk2_test_tools_export_handle_compare_item_values(
	          "nk2_test_export.export/Alias00001/ItemValues.txt",
	          "Number of entries:\t2\n"
	          "Entry:\t\t\t0\n"
	          "Entry type:\t\t0x00000c15\n"
	          "Value type:\t\t0x00000003\n"
	          "Value:\n"
	          "0x00000000: 01 02 03 04                                        ....\n"
	          "\n"
	          "Entry:\t\t\t1\n"
	          "Entry type:\t\t0x00003001\n"
	          "Value type:\t\t0x0000001e\n"
	          "Value:\n"
	          "0x00000000: 4a 6f 65 00                                        Joe.\n"
	          "\n" );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = nk2_test_tools_export_handle_compare_item_values(
	          "nk2_test_export.export/Alias00002/ItemValues.txt",
	          "Number of entries:\t1\n"
	          "Entry:\t\t\t0\n"
	          "Entry type:\t\t0x00000c15\n"
	          "Value type:\t\t0x0000000b\n"
	          "Value:\n"
	          "0x00000000: 01 00                                              ..\n"
	          "\n" );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases: the export path already exists
	 */
	result = export_handle_create_items_export_path(
	          export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_file(
	          export_handle,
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

	result = export_handle_create_default_item_directory(
	          export_handle,
	          0,
	          _SYSTEM_STRING( "Alias" ),
	          5,
	          export_handle->items_export_path,
	          export_handle->items_export_path_size - 1,
	          &export_path,
	          &export_path_size,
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

	NK2_TEST_ASSERT_IS_NULL(
	 "export_path",
	 export_path );

	/* Test error case: the item directory cannot be created
	 */
	result = export_handle_create_default_item_directory(
	          export_handle,
	          0,
	          _SYSTEM_STRING( "Alias" ),
	          5,
	          _SYSTEM_STRING( "nk2_test_non_existing_directory" ),
	          31,
	          &export_path,
	          &export_path_size,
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

/* A path below a file is not reported as non-existing by all platforms
 */
#if !defined( WINAPI ) && !defined( __MINGW32__ )
	/* Test error cases: it cannot be determined if the path exists
	 */
	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "nk2_test_export.nk2/sub" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_create_items_export_path(
	          export_handle,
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

	result = export_handle_create_default_item_directory(
	          export_handle,
	          0,
	          _SYSTEM_STRING( "Alias" ),
	          5,
	          _SYSTEM_STRING( "nk2_test_export.nk2" ),
	          19,
	          &export_path,
	          &export_path_size,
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

	result = export_handle_create_item_file(
	          export_handle,
	          _SYSTEM_STRING( "nk2_test_export.nk2" ),
	          19,
	          _SYSTEM_STRING( "ItemValues.txt" ),
	          14,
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

	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "nk2_test_export" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_create_items_export_path(
	          export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) */

	NK2_TEST_ASSERT_IS_NULL(
	 "export_path",
	 export_path );

	/* Test an item values file that already exists
	 */
	result = libnk2_file_get_item(
	          export_handle->input,
	          0,
	          &item,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_item_values(
	          export_handle,
	          item,
	          _SYSTEM_STRING( "ItemValues.txt" ),
	          14,
	          _SYSTEM_STRING( "nk2_test_export.export/Alias00001" ),
	          33,
	          log_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_create_item_file(
	          export_handle,
	          _SYSTEM_STRING( "nk2_test_export.export/Alias00001" ),
	          33,
	          _SYSTEM_STRING( "ItemValues.txt" ),
	          14,
	          &item_file,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	NK2_TEST_ASSERT_IS_NULL(
	 "item_file",
	 item_file );

	/* Test error case: item file that is not open
	 */
	result = libnk2_item_get_entry_by_index(
	          item,
	          0,
	          &record_entry,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	result = export_handle_export_record_entry(
	          export_handle,
	          item_file,
	          0,
	          record_entry,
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

#if defined( HAVE_NK2_TEST_MEMORY )
	(void) remove(
	        "nk2_test_export.export/Alias00001/ItemValues.txt" );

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

	result = item_file_open(
	          item_file,
	          _SYSTEM_STRING( "nk2_test_export.export/Alias00001/ItemValues.txt" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: missing record entry
	 */
	result = export_handle_export_record_entry(
	          export_handle,
	          item_file,
	          0,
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

	/* Test export_handle_export_record_entry with write, malloc and memcpy failing
	 */
	for( function_index = 0;
	     function_index < number_of_functions;
	     function_index++ )
	{
		for( test_number = 0;
		     test_number < 512;
		     test_number++ )
		{
			*( attempts_before_fail[ function_index ] ) = test_number;

			result = export_handle_export_record_entry(
			          export_handle,
			          item_file,
			          0,
			          record_entry,
			          &error );

			/* The function completed without reaching the failing function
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

	/* Test export_handle_export_item_values with write and malloc failing
	 */
	for( function_index = 0;
	     function_index < 2;
	     function_index++ )
	{
		for( test_number = 0;
		     test_number < 512;
		     test_number++ )
		{
			(void) remove(
			        "nk2_test_export.export/Alias00001/ItemValues.txt" );

			*( attempts_before_fail[ function_index ] ) = test_number;

			result = export_handle_export_item_values(
			          export_handle,
			          item,
			          _SYSTEM_STRING( "ItemValues.txt" ),
			          14,
			          _SYSTEM_STRING( "nk2_test_export.export/Alias00001" ),
			          33,
			          log_handle,
			          &error );

			/* The function completed without reaching the failing function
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

	/* Test export_handle_export_item_values with close failing
	 */
	(void) remove(
	        "nk2_test_export.export/Alias00001/ItemValues.txt" );

	nk2_test_close_attempts_before_fail = 0;

	result = export_handle_export_item_values(
	          export_handle,
	          item,
	          _SYSTEM_STRING( "ItemValues.txt" ),
	          14,
	          _SYSTEM_STRING( "nk2_test_export.export/Alias00001" ),
	          33,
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

	/* Test export_handle_export_alias where the item values cannot be written
	 */
	(void) remove(
	        "nk2_test_export.export/Alias00001/ItemValues.txt" );

	nk2_test_tools_export_handle_remove_directory(
	 "nk2_test_export.export/Alias00001" );

	libcnotify_verbose_set(
	 1 );

	nk2_test_write_attempts_before_fail = 0;

	result = export_handle_export_alias(
	          export_handle,
	          item,
	          0,
	          export_handle->items_export_path,
	          export_handle->items_export_path_size - 1,
	          log_handle,
	          &error );

	nk2_test_write_attempts_before_fail = -1;

	libcnotify_verbose_set(
	 0 );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_NK2_TEST_MEMORY ) */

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

	/* Test without dumping the item values and status information
	 */
	(void) remove(
	        "nk2_test_export.export/Alias00001/ItemValues.txt" );
	(void) remove(
	        "nk2_test_export.export/Alias00002/ItemValues.txt" );
	nk2_test_tools_export_handle_remove_directory(
	 "nk2_test_export.export/Alias00001" );
	nk2_test_tools_export_handle_remove_directory(
	 "nk2_test_export.export/Alias00002" );
	nk2_test_tools_export_handle_remove_directory(
	 "nk2_test_export.export" );

	export_handle->dump_item_values         = 0;
	export_handle->print_status_information = 0;

	result = export_handle_export_file(
	          export_handle,
	          NULL,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	file_stream = file_stream_open(
	               "nk2_test_export.export/Alias00001/ItemValues.txt",
	               FILE_STREAM_BINARY_OPEN_READ );

	NK2_TEST_ASSERT_IS_NULL(
	 "file_stream",
	 file_stream );

	/* Test abort
	 */
	nk2_test_tools_export_handle_remove_directory(
	 "nk2_test_export.export/Alias00001" );
	nk2_test_tools_export_handle_remove_directory(
	 "nk2_test_export.export/Alias00002" );
	nk2_test_tools_export_handle_remove_directory(
	 "nk2_test_export.export" );

	result = export_handle_signal_abort(
	          export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_file(
	          export_handle,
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
	result = export_handle_close(
	          export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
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
	 "error",
	 error );

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = nk2_test_tools_export_handle_file_contains(
	          "nk2_test_export_notify.log",
	          "Exporting aliases.\n"
	          "Exporting alias 1 out of 2.\n"
	          "Exporting alias 2 out of 2.\n"
	          "Exporting aliases.\n"
	          "Exporting aliases.\n"
	          "Exporting aliases.\n" );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_NK2_TEST_MEMORY )
	result = nk2_test_tools_export_handle_file_contains(
	          "nk2_test_export.log",
	          "Unable to export alias item values.\n" );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_NK2_TEST_MEMORY ) */

	nk2_test_tools_export_handle_clean_up();

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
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
	if( item != NULL )
	{
		libnk2_item_free(
		 &item,
		 NULL );
	}
	if( item_file != NULL )
	{
		item_file_free(
		 &item_file,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	return( 0 );
}

/* Tests setting the paths with memory functions failing
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_export_handle_set_path_memory(
     void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	system_character_t *export_path = NULL;
	size_t export_path_size         = 0;
	int result                      = 0;

#if defined( HAVE_NK2_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	int test_number                 = 0;
#endif

	/* Initialize test
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases: an empty target path
	 */
	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	NK2_TEST_ASSERT_IS_NULL(
	 "export_handle->target_path",
	 export_handle->target_path );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          4,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          4,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	NK2_TEST_ASSERT_EQUAL_SIZE(
	 "export_path_size",
	 export_path_size,
	 (size_t) 12 );

	result = system_string_compare(
	          export_path,
	          _SYSTEM_STRING( "base.export" ),
	          12 );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 export_path );

	export_path = NULL;

#if defined( HAVE_NK2_TEST_MEMORY )
	/* Test error cases
	 */
	nk2_test_malloc_attempts_before_fail = 0;

	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "target" ),
	          &error );

	if( nk2_test_malloc_attempts_before_fail != -1 )
	{
		nk2_test_malloc_attempts_before_fail = -1;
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

		NK2_TEST_ASSERT_IS_NULL(
		 "export_handle->target_path",
		 export_handle->target_path );
	}

#if defined( OPTIMIZATION_DISABLED )
	nk2_test_memcpy_attempts_before_fail = 0;

	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "target" ),
	          &error );

	if( nk2_test_memcpy_attempts_before_fail != -1 )
	{
		nk2_test_memcpy_attempts_before_fail = -1;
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

		NK2_TEST_ASSERT_IS_NULL(
		 "export_handle->target_path",
		 export_handle->target_path );
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */

	nk2_test_malloc_attempts_before_fail = 0;

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          4,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
	          &error );

	if( nk2_test_malloc_attempts_before_fail != -1 )
	{
		nk2_test_malloc_attempts_before_fail = -1;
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

		NK2_TEST_ASSERT_IS_NULL(
		 "export_path",
		 export_path );
	}

#if defined( OPTIMIZATION_DISABLED )
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		nk2_test_memcpy_attempts_before_fail = test_number;

		result = export_handle_set_export_path(
		          export_handle,
		          _SYSTEM_STRING( "base" ),
		          4,
		          _SYSTEM_STRING( ".export" ),
		          7,
		          &export_path,
		          &export_path_size,
		          &error );

		if( nk2_test_memcpy_attempts_before_fail != -1 )
		{
			nk2_test_memcpy_attempts_before_fail = -1;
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

			NK2_TEST_ASSERT_IS_NULL(
			 "export_path",
			 export_path );
		}
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */

#endif /* defined( HAVE_NK2_TEST_MEMORY ) */

	/* The path is set if a memory function could not be made to fail
	 */
	if( export_path != NULL )
	{
		memory_free(
		 export_path );

		export_path = NULL;
	}
	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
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
	if( export_path != NULL )
	{
		memory_free(
		 export_path );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBNK2_DLL_IMPORT ) && defined( HAVE_LOCAL_LIBCDATA )

/* Tests the export_handle functions with a damaged input
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_export_handle_damaged_input(
     void )
{
	uint64_t empty_input[ 64 ];

	export_handle_t *export_handle      = NULL;
	item_file_t *item_file              = NULL;
	libcdata_array_t *array             = NULL;
	libcerror_error_t *error            = NULL;
	libnk2_file_t *input                = NULL;
	libnk2_item_t *item                 = NULL;
	libnk2_record_entry_t *record_entry = NULL;
	intptr_t **entries                  = NULL;
	size_t value_data_size              = 0;
	int result                          = 0;

	/* Initialize test
	 */
	nk2_test_tools_export_handle_clean_up();

	result = nk2_test_tools_export_handle_write_source_file(
	          "nk2_test_export.nk2",
	          nk2_test_tools_export_handle_data1,
	          sizeof( nk2_test_tools_export_handle_data1 ) );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_initialize(
	          &export_handle,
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

	input                = export_handle->input;
	export_handle->input = (libnk2_file_t *) empty_input;

	result = export_handle_signal_abort(
	          export_handle,
	          &error );

	export_handle->input = input;
	export_handle->abort = 0;

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_open(
	          export_handle,
	          _SYSTEM_STRING( "nk2_test_export.nk2" ),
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
	array = ( (libnk2_internal_file_t *) export_handle->input )->items_array;

	( (libnk2_internal_file_t *) export_handle->input )->items_array = NULL;

	result = export_handle_export_items(
	          export_handle,
	          export_handle->input,
	          NULL,
	          &error );

	( (libnk2_internal_file_t *) export_handle->input )->items_array = array;

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "nk2_test_export" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_create_items_export_path(
	          export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: an item cannot be retrieved
	 */
	export_handle->notify_stream = tmpfile();

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle->notify_stream",
	 export_handle->notify_stream );

	entries = ( (libcdata_internal_array_t *) ( (libnk2_internal_file_t *) export_handle->input )->items_array )->entries;

	( (libcdata_internal_array_t *) ( (libnk2_internal_file_t *) export_handle->input )->items_array )->entries = NULL;

	result = export_handle_export_items(
	          export_handle,
	          export_handle->input,
	          NULL,
	          &error );

	( (libcdata_internal_array_t *) ( (libnk2_internal_file_t *) export_handle->input )->items_array )->entries = entries;

	file_stream_close(
	 export_handle->notify_stream );

	export_handle->notify_stream = stdout;

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libnk2_file_get_item(
	          export_handle->input,
	          0,
	          &item,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases: item of which the number of entries cannot be retrieved
	 */
	(void) remove(
	        "ItemValues.txt" );

	array = ( (libnk2_internal_item_t *) item )->entries_array;

	( (libnk2_internal_item_t *) item )->entries_array = NULL;

	result = export_handle_export_item_values(
	          export_handle,
	          item,
	          _SYSTEM_STRING( "ItemValues.txt" ),
	          14,
	          _SYSTEM_STRING( "." ),
	          1,
	          NULL,
	          &error );

	( (libnk2_internal_item_t *) item )->entries_array = array;

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error case: item of which an entry cannot be retrieved
	 */
	(void) remove(
	        "ItemValues.txt" );

	entries = ( (libcdata_internal_array_t *) ( (libnk2_internal_item_t *) item )->entries_array )->entries;

	( (libcdata_internal_array_t *) ( (libnk2_internal_item_t *) item )->entries_array )->entries = NULL;

	result = export_handle_export_item_values(
	          export_handle,
	          item,
	          _SYSTEM_STRING( "ItemValues.txt" ),
	          14,
	          _SYSTEM_STRING( "." ),
	          1,
	          NULL,
	          &error );

	( (libcdata_internal_array_t *) ( (libnk2_internal_item_t *) item )->entries_array )->entries = entries;

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	(void) remove(
	        "ItemValues.txt" );

	/* Test error case: record entry with a value data size that exceeds the maximum
	 */
	result = libnk2_item_get_entry_by_index(
	          item,
	          0,
	          &record_entry,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	result = item_file_open(
	          item_file,
	          _SYSTEM_STRING( "ItemValues.txt" ),
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	value_data_size = ( (libnk2_internal_record_entry_t *) record_entry )->value_data_size;

	( (libnk2_internal_record_entry_t *) record_entry )->value_data_size = (size_t) SSIZE_MAX + 1;

	result = export_handle_export_record_entry(
	          export_handle,
	          item_file,
	          0,
	          record_entry,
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
	        "ItemValues.txt" );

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

#if defined( HAVE_NK2_TEST_MEMORY )
	/* Test error case: the input cannot be closed while freeing the export handle
	 */
	nk2_test_close_attempts_before_fail = 0;

	result = export_handle_free(
	          &export_handle,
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	NK2_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	NK2_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	nk2_test_tools_export_handle_clean_up();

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
	if( item != NULL )
	{
		libnk2_item_free(
		 &item,
		 NULL );
	}
	if( item_file != NULL )
	{
		item_file_free(
		 &item_file,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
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
	 "export_handle_initialize",
	 nk2_test_tools_export_handle_initialize );

	NK2_TEST_RUN(
	 "export_handle_free",
	 nk2_test_tools_export_handle_free );

	NK2_TEST_RUN(
	 "export_handle_signal_abort",
	 nk2_test_tools_export_handle_signal_abort );

	NK2_TEST_RUN(
	 "export_handle_set_ascii_codepage",
	 nk2_test_tools_export_handle_set_ascii_codepage );

	NK2_TEST_RUN(
	 "export_handle_set_target_path",
	 nk2_test_tools_export_handle_set_target_path );

	NK2_TEST_RUN(
	 "export_handle_set_export_path",
	 nk2_test_tools_export_handle_set_export_path );

	NK2_TEST_RUN(
	 "export_handle_create_items_export_path",
	 nk2_test_tools_export_handle_create_items_export_path );

	NK2_TEST_RUN(
	 "export_handle_open_close",
	 nk2_test_tools_export_handle_open_close );

	NK2_TEST_RUN(
	 "export_handle_export_file",
	 nk2_test_tools_export_handle_export_file );

	NK2_TEST_RUN(
	 "export_handle_arguments",
	 nk2_test_tools_export_handle_arguments );

	NK2_TEST_RUN(
	 "export_handle_export_items",
	 nk2_test_tools_export_handle_export_items );

	NK2_TEST_RUN(
	 "export_handle_set_path_memory",
	 nk2_test_tools_export_handle_set_path_memory );

#if defined( __GNUC__ ) && !defined( LIBNK2_DLL_IMPORT ) && defined( HAVE_LOCAL_LIBCDATA )

	NK2_TEST_RUN(
	 "export_handle_damaged_input",
	 nk2_test_tools_export_handle_damaged_input );

#endif /* defined( __GNUC__ ) && !defined( LIBNK2_DLL_IMPORT ) && defined( HAVE_LOCAL_LIBCDATA ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
