/*
 * Tools output functions test program
 *
 * Copyright (C) 2009-2027, Joachim Metz <joachim.metz@gmail.com>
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
#include <types.h>

#include <stdio.h>

#if defined( __clang_analyzer__ )
#include <errno.h>
#endif

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "esedb_test_function_hooks.h"
#include "esedb_test_libcerror.h"
#include "esedb_test_macros.h"
#include "esedb_test_unused.h"

#include "../esedbtools/esedbtools_output.h"

/* Tests the esedbtools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

#if defined( HAVE_ESEDB_TEST_FUNCTION_HOOKS )
	int test_number          = 0;
#endif

	/* Test regular cases
	 */
	result = esedbtools_output_initialize(
	          _IONBF,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if !defined( WINAPI ) && !defined( __MINGW32__ )
	result = esedbtools_output_initialize(
	          _IOLBF,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedbtools_output_initialize(
	          _IOFBF,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) */

	/* Test error cases
	 */
	result = esedbtools_output_initialize(
	          -1,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = esedbtools_output_initialize(
	          42,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_ESEDB_TEST_FUNCTION_HOOKS )

	/* Test esedbtools_output_initialize with setvbuf failing for stdout and stderr
	 */
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		esedb_test_setvbuf_attempts_before_fail = test_number;

		result = esedbtools_output_initialize(
		          _IONBF,
		          &error );

		if( esedb_test_setvbuf_attempts_before_fail != -1 )
		{
			esedb_test_setvbuf_attempts_before_fail = -1;
		}
		else
		{
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			ESEDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_ESEDB_TEST_FUNCTION_HOOKS ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the esedbtools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_output_copyright_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *stream        = NULL;
	void *memset_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 */
	esedbtools_output_copyright_fprint(
	 NULL );

	/* Test regular cases
	 */
	stream = tmpfile();

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	esedbtools_output_copyright_fprint(
	 stream );

	rewind(
	 stream );

#if defined( __clang_analyzer__ )
	(void) errno;
	errno = 0;
#endif
	memset_result = memory_set(
	                 buffer,
	                 0,
	                 sizeof( buffer ) );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	read_count = file_stream_read(
	              stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	ESEDB_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = fclose(
	          stream );

	stream = NULL;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the esedbtools_output_version_fprint function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_output_version_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *stream        = NULL;
	void *memset_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 */
	esedbtools_output_version_fprint(
	 NULL,
	 NULL );

	esedbtools_output_version_fprint(
	 NULL,
	 "test" );

	/* Test regular cases
	 */
	stream = tmpfile();

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	esedbtools_output_version_fprint(
	 stream,
	 NULL );

	esedbtools_output_version_fprint(
	 stream,
	 "test" );

	rewind(
	 stream );

#if defined( __clang_analyzer__ )
	(void) errno;
	errno = 0;
#endif
	memset_result = memory_set(
	                 buffer,
	                 0,
	                 sizeof( buffer ) );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	read_count = file_stream_read(
	              stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	ESEDB_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "test",
	          4 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = fclose(
	          stream );

	stream = NULL;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* Tests the esedbtools_output_version_detailed_fprint function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_output_version_detailed_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *stream        = NULL;
	void *memset_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 */
	esedbtools_output_version_detailed_fprint(
	 NULL,
	 NULL );

	esedbtools_output_version_detailed_fprint(
	 NULL,
	 "test" );

	/* Test regular cases
	 */
	stream = tmpfile();

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	esedbtools_output_version_detailed_fprint(
	 stream,
	 NULL );

	esedbtools_output_version_detailed_fprint(
	 stream,
	 "test" );

	rewind(
	 stream );

#if defined( __clang_analyzer__ )
	(void) errno;
	errno = 0;
#endif
	memset_result = memory_set(
	                 buffer,
	                 0,
	                 sizeof( buffer ) );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	read_count = file_stream_read(
	              stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	ESEDB_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = narrow_string_compare(
	          buffer,
	          "test",
	          4 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = fclose(
	          stream );

	stream = NULL;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( stream != NULL )
	{
		fclose(
		 stream );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc ESEDB_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] ESEDB_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc ESEDB_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] ESEDB_TEST_ATTRIBUTE_UNUSED )
#endif
{
	ESEDB_TEST_UNREFERENCED_PARAMETER( argc )
	ESEDB_TEST_UNREFERENCED_PARAMETER( argv )

	ESEDB_TEST_RUN(
	 "esedbtools_output_initialize",
	 esedb_test_tools_output_initialize );

	ESEDB_TEST_RUN(
	 "esedbtools_output_copyright_fprint",
	 esedb_test_tools_output_copyright_fprint );

	ESEDB_TEST_RUN(
	 "esedbtools_output_version_fprint",
	 esedb_test_tools_output_version_fprint );

	ESEDB_TEST_RUN(
	 "esedbtools_output_version_detailed_fprint",
	 esedb_test_tools_output_version_detailed_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
