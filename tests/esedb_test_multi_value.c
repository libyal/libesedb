/*
 * Library multi_value type test program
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

#if !defined( LIBESEDB_DEPRECATED )
#define LIBESEDB_DEPRECATED
#endif

#include <common.h>
#include <byte_stream.h>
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

#include "../libesedb/libesedb_catalog_definition.h"
#include "../libesedb/libesedb_definitions.h"
#include "../libesedb/libesedb_multi_value.h"
#include "../libesedb/libesedb_value_data_handle.h"

/* Tests the libesedb_multi_value_free function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libesedb_multi_value_free(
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

	return( 1 );
on_error:
	libcerror_error_free(
	 &error );

	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

/* A multi value 8-bit integer record data buffer
 * with two values: 1 and 2
 */
uint8_t esedb_test_multi_value_8bit_data[ 6 ] = {
	0x04, 0x00, 0x05, 0x00, 0x01, 0x02
};

/* A multi value 16-bit integer record data buffer
 * with two values: 0x2211 and 0x4433
 */
uint8_t esedb_test_multi_value_16bit_data[ 8 ] = {
	0x04, 0x00, 0x06, 0x00, 0x11, 0x22, 0x33, 0x44
};

/* A multi value 32-bit integer record data buffer
 * with two values: 0x44332211 and 0x88776655
 */
uint8_t esedb_test_multi_value_32bit_data[ 12 ] = {
	0x04, 0x00, 0x08, 0x00, 0x11, 0x22, 0x33, 0x44,
	0x55, 0x66, 0x77, 0x88
};

/* A multi value 64-bit integer record data buffer
 * with two values: 0x8877665544332211 and 0x9988776655443322
 */
uint8_t esedb_test_multi_value_64bit_data[ 20 ] = {
	0x04, 0x00, 0x0C, 0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88,
	0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99
};

/* A multi value 32-bit floating point record data buffer
 * with two values: 1.5 and 1.0
 */
uint8_t esedb_test_multi_value_float32_data[ 12 ] = {
	0x04, 0x00, 0x08, 0x00, 0x00, 0x00, 0xC0, 0x3F,
	0x00, 0x00, 0x80, 0x3F
};

/* A multi value 64-bit floating point record data buffer
 * with two values: 3.0 and 0.5
 */
uint8_t esedb_test_multi_value_float64_data[ 20 ] = {
	0x04, 0x00, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x40,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x3F
};

/* A multi value date time (FILETIME 64-bit) record data buffer
 * with two values: 0x1234567890123456 and 0xDEADBEEF
 */
uint8_t esedb_test_multi_value_filetime_data[ 20 ] = {
	0x04, 0x00, 0x0C, 0x00, 0x56, 0x34, 0x12, 0x90, 0x78, 0x56, 0x34, 0x12,
	0xEF, 0xBE, 0xAD, 0xDE, 0x00, 0x00, 0x00, 0x00
};

/* A multi value text record data buffer
 * with two values: "Hi" and "Yo"
 */
uint8_t esedb_test_multi_value_text_data[ 8 ] = {
	0x04, 0x00, 0x06, 0x00, 0x48, 0x69, 0x59, 0x6f
};

/* A multi value binary data record data buffer
 * with two values: 0xAA, 0xBB, 0xCC and 0xDD, 0xEE
 */
uint8_t esedb_test_multi_value_binary_data[ 9 ] = {
	0x04, 0x00, 0x07, 0x00, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE
};

/* The sequence: abcdefghijklmnopqrstuvwxyz compressed in LZXpress
 * including leading byte 0x18 and uncompressed data size 0x001a
 */
uint8_t esedb_test_multi_value_lzxpress_data[ 33 ] = {
	0x18, 0x1a, 0x00, 0x3f, 0x00, 0x00, 0x00, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69,
	0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79,
	0x7a
};

/* The UTF-8 representation of the LZXpress compressed string
 * the decompressed 26 bytes are interpreted as UTF-16 code units and converted to UTF-8
 */
uint8_t esedb_test_multi_value_expected_utf8_lzxpress_string[ 40 ] = {
	0xe6, 0x89, 0xa1, 0xe6, 0x91, 0xa3, 0xe6, 0x99, 0xa5, 0xe6, 0xa1, 0xa7,
	0xe6, 0xa9, 0xa9, 0xe6, 0xb1, 0xab, 0xe6, 0xb9, 0xad, 0xe7, 0x81, 0xaf,
	0xe7, 0x89, 0xb1, 0xe7, 0x91, 0xb3, 0xe7, 0x99, 0xb5, 0xe7, 0xa1, 0xb7,
	0xe7, 0xa9, 0xb9, 0x00
};

/* The UTF-16 code units of the LZXpress compressed string
 * the decompressed 26 bytes are interpreted as UTF-16LE code units
 */
uint16_t esedb_test_multi_value_expected_utf16_lzxpress_string[ 14 ] = {
	0x6261, 0x6463, 0x6665, 0x6867, 0x6a69, 0x6c6b, 0x6e6d,
	0x706f, 0x7271, 0x7473, 0x7675, 0x7877, 0x7a79, 0x0000
};

/* Creates a catalog definition, a record value initialized from a fixture
 * and a multi value referencing them, following the way
 * libesedb_record_get_multi_value creates multi values
 * Returns 1 if successful or -1 on error
 */
static int esedb_test_multi_value_setup(
    uint32_t column_type,
    int value_type,
    uint8_t *data,
    size_t data_size,
    int encoding,
    libesedb_multi_value_t **multi_value,
    libfvalue_value_t **record_value,
    libesedb_catalog_definition_t **column_catalog_definition,
    libcerror_error_t **error )
{
	libfvalue_data_handle_t *value_data_handle = NULL;
	uint16_t value_16bit                       = 0;
	uint16_t value_entry_offset                = 0;
	uint16_t value_entry_size                  = 0;
	int number_of_value_entries                = 0;
	int value_entry_offset_index               = 0;
	int value_entry_index                      = -1;
	int value_data_offset                      = 0;
	int result                                 = 0;

	result = libesedb_catalog_definition_initialize(
	          column_catalog_definition,
	          error );

	if( result != 1 || *column_catalog_definition == NULL )
	{
		goto on_error;
	}
	( *column_catalog_definition )->column_type = column_type;

	result = libfvalue_data_handle_initialize(
	          &value_data_handle,
	          (int (*)(libfvalue_data_handle_t *, const uint8_t *, size_t, int, uint32_t, libcerror_error_t **)) &libesedb_value_data_handle_read_value_entries,
	          error );

	if( result != 1 || value_data_handle == NULL )
	{
		goto on_error;
	}
	result = libfvalue_data_handle_set_data(
	          value_data_handle,
	          data,
	          data_size,
	          encoding,
	          LIBFVALUE_VALUE_DATA_FLAG_MANAGED,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libfvalue_value_type_initialize_with_data_handle(
	          record_value,
	          value_type,
	          value_data_handle,
	          LIBFVALUE_VALUE_FLAG_DATA_HANDLE_MANAGED,
	          error );

	if( result != 1 || *record_value == NULL )
	{
		goto on_error;
	}
	/* Ownership of the value data handle is transferred to the record value
	 */
	value_data_handle = NULL;

	if( data_size < 2 )
	{
		goto on_error;
	}
	/* The first 2 bytes contain the offset to the first value
	 * there is an offset for every value
	 * therefore first offset / 2 = the number of value entries
	 */
	byte_stream_copy_to_uint16_little_endian(
	 data,
	 value_16bit );

	value_entry_offset = value_16bit & 0x7fff;

	number_of_value_entries = value_entry_offset / 2;

	if( number_of_value_entries == 0 )
	{
		goto on_error;
	}
	for( value_entry_offset_index = 1;
	     value_entry_offset_index < number_of_value_entries;
	     value_entry_offset_index++ )
	{
		value_data_offset += 2;

		if( value_data_offset + 2 > data_size )
		{
			goto on_error;
		}
		byte_stream_copy_to_uint16_little_endian(
		 &( data[ value_data_offset ] ),
		 value_16bit );

		value_16bit &= 0x7fff;

		if( value_16bit < value_entry_offset )
		{
			goto on_error;
		}
		value_entry_size = (uint16_t) ( value_16bit - value_entry_offset );

		result = libfvalue_value_append_entry(
		          *record_value,
		          &value_entry_index,
		          (size_t) value_entry_offset,
		          (size_t) value_entry_size,
		          error );

		if( result != 1 )
		{
			goto on_error;
		}
		value_entry_offset = value_16bit;
	}
	value_entry_size = (uint16_t) data_size - value_entry_offset;

	result = libfvalue_value_append_entry(
	          *record_value,
	          &value_entry_index,
	          (size_t) value_entry_offset,
	          (size_t) value_entry_size,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libesedb_multi_value_initialize(
	          multi_value,
	          *column_catalog_definition,
	          *record_value,
	          error );

	if( result != 1 || *multi_value == NULL )
	{
		goto on_error;
	}
	return( 1 );

on_error:
	if( value_data_handle != NULL )
	{
		libfvalue_data_handle_free(
		 &value_data_handle,
		 NULL );
	}
	if( *record_value != NULL )
	{
		libfvalue_value_free(
		 record_value,
		 NULL );
	}
	if( *column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 column_catalog_definition,
		 NULL );
	}
	if( *multi_value != NULL )
	{
		libesedb_multi_value_free(
		 multi_value,
		 NULL );
	}
	return( -1 );
}

/* Creates a catalog definition, a compressed record value and
 * a multi value referencing them
 * If data is NULL the record value has no data
 * Returns 1 if successful or -1 on error
 */
static int esedb_test_multi_value_setup_compressed(
     uint32_t column_type,
     int value_type,
     uint8_t *data,
     size_t data_size,
     libesedb_multi_value_t **multi_value,
     libfvalue_value_t **record_value,
     libesedb_catalog_definition_t **column_catalog_definition,
     libcerror_error_t **error )
{
	int result = 0;

	result = libesedb_catalog_definition_initialize(
	          column_catalog_definition,
	          error );

	if( result != 1 || *column_catalog_definition == NULL )
	{
		goto on_error;
	}
	( *column_catalog_definition )->column_type = column_type;

	result = libfvalue_value_type_initialize(
	          record_value,
	          value_type,
	          error );

	if( result != 1 || *record_value == NULL )
	{
		goto on_error;
	}
	if( data != NULL )
	{
		result = libfvalue_value_set_data(
		          *record_value,
		          data,
		          data_size,
		          LIBFVALUE_CODEPAGE_WINDOWS_1252,
		          LIBFVALUE_VALUE_DATA_FLAG_MANAGED,
		          error );

		if( result != 1 )
		{
			goto on_error;
		}
	}
	result = libfvalue_value_set_data_flags(
	          *record_value,
	          (uint32_t) LIBESEDB_VALUE_FLAG_COMPRESSED,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = libesedb_multi_value_initialize(
	          multi_value,
	          *column_catalog_definition,
	          *record_value,
	          error );

	if( result != 1 || *multi_value == NULL )
	{
		goto on_error;
	}
	return( 1 );

on_error:
	if( *record_value != NULL )
	{
		libfvalue_value_free(
		 record_value,
		 NULL );
	}
	if( *column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 column_catalog_definition,
		 NULL );
	}
	if( *multi_value != NULL )
	{
		libesedb_multi_value_free(
		 multi_value,
		 NULL );
	}
	return( -1 );
}

/* Cleans up a multi value and the catalog definition and record value it was initialized with
 * Returns 1 if successful or -1 on error
 */
static int esedb_test_multi_value_teardown(
    libesedb_multi_value_t **multi_value,
    libfvalue_value_t **record_value,
    libesedb_catalog_definition_t **column_catalog_definition,
    libcerror_error_t **error )
{
	if( libesedb_multi_value_free(
	     multi_value,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( *multi_value != NULL )
	{
		goto on_error;
	}
	if( *record_value != NULL )
	{
		if( libfvalue_value_free(
		     record_value,
		     error ) != 1
		 || *record_value != NULL )
		{
			goto on_error;
		}
	}
	if( *column_catalog_definition != NULL )
	{
		if( libesedb_catalog_definition_free(
		     column_catalog_definition,
		     error ) != 1
		 || *column_catalog_definition != NULL )
		{
			goto on_error;
		}
	}
	return( 1 );

on_error:
	return( -1 );
}

/* Tests the libesedb_multi_value_initialize function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_initialize(
     void )
{
	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	int result                                               = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests                          = 2;
	int number_of_memset_fail_tests                          = 1;
	int test_number                                          = 0;
#endif

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_8BIT_UNSIGNED,
	          LIBFVALUE_VALUE_TYPE_UNSIGNED_INTEGER_8BIT,
	          esedb_test_multi_value_8bit_data,
	          6,
	          LIBFVALUE_ENDIAN_LITTLE,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "value",
	 value );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "column_catalog_definition",
	 column_catalog_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "multi_value",
	 multi_value );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "value",
	 value );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "column_catalog_definition",
	 column_catalog_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_initialize(
	          NULL,
	          NULL,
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

	multi_value = (libesedb_multi_value_t *) 0x12345678UL;

	result = libesedb_multi_value_initialize(
	          &multi_value,
	          NULL,
	          NULL,
	          &error );

	multi_value = NULL;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "multi_value",
	 multi_value );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_8BIT_UNSIGNED,
	          LIBFVALUE_VALUE_TYPE_UNSIGNED_INTEGER_8BIT,
	          esedb_test_multi_value_8bit_data,
	          6,
	          LIBFVALUE_ENDIAN_LITTLE,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_initialize(
	          &multi_value,
	          column_catalog_definition,
	          value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libesedb_multi_value_initialize(
	          NULL,
	          column_catalog_definition,
	          value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "multi_value",
	 multi_value );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "value",
	 value );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "column_catalog_definition",
	 column_catalog_definition );

	/* Test error cases
	 * without a record value
	 */
	result = libesedb_catalog_definition_initialize(
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "column_catalog_definition",
	 column_catalog_definition );

	result = libesedb_multi_value_initialize(
	          &multi_value,
	          column_catalog_definition,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "multi_value",
	 multi_value );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libesedb_catalog_definition_free(
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "column_catalog_definition",
	 column_catalog_definition );

#if defined( HAVE_ESEDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libesedb_multi_value_initialize with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = esedb_test_multi_value_setup(
		          (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_8BIT_UNSIGNED,
		          LIBFVALUE_VALUE_TYPE_UNSIGNED_INTEGER_8BIT,
		          esedb_test_multi_value_8bit_data,
		          6,
		          0,
		          &multi_value,
		          &value,
		          &column_catalog_definition,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			ESEDB_TEST_ASSERT_IS_NOT_NULL(
			 "multi_value",
			 multi_value );

			ESEDB_TEST_ASSERT_IS_NOT_NULL(
			 "value",
			 value );

			ESEDB_TEST_ASSERT_IS_NOT_NULL(
			 "column_catalog_definition",
			 column_catalog_definition );

			result = esedb_test_multi_value_teardown(
			          &multi_value,
			          &value,
			          &column_catalog_definition,
			          &error );

			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			ESEDB_TEST_ASSERT_IS_NULL(
			 "multi_value",
			 multi_value );

			ESEDB_TEST_ASSERT_IS_NULL(
			 "value",
			 value );

			ESEDB_TEST_ASSERT_IS_NULL(
			 "column_catalog_definition",
			 column_catalog_definition );

			ESEDB_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		else
		{
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			ESEDB_TEST_ASSERT_IS_NULL(
			 "multi_value",
			 multi_value );

			ESEDB_TEST_ASSERT_IS_NULL(
			 "value",
			 value );

			ESEDB_TEST_ASSERT_IS_NULL(
			 "column_catalog_definition",
			 column_catalog_definition );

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
		/* Test libesedb_multi_value_initialize with memset failing
		 */
		esedb_test_memset_attempts_before_fail = test_number;

		result = esedb_test_multi_value_setup(
		          (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_8BIT_UNSIGNED,
		          LIBFVALUE_VALUE_TYPE_UNSIGNED_INTEGER_8BIT,
		          esedb_test_multi_value_8bit_data,
		          6,
		          0,
		          &multi_value,
		          &value,
		          &column_catalog_definition,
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

			ESEDB_TEST_ASSERT_IS_NULL(
			 "multi_value",
			 multi_value );

			ESEDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_column_type function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_column_type(
     void )
{
	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	uint32_t column_type                                     = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_8BIT_UNSIGNED,
	          LIBFVALUE_VALUE_TYPE_UNSIGNED_INTEGER_8BIT,
	          esedb_test_multi_value_8bit_data,
	          6,
	          LIBFVALUE_ENDIAN_LITTLE,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_column_type(
	          multi_value,
	          &column_type,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "column_type",
	 column_type,
	 (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_8BIT_UNSIGNED );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_column_type(
	          NULL,
	          &column_type,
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

	result = libesedb_multi_value_get_column_type(
	          multi_value,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_number_of_values function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_number_of_values(
     void )
{
	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	int number_of_values                                     = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_8BIT_UNSIGNED,
	          LIBFVALUE_VALUE_TYPE_UNSIGNED_INTEGER_8BIT,
	          esedb_test_multi_value_8bit_data,
	          6,
	          LIBFVALUE_ENDIAN_LITTLE,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_number_of_values(
	          multi_value,
	          &number_of_values,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_values",
	 number_of_values,
	 2 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_number_of_values(
	          NULL,
	          &number_of_values,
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

	result = libesedb_multi_value_get_number_of_values(
	          multi_value,
	          NULL,
	          &error );

	/* Note the function sets an error but still returns 1
	 * when the underlying function fails
	 */
	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_data_size function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_data_size(
     void )
{
	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	size_t value_data_size                                   = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_8BIT_UNSIGNED,
	          LIBFVALUE_VALUE_TYPE_UNSIGNED_INTEGER_8BIT,
	          esedb_test_multi_value_8bit_data,
	          6,
	          LIBFVALUE_ENDIAN_LITTLE,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_data_size(
	          multi_value,
	          0,
	          &value_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "value_data_size: 0",
	 value_data_size,
	 (size_t) 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_multi_value_get_value_data_size(
	          multi_value,
	          1,
	          &value_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "value_data_size: 1",
	 value_data_size,
	 (size_t) 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_data_size(
	          NULL,
	          0,
	          &value_data_size,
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

	result = libesedb_multi_value_get_value_data_size(
	          multi_value,
	          0,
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

	result = libesedb_multi_value_get_value_data_size(
	          multi_value,
	          2,
	          &value_data_size,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_data function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_data(
     void )
{
	uint8_t value_data[ 8 ];

	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_BINARY_DATA,
	          LIBFVALUE_VALUE_TYPE_BINARY_DATA,
	          esedb_test_multi_value_binary_data,
	          9,
	          LIBFVALUE_ENDIAN_LITTLE,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_data(
	          multi_value,
	          0,
	          value_data,
	          3,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          value_data,
	          (uint8_t *) "\xAA\xBB\xCC",
	          3 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_multi_value_get_value_data(
	          multi_value,
	          1,
	          value_data,
	          2,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          value_data,
	          (uint8_t *) "\xDD\xEE",
	          2 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_data(
	          NULL,
	          0,
	          value_data,
	          3,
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

	result = libesedb_multi_value_get_value_data(
	          multi_value,
	          0,
	          NULL,
	          3,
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

	result = libesedb_multi_value_get_value_data(
	          multi_value,
	          0,
	          value_data,
	          2,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value(
     void )
{
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	libfvalue_value_t *value                                 = NULL;
	uint8_t *value_data                                      = NULL;
	size_t value_data_size                                   = 0;
	uint32_t column_type                                     = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_BINARY_DATA,
	          LIBFVALUE_VALUE_TYPE_BINARY_DATA,
	          esedb_test_multi_value_binary_data,
	          9,
	          LIBFVALUE_ENDIAN_LITTLE,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value(
	          multi_value,
	          0,
	          &column_type,
	          &value_data,
	          &value_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "column_type",
	 column_type,
	 (uint32_t) LIBESEDB_COLUMN_TYPE_BINARY_DATA );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "value_data: 0",
	 value_data );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "value_data_size: 0",
	 value_data_size,
	 (size_t) 3 );

	result = memory_compare(
	          value_data,
	          (uint8_t *) "\xAA\xBB\xCC",
	          3 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_multi_value_get_value(
	          multi_value,
	          1,
	          &column_type,
	          &value_data,
	          &value_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "value_data: 1",
	 value_data );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "value_data_size: 1",
	 value_data_size,
	 (size_t) 2 );

	result = memory_compare(
	          value_data,
	          (uint8_t *) "\xDD\xEE",
	          2 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value(
	          NULL,
	          0,
	          &column_type,
	          &value_data,
	          &value_data_size,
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

	result = libesedb_multi_value_get_value(
	          multi_value,
	          0,
	          NULL,
	          &value_data,
	          &value_data_size,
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

	result = libesedb_multi_value_get_value(
	          multi_value,
	          2,
	          &column_type,
	          &value_data,
	          &value_data_size,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_8bit function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_8bit(
     void )
{
	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	uint8_t value_8bit                                       = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_8BIT_UNSIGNED,
	          LIBFVALUE_VALUE_TYPE_UNSIGNED_INTEGER_8BIT,
	          esedb_test_multi_value_8bit_data,
	          6,
	          LIBFVALUE_ENDIAN_LITTLE,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_8bit(
	          multi_value,
	          0,
	          &value_8bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT8(
	 "value_8bit: 0",
	 value_8bit,
	 (uint8_t) 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_multi_value_get_value_8bit(
	          multi_value,
	          1,
	          &value_8bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT8(
	 "value_8bit: 1",
	 value_8bit,
	 (uint8_t) 2 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_8bit(
	          NULL,
	          0,
	          &value_8bit,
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

	result = libesedb_multi_value_get_value_8bit(
	          multi_value,
	          0,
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

	result = libesedb_multi_value_get_value_8bit(
	          multi_value,
	          2,
	          &value_8bit,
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

	/* Test with an unsupporteded column type
	 */
	column_catalog_definition->column_type = (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_16BIT_UNSIGNED;

	result = libesedb_multi_value_get_value_8bit(
	          multi_value,
	          0,
	          &value_8bit,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_16bit function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_16bit(
     void )
{
	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	uint16_t value_16bit                                     = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_16BIT_SIGNED,
	          LIBFVALUE_VALUE_TYPE_INTEGER_16BIT,
	          esedb_test_multi_value_16bit_data,
	          8,
	          LIBFVALUE_ENDIAN_LITTLE,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_16bit(
	          multi_value,
	          0,
	          &value_16bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT16(
	 "value_16bit: 0",
	 value_16bit,
	 (uint16_t) 0x2211 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_multi_value_get_value_16bit(
	          multi_value,
	          1,
	          &value_16bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT16(
	 "value_16bit: 1",
	 value_16bit,
	 (uint16_t) 0x4433 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_16bit(
	          NULL,
	          0,
	          &value_16bit,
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

	result = libesedb_multi_value_get_value_16bit(
	          multi_value,
	          0,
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

	result = libesedb_multi_value_get_value_16bit(
	          multi_value,
	          2,
	          &value_16bit,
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

	/* Test with an unsupporteded column type
	 */
	column_catalog_definition->column_type = (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_8BIT_UNSIGNED;

	result = libesedb_multi_value_get_value_16bit(
	          multi_value,
	          0,
	          &value_16bit,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_32bit function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_32bit(
     void )
{
	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	uint32_t value_32bit                                     = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_32BIT_SIGNED,
	          LIBFVALUE_VALUE_TYPE_INTEGER_32BIT,
	          esedb_test_multi_value_32bit_data,
	          12,
	          LIBFVALUE_ENDIAN_LITTLE,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_32bit(
	          multi_value,
	          0,
	          &value_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit: 0",
	 value_32bit,
	 (uint32_t) 0x44332211 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_multi_value_get_value_32bit(
	          multi_value,
	          1,
	          &value_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit: 1",
	 value_32bit,
	 (uint32_t) 0x88776655 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_32bit(
	          NULL,
	          0,
	          &value_32bit,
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

	result = libesedb_multi_value_get_value_32bit(
	          multi_value,
	          0,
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

	result = libesedb_multi_value_get_value_32bit(
	          multi_value,
	          2,
	          &value_32bit,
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

	/* Test with an unsupporteded column type
	 */
	column_catalog_definition->column_type = (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_8BIT_UNSIGNED;

	result = libesedb_multi_value_get_value_32bit(
	          multi_value,
	          0,
	          &value_32bit,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_64bit function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_64bit(
     void )
{
	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	uint64_t value_64bit                                     = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_64BIT_SIGNED,
	          LIBFVALUE_VALUE_TYPE_INTEGER_64BIT,
	          esedb_test_multi_value_64bit_data,
	          20,
	          LIBFVALUE_ENDIAN_LITTLE,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_64bit(
	          multi_value,
	          0,
	          &value_64bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit: 0",
	 value_64bit,
	 (uint64_t) 0x8877665544332211UL );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_multi_value_get_value_64bit(
	          multi_value,
	          1,
	          &value_64bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit: 1",
	 value_64bit,
	 (uint64_t) 0x9988776655443322UL );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_64bit(
	          NULL,
	          0,
	          &value_64bit,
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

	result = libesedb_multi_value_get_value_64bit(
	          multi_value,
	          0,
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

	result = libesedb_multi_value_get_value_64bit(
	          multi_value,
	          2,
	          &value_64bit,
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

	/* Test with an unsupporteded column type
	 */
	column_catalog_definition->column_type = (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_8BIT_UNSIGNED;

	result = libesedb_multi_value_get_value_64bit(
	          multi_value,
	          0,
	          &value_64bit,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_floating_point_32bit function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_floating_point_32bit(
     void )
{
	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	float value_32bit                                        = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_FLOAT_32BIT,
	          LIBFVALUE_VALUE_TYPE_FLOATING_POINT_32BIT,
	          esedb_test_multi_value_float32_data,
	          12,
	          LIBFVALUE_ENDIAN_LITTLE,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_floating_point_32bit(
	          multi_value,
	          0,
	          &value_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Note libfvalue stores floating point values as 64-bit integers
	 * therefore a 32-bit value copied from a 4 byte stream is
	 * reinterpreted as a 64-bit value resulting in (a rounded) zero
	 */
	ESEDB_TEST_ASSERT_EQUAL_FLOAT(
	 "value_32bit: 0",
	 value_32bit,
	 0.0F );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_multi_value_get_value_floating_point_32bit(
	          multi_value,
	          1,
	          &value_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_FLOAT(
	 "value_32bit: 1",
	 value_32bit,
	 0.0F );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_floating_point_32bit(
	          NULL,
	          0,
	          &value_32bit,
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

	result = libesedb_multi_value_get_value_floating_point_32bit(
	          multi_value,
	          0,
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

	/* Test with an unsupporteded column type
	 */
	column_catalog_definition->column_type = (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_8BIT_UNSIGNED;

	result = libesedb_multi_value_get_value_floating_point_32bit(
	          multi_value,
	          0,
	          &value_32bit,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_floating_point_64bit function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_floating_point_64bit(
     void )
{
	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	double value_64bit                                       = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_DOUBLE_64BIT,
	          LIBFVALUE_VALUE_TYPE_FLOATING_POINT_64BIT,
	          esedb_test_multi_value_float64_data,
	          20,
	          LIBFVALUE_ENDIAN_LITTLE,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_floating_point_64bit(
	          multi_value,
	          0,
	          &value_64bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_FLOAT(
	 "value_64bit: 0",
	 value_64bit,
	 3.0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_multi_value_get_value_floating_point_64bit(
	          multi_value,
	          1,
	          &value_64bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_FLOAT(
	 "value_64bit: 1",
	 value_64bit,
	 0.5 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_floating_point_64bit(
	          NULL,
	          0,
	          &value_64bit,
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

	result = libesedb_multi_value_get_value_floating_point_64bit(
	          multi_value,
	          0,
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

	/* Test with an unsupporteded column type
	 */
	column_catalog_definition->column_type = (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_8BIT_UNSIGNED;

	result = libesedb_multi_value_get_value_floating_point_64bit(
	          multi_value,
	          0,
	          &value_64bit,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_filetime function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_filetime(
     void )
{
	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	uint64_t value_filetime                                  = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_DATE_TIME,
	          LIBFVALUE_VALUE_TYPE_FILETIME,
	          esedb_test_multi_value_filetime_data,
	          20,
	          LIBFVALUE_ENDIAN_LITTLE,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_filetime(
	          multi_value,
	          0,
	          &value_filetime,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT64(
	 "value_filetime: 0",
	 value_filetime,
	 (uint64_t) 0x1234567890123456UL );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_multi_value_get_value_filetime(
	          multi_value,
	          1,
	          &value_filetime,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT64(
	 "value_filetime: 1",
	 value_filetime,
	 (uint64_t) 0xDEADBEEFUL );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_filetime(
	          NULL,
	          0,
	          &value_filetime,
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

	result = libesedb_multi_value_get_value_filetime(
	          multi_value,
	          0,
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

	/* Test with an unsupporteded column type
	 */
	column_catalog_definition->column_type = (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_64BIT_SIGNED;

	result = libesedb_multi_value_get_value_filetime(
	          multi_value,
	          0,
	          &value_filetime,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_utf8_string_size function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_utf8_string_size(
     void )
{
	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	size_t utf8_string_size                                  = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_TEXT,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          esedb_test_multi_value_text_data,
	          8,
	          LIBFVALUE_CODEPAGE_WINDOWS_1252,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_utf8_string_size(
	          multi_value,
	          0,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size: 0",
	 utf8_string_size,
	 (size_t) 3 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_multi_value_get_value_utf8_string_size(
	          multi_value,
	          1,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size: 1",
	 utf8_string_size,
	 (size_t) 3 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_utf8_string_size(
	          NULL,
	          0,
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

	result = libesedb_multi_value_get_value_utf8_string_size(
	          multi_value,
	          0,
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

	/* Test with an unsupporteded column type
	 */
	column_catalog_definition->column_type = (uint32_t) LIBESEDB_COLUMN_TYPE_BINARY_DATA;

	result = libesedb_multi_value_get_value_utf8_string_size(
	          multi_value,
	          0,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_utf8_string(
     void )
{
	uint8_t utf8_string[ 8 ]                       = { 0 };

	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	libfvalue_value_t *value                                 = NULL;
	size_t utf8_string_size                                  = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_TEXT,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          esedb_test_multi_value_text_data,
	          8,
	          LIBFVALUE_CODEPAGE_WINDOWS_1252,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_utf8_string_size(
	          multi_value,
	          0,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size: 0",
	 utf8_string_size,
	 (size_t) 3 );

	result = libesedb_multi_value_get_value_utf8_string(
	          multi_value,
	          0,
	          utf8_string,
	          utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf8_string,
	          "Hi",
	          3 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_multi_value_get_value_utf8_string_size(
	          multi_value,
	          1,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_multi_value_get_value_utf8_string(
	          multi_value,
	          1,
	          utf8_string,
	          utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf8_string,
	          "Yo",
	          3 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_utf8_string(
	          NULL,
	          0,
	          utf8_string,
	          3,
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

	result = libesedb_multi_value_get_value_utf8_string(
	          multi_value,
	          0,
	          NULL,
	          3,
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

	result = libesedb_multi_value_get_value_utf8_string(
	          multi_value,
	          0,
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

	/* Test with an unsupporteded column type
	 */
	column_catalog_definition->column_type = (uint32_t) LIBESEDB_COLUMN_TYPE_BINARY_DATA;

	result = libesedb_multi_value_get_value_utf8_string(
	          multi_value,
	          0,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_utf16_string_size function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_utf16_string_size(
     void )
{
	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	size_t utf16_string_size                                 = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_TEXT,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          esedb_test_multi_value_text_data,
	          8,
	          LIBFVALUE_CODEPAGE_WINDOWS_1252,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_utf16_string_size(
	          multi_value,
	          0,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size: 0",
	 utf16_string_size,
	 (size_t) 3 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_multi_value_get_value_utf16_string_size(
	          multi_value,
	          1,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size: 1",
	 utf16_string_size,
	 (size_t) 3 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_utf16_string_size(
	          NULL,
	          0,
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

	result = libesedb_multi_value_get_value_utf16_string_size(
	          multi_value,
	          0,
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

	/* Test with an unsupporteded column type
	 */
	column_catalog_definition->column_type = (uint32_t) LIBESEDB_COLUMN_TYPE_BINARY_DATA;

	result = libesedb_multi_value_get_value_utf16_string_size(
	          multi_value,
	          0,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_utf16_string function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_utf16_string(
     void )
{
	uint16_t utf16_string[ 16 ]                    = { 0 };
	uint16_t utf16_string_hi[ 3 ]                  = { 0x0048, 0x0069, 0x0000 };
	uint16_t utf16_string_yo[ 3 ]                  = { 0x0059, 0x006f, 0x0000 };

	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	libfvalue_value_t *value                                 = NULL;
	size_t utf16_string_size                                 = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_TEXT,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          esedb_test_multi_value_text_data,
	          8,
	          LIBFVALUE_CODEPAGE_WINDOWS_1252,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_utf16_string_size(
	          multi_value,
	          0,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size: 0",
	 utf16_string_size,
	 (size_t) 3 );

	result = libesedb_multi_value_get_value_utf16_string(
	          multi_value,
	          0,
	          utf16_string,
	          utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf16_string,
	          utf16_string_hi,
	          sizeof( uint16_t ) * 3 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_multi_value_get_value_utf16_string_size(
	          multi_value,
	          1,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_multi_value_get_value_utf16_string(
	          multi_value,
	          1,
	          utf16_string,
	          utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf16_string,
	          utf16_string_yo,
	          sizeof( uint16_t ) * 3 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_utf16_string(
	          NULL,
	          0,
	          utf16_string,
	          6,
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

	result = libesedb_multi_value_get_value_utf16_string(
	          multi_value,
	          0,
	          NULL,
	          6,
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

	result = libesedb_multi_value_get_value_utf16_string(
	          multi_value,
	          0,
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

	/* Test with an unsupporteded column type
	 */
	column_catalog_definition->column_type = (uint32_t) LIBESEDB_COLUMN_TYPE_BINARY_DATA;

	result = libesedb_multi_value_get_value_utf16_string(
	          multi_value,
	          0,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_binary_data_size function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_binary_data_size(
     void )
{
	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	size_t binary_data_size                                  = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_BINARY_DATA,
	          LIBFVALUE_VALUE_TYPE_BINARY_DATA,
	          esedb_test_multi_value_binary_data,
	          9,
	          LIBFVALUE_ENDIAN_LITTLE,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_binary_data_size(
	          multi_value,
	          0,
	          &binary_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "binary_data_size: 0",
	 binary_data_size,
	 (size_t) 3 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_multi_value_get_value_binary_data_size(
	          multi_value,
	          1,
	          &binary_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "binary_data_size: 1",
	 binary_data_size,
	 (size_t) 2 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_binary_data_size(
	          NULL,
	          0,
	          &binary_data_size,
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

	result = libesedb_multi_value_get_value_binary_data_size(
	          multi_value,
	          0,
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

	/* Test with an unsupporteded column type
	 */
	column_catalog_definition->column_type = (uint32_t) LIBESEDB_COLUMN_TYPE_TEXT;

	result = libesedb_multi_value_get_value_binary_data_size(
	          multi_value,
	          0,
	          &binary_data_size,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_binary_data function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_binary_data(
     void )
{
	uint8_t binary_data[ 8 ]                       = { 0 };

	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	libfvalue_value_t *value                                 = NULL;
	size_t binary_data_size                                  = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_BINARY_DATA,
	          LIBFVALUE_VALUE_TYPE_BINARY_DATA,
	          esedb_test_multi_value_binary_data,
	          9,
	          LIBFVALUE_ENDIAN_LITTLE,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_binary_data_size(
	          multi_value,
	          0,
	          &binary_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_multi_value_get_value_binary_data(
	          multi_value,
	          0,
	          binary_data,
	          binary_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          binary_data,
	          (uint8_t *) "\xAA\xBB\xCC",
	          3 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_multi_value_get_value_binary_data_size(
	          multi_value,
	          1,
	          &binary_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_multi_value_get_value_binary_data(
	          multi_value,
	          1,
	          binary_data,
	          binary_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          binary_data,
	          (uint8_t *) "\xDD\xEE",
	          2 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_binary_data(
	          NULL,
	          0,
	          binary_data,
	          3,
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

	result = libesedb_multi_value_get_value_binary_data(
	          multi_value,
	          0,
	          NULL,
	          3,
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

	result = libesedb_multi_value_get_value_binary_data(
	          multi_value,
	          0,
	          binary_data,
	          2,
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

	/* Test with an unsupporteded column type
	 */
	column_catalog_definition->column_type = (uint32_t) LIBESEDB_COLUMN_TYPE_TEXT;

	result = libesedb_multi_value_get_value_binary_data(
	          multi_value,
	          0,
	          binary_data,
	          8,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_utf8_string_size function
 * with a compressed value
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_utf8_string_size_compressed(
      void )
{
	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	size_t utf8_string_size                                  = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup_compressed(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_TEXT,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          esedb_test_multi_value_lzxpress_data,
	          33,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_utf8_string_size(
	          multi_value,
	          0,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size: 0",
	 utf8_string_size,
	 (size_t) 40 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with a compressed value without data
	 */
	result = esedb_test_multi_value_setup_compressed(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_TEXT,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          NULL,
	          0,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_utf8_string_size(
	          multi_value,
	          0,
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

	result = libesedb_multi_value_get_value_utf8_string_size(
	          multi_value,
	          0,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_utf8_string_size(
	          NULL,
	          0,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_utf8_string function
 * with a compressed value
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_utf8_string_compressed(
      void )
{
	uint8_t *utf8_string                                     = NULL;

	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	size_t utf8_string_size                                  = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup_compressed(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_TEXT,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          esedb_test_multi_value_lzxpress_data,
	          33,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_utf8_string_size(
	          multi_value,
	          0,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size: 0",
	 utf8_string_size,
	 (size_t) 40 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_string = (uint8_t *) memory_allocate(
	                           utf8_string_size );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "utf8_string",
	 utf8_string );

	result = libesedb_multi_value_get_value_utf8_string(
	          multi_value,
	          0,
	          utf8_string,
	          utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf8_string,
	          esedb_test_multi_value_expected_utf8_lzxpress_string,
	          sizeof( uint8_t ) * 40 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 utf8_string );

	utf8_string = NULL;

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with a compressed value without data
	 */
	result = esedb_test_multi_value_setup_compressed(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_TEXT,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          NULL,
	          0,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	utf8_string = (uint8_t *) memory_allocate(
	                           40 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "utf8_string",
	 utf8_string );

	result = libesedb_multi_value_get_value_utf8_string(
	          multi_value,
	          0,
	          utf8_string,
	          40,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 utf8_string );

	utf8_string = NULL;

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_utf8_string(
	          NULL,
	          0,
	          (uint8_t *) esedb_test_multi_value_expected_utf8_lzxpress_string,
	          40,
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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_utf16_string_size function
 * with a compressed value
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_utf16_string_size_compressed(
      void )
{
	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	size_t utf16_string_size                                 = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup_compressed(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_TEXT,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          esedb_test_multi_value_lzxpress_data,
	          33,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_utf16_string_size(
	          multi_value,
	          0,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size: 0",
	 utf16_string_size,
	 (size_t) 14 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with a compressed value without data
	 */
	result = esedb_test_multi_value_setup_compressed(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_TEXT,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          NULL,
	          0,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_utf16_string_size(
	          multi_value,
	          0,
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

	result = libesedb_multi_value_get_value_utf16_string_size(
	          multi_value,
	          0,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_utf16_string_size(
	          NULL,
	          0,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_utf16_string function
 * with a compressed value
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_utf16_string_compressed(
      void )
{
	uint16_t *utf16_string                                   = NULL;

	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	size_t utf16_string_size                                 = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup_compressed(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_TEXT,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          esedb_test_multi_value_lzxpress_data,
	          33,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_utf16_string_size(
	          multi_value,
	          0,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size: 0",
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

	result = libesedb_multi_value_get_value_utf16_string(
	          multi_value,
	          0,
	          utf16_string,
	          utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf16_string,
	          esedb_test_multi_value_expected_utf16_lzxpress_string,
	          sizeof( uint16_t ) * 14 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 utf16_string );

	utf16_string = NULL;

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with a compressed value without data
	 */
	result = esedb_test_multi_value_setup_compressed(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_TEXT,
	          LIBFVALUE_VALUE_TYPE_STRING_BYTE_STREAM,
	          NULL,
	          0,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	utf16_string = (uint16_t *) memory_allocate(
	                             sizeof( uint16_t ) * 14 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "utf16_string",
	 utf16_string );

	result = libesedb_multi_value_get_value_utf16_string(
	          multi_value,
	          0,
	          utf16_string,
	          14,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 utf16_string );

	utf16_string = NULL;

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_utf16_string(
	          NULL,
	          0,
	          esedb_test_multi_value_expected_utf16_lzxpress_string,
	          14,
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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_multi_value_get_value_binary_data function
 * with a compressed value
 * Returns 1 if successful or 0 if not
 */
int esedb_test_multi_value_get_value_binary_data_compressed(
      void )
{
	uint8_t *binary_data                                     = NULL;

	libfvalue_value_t *value                                 = NULL;
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_multi_value_t *multi_value                      = NULL;
	size_t binary_data_size                                  = 0;
	int result                                               = 0;

	/* Test regular cases
	 */
	result = esedb_test_multi_value_setup_compressed(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_BINARY_DATA,
	          LIBFVALUE_VALUE_TYPE_BINARY_DATA,
	          esedb_test_multi_value_binary_data,
	          9,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	result = libesedb_multi_value_get_value_binary_data_size(
	          multi_value,
	          0,
	          &binary_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "binary_data_size: 0",
	 binary_data_size,
	 (size_t) 9 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	binary_data = (uint8_t *) memory_allocate(
	                           9 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "binary_data",
	 binary_data );

	result = libesedb_multi_value_get_value_binary_data(
	          multi_value,
	          0,
	          binary_data,
	          9,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          binary_data,
	          esedb_test_multi_value_binary_data,
	          9 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 binary_data );

	binary_data = NULL;

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_ESEDB_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	/* Test the memory copy in libesedb_multi_value_get_value_binary_data with memcpy failing
	 */
	esedb_test_memcpy_attempts_before_fail = 0;

	result = libesedb_multi_value_get_value_binary_data(
	          multi_value,
	          0,
	          (uint8_t *) esedb_test_multi_value_binary_data,
	          9,
	          &error );

	if( esedb_test_memcpy_attempts_before_fail != -1 )
	{
		esedb_test_memcpy_attempts_before_fail = -1;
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
#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with a compressed value without data
	 */
	result = esedb_test_multi_value_setup_compressed(
	          (uint32_t) LIBESEDB_COLUMN_TYPE_BINARY_DATA,
	          LIBFVALUE_VALUE_TYPE_BINARY_DATA,
	          NULL,
	          0,
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "multi_value",
	 multi_value );

	binary_data = (uint8_t *) memory_allocate(
	                           9 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "binary_data",
	 binary_data );

	result = libesedb_multi_value_get_value_binary_data(
	          multi_value,
	          0,
	          binary_data,
	          9,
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

	result = esedb_test_multi_value_teardown(
	          &multi_value,
	          &value,
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 binary_data );

	binary_data = NULL;

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_multi_value_get_value_binary_data(
	          NULL,
	          0,
	          (uint8_t *) esedb_test_multi_value_binary_data,
	          9,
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

	return( 1 );

on_error:
	if( binary_data != NULL )
	{
		memory_free(
		 binary_data );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( value != NULL )
	{
		libfvalue_value_free(
		 &value,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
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
	 "libesedb_multi_value_initialize",
	 esedb_test_multi_value_initialize );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_column_type",
	 esedb_test_multi_value_get_column_type );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_number_of_values",
	 esedb_test_multi_value_get_number_of_values );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_data_size",
	 esedb_test_multi_value_get_value_data_size );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_data",
	 esedb_test_multi_value_get_value_data );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value",
	 esedb_test_multi_value_get_value );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_8bit",
	 esedb_test_multi_value_get_value_8bit );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_16bit",
	 esedb_test_multi_value_get_value_16bit );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_32bit",
	 esedb_test_multi_value_get_value_32bit );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_64bit",
	 esedb_test_multi_value_get_value_64bit );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_floating_point_32bit",
	 esedb_test_multi_value_get_value_floating_point_32bit );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_floating_point_64bit",
	 esedb_test_multi_value_get_value_floating_point_64bit );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_filetime",
	 esedb_test_multi_value_get_value_filetime );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_utf8_string_size",
	 esedb_test_multi_value_get_value_utf8_string_size );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_utf8_string_size_compressed",
	 esedb_test_multi_value_get_value_utf8_string_size_compressed );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_utf8_string",
	 esedb_test_multi_value_get_value_utf8_string );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_utf8_string_compressed",
	 esedb_test_multi_value_get_value_utf8_string_compressed );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_utf16_string_size",
	 esedb_test_multi_value_get_value_utf16_string_size );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_utf16_string_size_compressed",
	 esedb_test_multi_value_get_value_utf16_string_size_compressed );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_utf16_string",
	 esedb_test_multi_value_get_value_utf16_string );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_utf16_string_compressed",
	 esedb_test_multi_value_get_value_utf16_string_compressed );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_binary_data_size",
	 esedb_test_multi_value_get_value_binary_data_size );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_binary_data",
	 esedb_test_multi_value_get_value_binary_data );

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_get_value_binary_data_compressed",
	 esedb_test_multi_value_get_value_binary_data_compressed );

#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

	ESEDB_TEST_RUN(
	 "libesedb_multi_value_free",
	 esedb_test_multi_value_free );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
