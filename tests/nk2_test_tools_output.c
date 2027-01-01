/*
 * Tools output functions test program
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
#include <types.h>

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "nk2_test_libcerror.h"
#include "nk2_test_macros.h"
#include "nk2_test_memory.h"
#include "nk2_test_unused.h"

#include "../nk2tools/nk2tools_output.h"

/* Tests the nk2tools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = nk2tools_output_initialize(
	          _IONBF,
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
	result = nk2tools_output_initialize(
	          -1,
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

/* Tests the nk2tools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_output_copyright_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test NULL stream (no-op)
	 */
	nk2tools_output_copyright_fprint(
	 NULL );

	/* Test regular case
	 */
	stream = tmpfile();

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	nk2tools_output_copyright_fprint(
	 stream );

	if( fclose(
	     stream ) != 0 )
	{
		return( 0 );
	}
	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the nk2tools_output_version_fprint function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_output_version_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test NULL arguments (no-op)
	 */
	nk2tools_output_version_fprint(
	 NULL,
	 "nk2info" );

	stream = tmpfile();

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	nk2tools_output_version_fprint(
	 stream,
	 NULL );

	/* Test regular case
	 */
	nk2tools_output_version_fprint(
	 stream,
	 "nk2info" );

	if( fclose(
	     stream ) != 0 )
	{
		return( 0 );
	}
	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the nk2tools_output_version_detailed_fprint function
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_output_version_detailed_fprint(
     void )
{
	FILE *stream = NULL;

	/* Test NULL arguments (no-op)
	 */
	nk2tools_output_version_detailed_fprint(
	 NULL,
	 "nk2info" );

	stream = tmpfile();

	NK2_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	nk2tools_output_version_detailed_fprint(
	 stream,
	 NULL );

	/* Test regular case
	 */
	nk2tools_output_version_detailed_fprint(
	 stream,
	 "nk2info" );

	if( fclose(
	     stream ) != 0 )
	{
		return( 0 );
	}
	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

#if defined( HAVE_NK2_TEST_MEMORY )

/* Tests the nk2tools_output_initialize function with setvbuf failing
 * Returns 1 if successful or 0 if not
 */
int nk2_test_tools_output_initialize_failure(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;
	int test_number          = 0;

	/* Test error cases: setvbuf of stdout and of stderr failing
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		nk2_test_setvbuf_attempts_before_fail = test_number;

		result = nk2tools_output_initialize(
		          _IONBF,
		          &error );

		nk2_test_setvbuf_attempts_before_fail = -1;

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
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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
	 "nk2tools_output_initialize",
	 nk2_test_tools_output_initialize );

	NK2_TEST_RUN(
	 "nk2tools_output_copyright_fprint",
	 nk2_test_tools_output_copyright_fprint );

	NK2_TEST_RUN(
	 "nk2tools_output_version_fprint",
	 nk2_test_tools_output_version_fprint );

	NK2_TEST_RUN(
	 "nk2tools_output_version_detailed_fprint",
	 nk2_test_tools_output_version_detailed_fprint );

#if defined( HAVE_NK2_TEST_MEMORY )

	NK2_TEST_RUN(
	 "nk2tools_output_initialize_failure",
	 nk2_test_tools_output_initialize_failure );

#endif /* defined( HAVE_NK2_TEST_MEMORY ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

