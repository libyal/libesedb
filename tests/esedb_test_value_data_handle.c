/*
 * Library value_data_handle type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif


#include "esedb_test_libcerror.h"
#include "esedb_test_libesedb.h"
#include "esedb_test_libfvalue.h"
#include "esedb_test_macros.h"
#include "esedb_test_memory.h"
#include "esedb_test_unused.h"

#include "../libesedb/libesedb_definitions.h"
#include "../libesedb/libesedb_value_data_handle.h"

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

/* A multi value record data buffer:
 *
 * 2 value entry offsets: 0x0004 and 0x0006
 * followed by the 2 value entry data values: 0x11, 0x22 and 0x33
 */
uint8_t esedb_test_value_data_handle_multi_value_data[ 7 ] = {
	0x04, 0x00, 0x06, 0x00, 0x11, 0x22, 0x33
};

/* A multi value record data buffer missing value entries
 */
uint8_t esedb_test_value_data_handle_missing_value_entries_data[ 2 ] = {
	0x00, 0x00
};

/* A multi value record data buffer with a value offset smaller than the previous one
 */
uint8_t esedb_test_value_data_handle_invalid_value_offset_data[ 4 ] = {
	0x04, 0x00, 0x02, 0x00
};

/* Tests the libesedb_value_data_handle_read_value_entries function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_value_data_handle_read_value_entries(
     void )
{
	libfvalue_data_handle_t *data_handle = NULL;
	uint8_t *value_entry_data            = NULL;
	libcerror_error_t *error             = NULL;
	size_t value_entry_data_size         = 0;
	size_t value_entry_offset            = 0;
	size_t value_entry_size              = 0;
	int encoding                         = 0;
	int number_of_value_entries          = 0;
	int result                           = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests      = 6;
	int number_of_memset_fail_tests      = 1;
	int test_number                      = 0;
#endif

	/* Initialize test
	 */
	result = libfvalue_data_handle_initialize(
	          &data_handle,
	          (int (*)(libfvalue_data_handle_t *, const uint8_t *, size_t, int, uint32_t, libcerror_error_t **)) &libesedb_value_data_handle_read_value_entries,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "data_handle",
	 data_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_data_handle_set_data(
	          data_handle,
	          esedb_test_value_data_handle_multi_value_data,
	          7,
	          0,
	          LIBFVALUE_VALUE_DATA_FLAG_MANAGED,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 * without the multi value flag set
	 */
	result = libesedb_value_data_handle_read_value_entries(
	          data_handle,
	          esedb_test_value_data_handle_multi_value_data,
	          7,
	          0,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_data_handle_get_number_of_value_entries(
	          data_handle,
	          &number_of_value_entries,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_value_entries",
	 number_of_value_entries,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 * with the multi value flag set
	 */
	result = libesedb_value_data_handle_read_value_entries(
	          data_handle,
	          esedb_test_value_data_handle_multi_value_data,
	          7,
	          0,
	          (uint32_t) LIBESEDB_VALUE_FLAG_MULTI_VALUE,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_data_handle_get_number_of_value_entries(
	          data_handle,
	          &number_of_value_entries,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_value_entries",
	 number_of_value_entries,
	 2 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_LOCAL_LIBFVALUE )

	result = libfvalue_data_handle_get_value_entry(
	          data_handle,
	          0,
	          &value_entry_offset,
	          &value_entry_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "value_entry_offset: 0",
	 value_entry_offset,
	 (size_t) 4 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "value_entry_size: 0",
	 value_entry_size,
	 (size_t) 2 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_data_handle_get_value_entry(
	          data_handle,
	          1,
	          &value_entry_offset,
	          &value_entry_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "value_entry_offset: 1",
	 value_entry_offset,
	 (size_t) 6 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "value_entry_size: 1",
	 value_entry_size,
	 (size_t) 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( HAVE_LOCAL_LIBFVALUE ) */

	result = libfvalue_data_handle_get_value_entry_data(
	          data_handle,
	          0,
	          &value_entry_data,
	          &value_entry_data_size,
	          &encoding,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "value_entry_data: 0",
	 value_entry_data );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "value_entry_data_size: 0",
	 value_entry_data_size,
	 (size_t) 2 );

	result = memory_compare(
	          value_entry_data,
	          (uint8_t *) "\x11\x22",
	          2 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_data_handle_get_value_entry_data(
	          data_handle,
	          1,
	          &value_entry_data,
	          &value_entry_data_size,
	          &encoding,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "value_entry_data: 1",
	 value_entry_data );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "value_entry_data_size: 1",
	 value_entry_data_size,
	 (size_t) 1 );

	result = memory_compare(
	          value_entry_data,
	          (uint8_t *) "\x33",
	          1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_value_data_handle_read_value_entries(
	          NULL,
	          esedb_test_value_data_handle_multi_value_data,
	          7,
	          0,
	          0,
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

	result = libesedb_value_data_handle_read_value_entries(
	          data_handle,
	          NULL,
	          7,
	          0,
	          0,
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

	result = libesedb_value_data_handle_read_value_entries(
	          data_handle,
	          esedb_test_value_data_handle_multi_value_data,
	          (size_t) UINT16_MAX + 1,
	          0,
	          0,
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

	/* Test error cases
	 * with the multi value flag set
	 */
	result = libesedb_value_data_handle_read_value_entries(
	          data_handle,
	          esedb_test_value_data_handle_multi_value_data,
	          1,
	          0,
	          (uint32_t) LIBESEDB_VALUE_FLAG_MULTI_VALUE,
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

	result = libesedb_value_data_handle_read_value_entries(
	          data_handle,
	          esedb_test_value_data_handle_multi_value_data,
	          2,
	          0,
	          (uint32_t) LIBESEDB_VALUE_FLAG_MULTI_VALUE,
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

	result = libesedb_value_data_handle_read_value_entries(
	          data_handle,
	          esedb_test_value_data_handle_multi_value_data,
	          5,
	          0,
	          (uint32_t) LIBESEDB_VALUE_FLAG_MULTI_VALUE,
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

	result = libesedb_value_data_handle_read_value_entries(
	          data_handle,
	          esedb_test_value_data_handle_missing_value_entries_data,
	          2,
	          0,
	          (uint32_t) LIBESEDB_VALUE_FLAG_MULTI_VALUE,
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

	result = libesedb_value_data_handle_read_value_entries(
	          data_handle,
	          esedb_test_value_data_handle_invalid_value_offset_data,
	          4,
	          0,
	          (uint32_t) LIBESEDB_VALUE_FLAG_MULTI_VALUE,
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

#if defined( HAVE_ESEDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libesedb_value_data_handle_read_value_entries with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = libesedb_value_data_handle_read_value_entries(
		          data_handle,
		          esedb_test_value_data_handle_multi_value_data,
		          7,
		          0,
		          (uint32_t) LIBESEDB_VALUE_FLAG_MULTI_VALUE,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;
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
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libesedb_value_data_handle_read_value_entries with memset failing
		 */
		esedb_test_memset_attempts_before_fail = test_number;

		result = libesedb_value_data_handle_read_value_entries(
		          data_handle,
		          esedb_test_value_data_handle_multi_value_data,
		          7,
		          0,
		          (uint32_t) LIBESEDB_VALUE_FLAG_MULTI_VALUE,
		          &error );

		if( esedb_test_memset_attempts_before_fail != -1 )
		{
			esedb_test_memset_attempts_before_fail = -1;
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
#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfvalue_data_handle_free(
	          &data_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "data_handle",
	 data_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_handle != NULL )
	{
		libfvalue_data_handle_free(
		 &data_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

	ESEDB_TEST_RUN(
	 "libesedb_value_data_handle_read_value_entries",
	 esedb_test_value_data_handle_read_value_entries );

#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
