/*
 * Library record_value type test program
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
#include "../libesedb/libesedb_record_value.h"

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

/* The string: "Hello, world!" as an 8-bit (Windows-1252) byte stream
 */
uint8_t esedb_test_record_value_8bit_data[ 13 ] = {
	0x48, 0x65, 0x6c, 0x6c, 0x6f, 0x2c, 0x20, 0x77, 0x6f, 0x72, 0x6c, 0x64, 0x21
};

/* The string: "abcdefghijklmnopqrstuvwxyz" compressed in LZXpress
 * including leading byte 0x18 and uncompressed data size 0x001a
 */
uint8_t esedb_test_record_value_lzxpress_data[ 33 ] = {
	0x18, 0x1a, 0x00, 0x3f, 0x00, 0x00, 0x00, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69,
	0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79,
	0x7a
};

char esedb_test_record_value_expected_utf8_string[ 27 ] = "abcdefghijklmnopqrstuvwxyz";

/* The UTF-8 representation of the LZXpress compressed string
 * the decompressed 26 bytes are interpreted as UTF-16 code units and converted to UTF-8
 */
uint8_t esedb_test_record_value_expected_utf8_lzxpress_string[ 40 ] = {
	0xe6, 0x89, 0xa1, 0xe6, 0x91, 0xa3, 0xe6, 0x99, 0xa5, 0xe6, 0xa1, 0xa7,
	0xe6, 0xa9, 0xa9, 0xe6, 0xb1, 0xab, 0xe6, 0xb9, 0xad, 0xe7, 0x81, 0xaf,
	0xe7, 0x89, 0xb1, 0xe7, 0x91, 0xb3, 0xe7, 0x99, 0xb5, 0xe7, 0xa1, 0xb7,
	0xe7, 0xa9, 0xb9, 0x00
};

/* Tests the libesedb_record_value_get_utf8_string_size function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_record_value_get_utf8_string_size(
     void )
{
	libfvalue_value_t *value        = NULL;
	libcerror_error_t *error        = NULL;
	size_t utf8_string_size         = 0;
	int result                      = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int test_number                 = 0;
#endif

	/* Initialize test
	 */
	result = libfvalue_value_type_initialize(
	          &value,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "value",
	 value );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_set_data(
	          value,
	          esedb_test_record_value_8bit_data,
	          13,
	          LIBFVALUE_CODEPAGE_WINDOWS_1252,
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
	 */
	result = libesedb_record_value_get_utf8_string_size(
	          value,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 14 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_record_value_get_utf8_string_size(
	          NULL,
	          &utf8_string_size,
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

	result = libesedb_record_value_get_utf8_string_size(
	          value,
	          NULL,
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

	result = libfvalue_value_set_data_flags(
	          value,
	          (uint32_t) LIBESEDB_VALUE_FLAG_MULTI_VALUE,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_record_value_get_utf8_string_size(
	          value,
	          &utf8_string_size,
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

	result = libfvalue_value_free(
	          &value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "value",
	 value );

	/* Test with a value without data
	 */
	result = libfvalue_value_type_initialize(
	          &value,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "value",
	 value );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_record_value_get_utf8_string_size(
	          value,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_free(
	          &value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "value",
	 value );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with compressed data
	 */
	result = libfvalue_value_type_initialize(
	          &value,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "value",
	 value );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_set_data(
	          value,
	          esedb_test_record_value_lzxpress_data,
	          33,
	          LIBFVALUE_CODEPAGE_WINDOWS_1252,
	          LIBFVALUE_VALUE_DATA_FLAG_MANAGED,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_set_data_flags(
	          value,
	          (uint32_t) LIBESEDB_VALUE_FLAG_COMPRESSED,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_record_value_get_utf8_string_size(
	          value,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 40 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_ESEDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libesedb_record_value_get_utf8_string_size with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = libesedb_record_value_get_utf8_string_size(
		          value,
		          &utf8_string_size,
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
#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libfvalue_value_free(
	          &value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "value",
	 value );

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
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_record_value_get_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_record_value_get_utf8_string(
     void )
{
	char expected_utf8_string[ 14 ]        = "Hello, world!";

	libfvalue_value_t *value               = NULL;
	libcerror_error_t *error              = NULL;
	size_t utf8_string_size               = 0;
	uint8_t *utf8_string                  = NULL;
	int result                             = 0;

	/* Initialize test
	 */
	result = libfvalue_value_type_initialize(
	          &value,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "value",
	 value );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_set_data(
	          value,
	          esedb_test_record_value_8bit_data,
	          13,
	          LIBFVALUE_CODEPAGE_WINDOWS_1252,
	          LIBFVALUE_VALUE_DATA_FLAG_MANAGED,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_record_value_get_utf8_string_size(
	          value,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 14 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_string = (uint8_t *) memory_allocate(
	                           sizeof( uint8_t ) * utf8_string_size );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "utf8_string",
	 utf8_string );

	/* Test regular cases
	 */
	result = libesedb_record_value_get_utf8_string(
	          value,
	          utf8_string,
	          utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf8_string,
	          expected_utf8_string,
	          utf8_string_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_record_value_get_utf8_string(
	          NULL,
	          utf8_string,
	          utf8_string_size,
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

	result = libesedb_record_value_get_utf8_string(
	          value,
	          NULL,
	          utf8_string_size,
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

	result = libesedb_record_value_get_utf8_string(
	          value,
	          utf8_string,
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

	result = libfvalue_value_set_data_flags(
	          value,
	          (uint32_t) LIBESEDB_VALUE_FLAG_MULTI_VALUE,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_record_value_get_utf8_string(
	          value,
	          utf8_string,
	          utf8_string_size,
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

	memory_free(
	 utf8_string );

	utf8_string = NULL;

	result = libfvalue_value_free(
	          &value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "value",
	 value );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with compressed data
	 */
	result = libfvalue_value_type_initialize(
	          &value,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "value",
	 value );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_set_data(
	          value,
	          esedb_test_record_value_lzxpress_data,
	          33,
	          LIBFVALUE_CODEPAGE_WINDOWS_1252,
	          LIBFVALUE_VALUE_DATA_FLAG_MANAGED,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_set_data_flags(
	          value,
	          (uint32_t) LIBESEDB_VALUE_FLAG_COMPRESSED,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_record_value_get_utf8_string_size(
	          value,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 40 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_string = (uint8_t *) memory_allocate(
	                           sizeof( uint8_t ) * utf8_string_size );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "utf8_string",
	 utf8_string );

	result = libesedb_record_value_get_utf8_string(
	          value,
	          utf8_string,
	          utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          (uint8_t *) utf8_string,
	          esedb_test_record_value_expected_utf8_lzxpress_string,
	          sizeof( uint8_t ) * 40 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 utf8_string );

	utf8_string = NULL;

	/* Clean up
	 */
	result = libfvalue_value_free(
	          &value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "value",
	 value );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( utf8_string != NULL )
	{
		memory_free(
		 utf8_string );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_record_value_get_utf16_string_size function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_record_value_get_utf16_string_size(
     void )
{
	libfvalue_value_t *value = NULL;
	libcerror_error_t *error = NULL;
	size_t utf16_string_size = 0;
	int result               = 0;

	/* Initialize test
	 */
	result = libfvalue_value_type_initialize(
	          &value,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "value",
	 value );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_set_data(
	          value,
	          esedb_test_record_value_8bit_data,
	          13,
	          LIBFVALUE_CODEPAGE_WINDOWS_1252,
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
	 */
	result = libesedb_record_value_get_utf16_string_size(
	          value,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 14 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_record_value_get_utf16_string_size(
	          NULL,
	          &utf16_string_size,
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

	result = libesedb_record_value_get_utf16_string_size(
	          value,
	          NULL,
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

	result = libfvalue_value_set_data_flags(
	          value,
	          (uint32_t) LIBESEDB_VALUE_FLAG_MULTI_VALUE,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_record_value_get_utf16_string_size(
	          value,
	          &utf16_string_size,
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

	result = libfvalue_value_free(
	          &value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "value",
	 value );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with compressed data
	 */
	result = libfvalue_value_type_initialize(
	          &value,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "value",
	 value );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_set_data(
	          value,
	          esedb_test_record_value_lzxpress_data,
	          33,
	          LIBFVALUE_CODEPAGE_WINDOWS_1252,
	          LIBFVALUE_VALUE_DATA_FLAG_MANAGED,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_set_data_flags(
	          value,
	          (uint32_t) LIBESEDB_VALUE_FLAG_COMPRESSED,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_record_value_get_utf16_string_size(
	          value,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 14 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libfvalue_value_free(
	          &value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "value",
	 value );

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
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_record_value_get_utf16_string function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_record_value_get_utf16_string(
     void )
{
	uint16_t expected_utf16_string[ 14 ]    = { 0x48, 0x65, 0x6c, 0x6c, 0x6f, 0x2c, 0x20, 0x77, 0x6f, 0x72, 0x6c, 0x64, 0x21, 0x0000 };

	/* The LZXpress decompressed 26 bytes are interpreted as UTF-16 code units
	 */
	uint16_t expected_utf16_lzxpress_string[ 14 ] = { 0x6261, 0x6463, 0x6665, 0x6867, 0x6a69, 0x6c6b,
	                                                 0x6e6d, 0x706f, 0x7271, 0x7473, 0x7675, 0x7877,
	                                                 0x7a79, 0x0000 };

	libfvalue_value_t *value                      = NULL;
	libcerror_error_t *error                     = NULL;
	size_t utf16_string_size                     = 0;
	uint16_t *utf16_string                       = NULL;
	int result                                    = 0;

	/* Initialize test
	 */
	result = libfvalue_value_type_initialize(
	          &value,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "value",
	 value );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_set_data(
	          value,
	          esedb_test_record_value_8bit_data,
	          13,
	          LIBFVALUE_CODEPAGE_WINDOWS_1252,
	          LIBFVALUE_VALUE_DATA_FLAG_MANAGED,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_record_value_get_utf16_string_size(
	          value,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 14 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_string = (uint16_t *) memory_allocate(
	                             sizeof( uint16_t ) * utf16_string_size );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "utf16_string",
	 utf16_string );

	/* Test regular cases
	 */
	result = libesedb_record_value_get_utf16_string(
	          value,
	          utf16_string,
	          utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf16_string,
	          expected_utf16_string,
	          sizeof( uint16_t ) * 14 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_record_value_get_utf16_string(
	          NULL,
	          utf16_string,
	          utf16_string_size,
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

	result = libesedb_record_value_get_utf16_string(
	          value,
	          NULL,
	          utf16_string_size,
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

	result = libesedb_record_value_get_utf16_string(
	          value,
	          utf16_string,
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

	result = libfvalue_value_set_data_flags(
	          value,
	          (uint32_t) LIBESEDB_VALUE_FLAG_MULTI_VALUE,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_record_value_get_utf16_string(
	          value,
	          utf16_string,
	          utf16_string_size,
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

	memory_free(
	 utf16_string );

	utf16_string = NULL;

	result = libfvalue_value_free(
	          &value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "value",
	 value );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with compressed data
	 */
	result = libfvalue_value_type_initialize(
	          &value,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "value",
	 value );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_set_data(
	          value,
	          esedb_test_record_value_lzxpress_data,
	          33,
	          LIBFVALUE_CODEPAGE_WINDOWS_1252,
	          LIBFVALUE_VALUE_DATA_FLAG_MANAGED,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_value_set_data_flags(
	          value,
	          (uint32_t) LIBESEDB_VALUE_FLAG_COMPRESSED,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_record_value_get_utf16_string_size(
	          value,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 14 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_string = (uint16_t *) memory_allocate(
	                             sizeof( uint16_t ) * utf16_string_size );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "utf16_string",
	 utf16_string );

	result = libesedb_record_value_get_utf16_string(
	          value,
	          utf16_string,
	          utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf16_string,
	          expected_utf16_lzxpress_string,
	          sizeof( uint16_t ) * 14 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 utf16_string );

	utf16_string = NULL;

	/* Clean up
	 */
	result = libfvalue_value_free(
	          &value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "value",
	 value );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( utf16_string != NULL )
	{
		memory_free(
		 utf16_string );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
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
	 "libesedb_record_value_get_utf8_string_size",
	 esedb_test_record_value_get_utf8_string_size );

	ESEDB_TEST_RUN(
	 "libesedb_record_value_get_utf8_string",
	 esedb_test_record_value_get_utf8_string );

	ESEDB_TEST_RUN(
	 "libesedb_record_value_get_utf16_string_size",
	 esedb_test_record_value_get_utf16_string_size );

	ESEDB_TEST_RUN(
	 "libesedb_record_value_get_utf16_string",
	 esedb_test_record_value_get_utf16_string );

#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
