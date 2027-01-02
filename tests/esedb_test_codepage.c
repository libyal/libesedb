/*
 * Library codepage test program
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
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "esedb_test_libcerror.h"
#include "esedb_test_libesedb.h"
#include "esedb_test_macros.h"
#include "esedb_test_memory.h"
#include "esedb_test_unused.h"

#include "../libesedb/libesedb_codepage.h"

#if defined( HAVE_DEBUG_OUTPUT )

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

/* Tests the libesedb_codepage_get_identifier function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_codepage_get_identifier(
     void )
{
	const char *result_string = NULL;
	size_t result_string_size = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result_string = libesedb_codepage_get_identifier(
	                 65001 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "result_string",
	 result_string );

	result = narrow_string_compare(
	          result_string,
	          "utf-8",
	          5 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result_string_size = narrow_string_length(
	                      result_string );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "result_string_size",
	 result_string_size,
	 (size_t) 5 );

	result_string = libesedb_codepage_get_identifier(
	                 20127 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "result_string",
	 result_string );

	result = narrow_string_compare(
	          result_string,
	          "us-ascii",
	          8 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result_string_size = narrow_string_length(
	                      result_string );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "result_string_size",
	 result_string_size,
	 (size_t) 8 );

	/* Test unsupporteded cases
	 */
	result_string = libesedb_codepage_get_identifier(
	                 0 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "result_string",
	 result_string );

	result = narrow_string_compare(
	          result_string,
	          "_UNKNOWN_",
	          9 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result_string_size = narrow_string_length(
	                      result_string );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "result_string_size",
	 result_string_size,
	 (size_t) 9 );

	result_string = libesedb_codepage_get_identifier(
	                 (uint32_t) -1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "result_string",
	 result_string );

	result = narrow_string_compare(
	          result_string,
	          "_UNKNOWN_",
	          9 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result_string_size = narrow_string_length(
	                      result_string );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "result_string_size",
	 result_string_size,
	 (size_t) 9 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libesedb_codepage_get_description function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_codepage_get_description(
     void )
{
	const char *result_string = NULL;
	size_t result_string_size = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result_string = libesedb_codepage_get_description(
	                 65001 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "result_string",
	 result_string );

	result = narrow_string_compare(
	          result_string,
	          "8-bit Unicode Transformation Format (UTF-8)",
	          43 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result_string_size = narrow_string_length(
	                      result_string );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "result_string_size",
	 result_string_size,
	 (size_t) 43 );

	/* Test unsupporteded cases
	 */
	result_string = libesedb_codepage_get_description(
	                 0 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "result_string",
	 result_string );

	result = narrow_string_compare(
	          result_string,
	          "Unknown",
	          7 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result_string_size = narrow_string_length(
	                      result_string );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "result_string_size",
	 result_string_size,
	 (size_t) 7 );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

#endif /* defined( HAVE_DEBUG_OUTPUT ) */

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

#if defined( HAVE_DEBUG_OUTPUT )
#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

	ESEDB_TEST_RUN(
	 "libesedb_codepage_get_identifier",
	 esedb_test_codepage_get_identifier );

	ESEDB_TEST_RUN(
	 "libesedb_codepage_get_description",
	 esedb_test_codepage_get_description );

#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */
#endif /* defined( HAVE_DEBUG_OUTPUT ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_DEBUG_OUTPUT )
#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */
#endif /* defined( HAVE_DEBUG_OUTPUT ) */
}
