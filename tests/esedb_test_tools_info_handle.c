/*
 * Tools info_handle type test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "esedb_test_libcerror.h"
#include "esedb_test_libclocale.h"
#include "esedb_test_macros.h"
#include "esedb_test_memory.h"
#include "esedb_test_unused.h"

#include "../esedbtools/info_handle.h"

#include "../libesedb/libesedb_catalog_definition.h"
#include "../libesedb/libesedb_column.h"
#include "../libesedb/libesedb_definitions.h"
#include "../libesedb/libesedb_file.h"
#include "../libesedb/libesedb_index.h"
#include "../libesedb/libesedb_io_handle.h"
#include "../libesedb/libesedb_table.h"

/* Catalog definition: MSysObjects with name
 */
uint8_t esedb_test_tools_info_handle_catalog_definition_data1[ 45 ] = {
	0x08, 0x80, 0x20, 0x00, 0x02, 0x00, 0x00, 0x00, 0x01, 0x00, 0x02, 0x00, 0x00, 0x00, 0x04, 0x00,
	0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x14, 0x00, 0x00, 0x00, 0xff, 0x00,
	0x0b, 0x00, 0x4d, 0x53, 0x79, 0x73, 0x4f, 0x62, 0x6a, 0x65, 0x63, 0x74, 0x73 };

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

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
		/* Test info_handle_initialize with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			ESEDB_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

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
		/* Test info_handle_initialize with memset failing
		 */
		esedb_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( esedb_test_memset_attempts_before_fail != -1 )
		{
			esedb_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			ESEDB_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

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
int esedb_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the info_handle_get_database_state_description function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_info_handle_get_database_state_description(
     void )
{
	const char *description = NULL;
	size_t description_size = 0;
	int result              = 0;

	/* Test regular cases
	 */
	description = info_handle_get_database_state_description(
	               1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Just created (JET_dbstateJustCreated)" ) );

	result = narrow_string_compare(
	          description,
	          "Just created (JET_dbstateJustCreated)",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_database_state_description(
	               2 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Dirty Shutdown (JET_dbstateDirtyShutdown)" ) );

	result = narrow_string_compare(
	          description,
	          "Dirty Shutdown (JET_dbstateDirtyShutdown)",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_database_state_description(
	               3 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Clean Shutdown (JET_dbstateCleanShutdown)" ) );

	result = narrow_string_compare(
	          description,
	          "Clean Shutdown (JET_dbstateCleanShutdown)",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_database_state_description(
	               4 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Being converted (JET_dbstateBeingConverted)" ) );

	result = narrow_string_compare(
	          description,
	          "Being converted (JET_dbstateBeingConverted)",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_database_state_description(
	               5 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Force Detach (JET_dbstateForceDetach)" ) );

	result = narrow_string_compare(
	          description,
	          "Force Detach (JET_dbstateForceDetach)",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test unknown database states
	 */
	description = info_handle_get_database_state_description(
	               0 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Unknown" ) );

	result = narrow_string_compare(
	          description,
	          "Unknown",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_database_state_description(
	               6 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Unknown" ) );

	result = narrow_string_compare(
	          description,
	          "Unknown",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the info_handle_get_column_type_description function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_info_handle_get_column_type_description(
     void )
{
	const char *description = NULL;
	size_t description_size = 0;
	int result              = 0;

	/* Test regular cases
	 */
	description = info_handle_get_column_type_description(
	               (uint32_t) LIBESEDB_COLUMN_TYPE_NULL );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "NULL" ) );

	result = narrow_string_compare(
	          description,
	          "NULL",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_column_type_description(
	               (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_32BIT_SIGNED );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Integer 32-bit signed" ) );

	result = narrow_string_compare(
	          description,
	          "Integer 32-bit signed",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_column_type_description(
	               (uint32_t) LIBESEDB_COLUMN_TYPE_TEXT );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Text" ) );

	result = narrow_string_compare(
	          description,
	          "Text",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_column_type_description(
	               (uint32_t) LIBESEDB_COLUMN_TYPE_GUID );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "GUID" ) );

	result = narrow_string_compare(
	          description,
	          "GUID",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_column_type_description(
	               (uint32_t) LIBESEDB_COLUMN_TYPE_BOOLEAN );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Boolean" ) );

	result = narrow_string_compare(
	          description,
	          "Boolean",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_column_type_description(
	               (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_8BIT_UNSIGNED );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Integer 8-bit unsigned" ) );

	result = narrow_string_compare(
	          description,
	          "Integer 8-bit unsigned",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_column_type_description(
	               (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_16BIT_SIGNED );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Integer 16-bit signed" ) );

	result = narrow_string_compare(
	          description,
	          "Integer 16-bit signed",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_column_type_description(
	               (uint32_t) LIBESEDB_COLUMN_TYPE_CURRENCY );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Currency (64-bit)" ) );

	result = narrow_string_compare(
	          description,
	          "Currency (64-bit)",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_column_type_description(
	               (uint32_t) LIBESEDB_COLUMN_TYPE_FLOAT_32BIT );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Floating point single precision (32-bit)" ) );

	result = narrow_string_compare(
	          description,
	          "Floating point single precision (32-bit)",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_column_type_description(
	               (uint32_t) LIBESEDB_COLUMN_TYPE_DOUBLE_64BIT );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Floating point double precision (64-bit)" ) );

	result = narrow_string_compare(
	          description,
	          "Floating point double precision (64-bit)",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_column_type_description(
	               (uint32_t) LIBESEDB_COLUMN_TYPE_DATE_TIME );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Date and time" ) );

	result = narrow_string_compare(
	          description,
	          "Date and time",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_column_type_description(
	               (uint32_t) LIBESEDB_COLUMN_TYPE_BINARY_DATA );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Binary data" ) );

	result = narrow_string_compare(
	          description,
	          "Binary data",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_column_type_description(
	               (uint32_t) LIBESEDB_COLUMN_TYPE_LARGE_BINARY_DATA );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Large binary data" ) );

	result = narrow_string_compare(
	          description,
	          "Large binary data",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_column_type_description(
	               (uint32_t) LIBESEDB_COLUMN_TYPE_LARGE_TEXT );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Large text" ) );

	result = narrow_string_compare(
	          description,
	          "Large text",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_column_type_description(
	               (uint32_t) LIBESEDB_COLUMN_TYPE_SUPER_LARGE_VALUE );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Super large value" ) );

	result = narrow_string_compare(
	          description,
	          "Super large value",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_column_type_description(
	               (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_32BIT_UNSIGNED );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Integer 32-bit unsigned" ) );

	result = narrow_string_compare(
	          description,
	          "Integer 32-bit unsigned",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_column_type_description(
	               (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_64BIT_SIGNED );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Integer 64-bit signed" ) );

	result = narrow_string_compare(
	          description,
	          "Integer 64-bit signed",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	description = info_handle_get_column_type_description(
	               (uint32_t) LIBESEDB_COLUMN_TYPE_INTEGER_16BIT_UNSIGNED );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Integer 16-bit unsigned" ) );

	result = narrow_string_compare(
	          description,
	          "Integer 16-bit unsigned",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test unknown column type
	 */
	description = info_handle_get_column_type_description(
	               0xffff );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "description",
	 description );

	description_size = narrow_string_length(
	                    description );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "description_size",
	 description_size,
	 narrow_string_length( "Unknown" ) );

	result = narrow_string_compare(
	          description,
	          "Unknown",
	          description_size );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the info_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_info_handle_signal_abort(
     void )
{
	info_handle_t *info_handle  = NULL;
	libcerror_error_t *error    = NULL;
	libesedb_file_t *input_file = NULL;
	int result                  = 0;

	/* Test error cases
	 */
	result = info_handle_signal_abort(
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

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: input file without an opened file IO handle
	 */
	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "abort",
	 info_handle->abort,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: no input file set
	 */
	input_file              = info_handle->input_file;
	info_handle->input_file = NULL;

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	info_handle->input_file = input_file;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "abort",
	 info_handle->abort,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
int esedb_test_tools_info_handle_set_ascii_codepage(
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

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case
	 */
	result = info_handle_set_ascii_codepage(
	          info_handle,
	          _SYSTEM_STRING( "ascii" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 info_handle->ascii_codepage,
	 LIBCLOCALE_CODEPAGE_ASCII );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test case with an unsupporteded codepage string
	 */
	result = info_handle_set_ascii_codepage(
	          info_handle,
	          _SYSTEM_STRING( "unsupporteded" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 info_handle->ascii_codepage,
	 LIBESEDB_CODEPAGE_WINDOWS_1252 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
int esedb_test_tools_info_handle_open_close(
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

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_close(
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

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: open a file that does not exist
	 */
	result = info_handle_open(
	          info_handle,
	          _SYSTEM_STRING( "nonexistent" ),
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

	/* Test error case: close a file that was not opened
	 */
	result = info_handle_close(
	          info_handle,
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

	/* Clean up
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_column_fprint function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_info_handle_column_fprint(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_column_fprint(
	          NULL,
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

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: column is NULL
	 */
	result = info_handle_column_fprint(
	          info_handle,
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

	/* Clean up
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_index_fprint function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_info_handle_index_fprint(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_index_fprint(
	          NULL,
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

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: index is NULL
	 */
	result = info_handle_index_fprint(
	          info_handle,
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

	/* Clean up
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_table_fprint function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_info_handle_table_fprint(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_table_fprint(
	          NULL,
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

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: table is NULL
	 */
	result = info_handle_table_fprint(
	          info_handle,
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

	/* Clean up
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
int esedb_test_tools_info_handle_file_fprint(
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

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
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

	/* Test regular case: input file without an opened file IO handle
	 */
	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )
	/* Test streaming file and unknown file types
	 */
	( (libesedb_internal_file_t *) info_handle->input_file )->io_handle->file_type = LIBESEDB_FILE_TYPE_STREAMING_FILE;

	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( (libesedb_internal_file_t *) info_handle->input_file )->io_handle->file_type = 99;

	result = info_handle_file_fprint(
	          info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	( (libesedb_internal_file_t *) info_handle->input_file )->io_handle->file_type = LIBESEDB_FILE_TYPE_DATABASE;
#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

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

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

/* Tests the info_handle_column_fprint function with a synthetic column
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_info_handle_column_fprint_synthetic(
     void )
{
	FILE *notify_stream                               = NULL;
	info_handle_t *info_handle                        = NULL;
	libcerror_error_t *error                          = NULL;
	libesedb_catalog_definition_t *catalog_definition = NULL;
	libesedb_column_t *column                         = NULL;
	libesedb_io_handle_t *io_handle                   = NULL;
	int result                                        = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests                   = 1;
	int test_number                                   = 0;
#endif

	/* Initialize test
	 */
	result = libesedb_io_handle_initialize(
	          &io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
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

	/* Test error case: column with a missing name
	 */
	result = libesedb_catalog_definition_initialize(
	          &catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "catalog_definition",
	 catalog_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_column_initialize(
	          &column,
	          io_handle,
	          catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "column",
	 column );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_column_fprint(
	          info_handle,
	          0,
	          column,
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

	result = libesedb_column_free(
	          &column,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "column",
	 column );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_catalog_definition_free(
	          &catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "catalog_definition",
	 catalog_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: column with a name
	 */
	result = libesedb_catalog_definition_initialize(
	          &catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "catalog_definition",
	 catalog_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_catalog_definition_read_data(
	          catalog_definition,
	          esedb_test_tools_info_handle_catalog_definition_data1,
	          sizeof( esedb_test_tools_info_handle_catalog_definition_data1 ),
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_column_initialize(
	          &column,
	          io_handle,
	          catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "column",
	 column );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_column_fprint(
	          info_handle,
	          0,
	          column,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_ESEDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test info_handle_column_fprint with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = info_handle_column_fprint(
		          info_handle,
		          0,
		          column,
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
	if( fclose( notify_stream ) != 0 )
	{
		goto on_error;
	}
	notify_stream = NULL;

	result = info_handle_free(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_column_free(
	          &column,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "column",
	 column );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_catalog_definition_free(
	          &catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "catalog_definition",
	 catalog_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_io_handle_free(
	          &io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( column != NULL )
	{
		libesedb_column_free(
		 &column,
		 NULL );
	}
	if( catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &catalog_definition,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libesedb_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_index_fprint function with a synthetic index
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_info_handle_index_fprint_synthetic(
     void )
{
	FILE *notify_stream                               = NULL;
	info_handle_t *info_handle                        = NULL;
	libcerror_error_t *error                          = NULL;
	libesedb_catalog_definition_t *catalog_definition = NULL;
	libesedb_index_t *index                           = NULL;
	libesedb_io_handle_t *io_handle                   = NULL;
	libesedb_table_definition_t *table_definition     = NULL;
	int result                                        = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests                   = 1;
	int test_number                                   = 0;
#endif

	/* Initialize test
	 */
	result = libesedb_io_handle_initialize(
	          &io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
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

	io_handle->format_revision = 0x0000000c;
	io_handle->page_size       = 4096;

	result = libesedb_io_handle_set_pages_data_range(
	          io_handle,
	          16384,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: index with a missing name
	 */
	result = libesedb_catalog_definition_initialize(
	          &catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "catalog_definition",
	 catalog_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	catalog_definition->type                    = LIBESEDB_CATALOG_DEFINITION_TYPE_TABLE;
	catalog_definition->identifier              = 1;
	catalog_definition->father_data_page_number = 1;

	result = libesedb_table_definition_initialize(
	          &table_definition,
	          catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "table_definition",
	 table_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_index_initialize(
	          &index,
	          NULL,
	          io_handle,
	          table_definition,
	          NULL,
	          catalog_definition,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "index",
	 index );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	catalog_definition = NULL;

	result = info_handle_index_fprint(
	          info_handle,
	          0,
	          index,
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

	result = libesedb_index_free(
	          &index,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "index",
	 index );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_table_definition_free(
	          &table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table_definition",
	 table_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: index with a name
	 */
	result = libesedb_catalog_definition_initialize(
	          &catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "catalog_definition",
	 catalog_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_catalog_definition_read_data(
	          catalog_definition,
	          esedb_test_tools_info_handle_catalog_definition_data1,
	          sizeof( esedb_test_tools_info_handle_catalog_definition_data1 ),
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_table_definition_initialize(
	          &table_definition,
	          catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "table_definition",
	 table_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_index_initialize(
	          &index,
	          NULL,
	          io_handle,
	          table_definition,
	          NULL,
	          catalog_definition,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "index",
	 index );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	catalog_definition = NULL;

	result = info_handle_index_fprint(
	          info_handle,
	          0,
	          index,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_ESEDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test info_handle_index_fprint with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = info_handle_index_fprint(
		          info_handle,
		          0,
		          index,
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
	if( fclose( notify_stream ) != 0 )
	{
		goto on_error;
	}
	notify_stream = NULL;

	result = info_handle_free(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_index_free(
	          &index,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "index",
	 index );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_table_definition_free(
	          &table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table_definition",
	 table_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_io_handle_free(
	          &io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( index != NULL )
	{
		libesedb_index_free(
		 &index,
		 NULL );
	}
	if( table_definition != NULL )
	{
		libesedb_table_definition_free(
		 &table_definition,
		 NULL );
	}
	if( catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &catalog_definition,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libesedb_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_table_fprint function with a synthetic table
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_info_handle_table_fprint_synthetic(
     void )
{
	FILE *notify_stream                               = NULL;
	info_handle_t *info_handle                        = NULL;
	libcerror_error_t *error                          = NULL;
	libesedb_catalog_definition_t *catalog_definition = NULL;
	libesedb_catalog_definition_t *column_definition  = NULL;
	libesedb_catalog_definition_t *index_definition   = NULL;
	libesedb_io_handle_t *io_handle                   = NULL;
	libesedb_table_t *table                           = NULL;
	libesedb_table_definition_t *table_definition     = NULL;
	uint8_t *template_name                            = NULL;
	void *memory_copy_result                          = NULL;
	int result                                        = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests                   = 10;
	int test_number                                   = 0;
#endif

	/* Initialize test
	 */
	result = libesedb_io_handle_initialize(
	          &io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->format_revision = 0x0000000c;
	io_handle->page_size       = 4096;

	result = libesedb_io_handle_set_pages_data_range(
	          io_handle,
	          16384,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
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

	/* Test error case: table with a missing name
	 */
	result = libesedb_catalog_definition_initialize(
	          &catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "catalog_definition",
	 catalog_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	catalog_definition->type                    = LIBESEDB_CATALOG_DEFINITION_TYPE_TABLE;
	catalog_definition->identifier              = 1;
	catalog_definition->father_data_page_number = 1;

	result = libesedb_table_definition_initialize(
	          &table_definition,
	          catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "table_definition",
	 table_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	catalog_definition = NULL;

	result = libesedb_table_initialize(
	          &table,
	          NULL,
	          io_handle,
	          table_definition,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "table",
	 table );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_table_fprint(
	          info_handle,
	          0,
	          table,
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

	result = libesedb_table_free(
	          &table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table",
	 table );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_table_definition_free(
	          &table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table_definition",
	 table_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case: table without column catalog definitions
	 */
	result = libesedb_catalog_definition_initialize(
	          &catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "catalog_definition",
	 catalog_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_catalog_definition_read_data(
	          catalog_definition,
	          esedb_test_tools_info_handle_catalog_definition_data1,
	          sizeof( esedb_test_tools_info_handle_catalog_definition_data1 ),
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_table_definition_initialize(
	          &table_definition,
	          catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "table_definition",
	 table_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	catalog_definition = NULL;

	result = libesedb_table_initialize(
	          &table,
	          NULL,
	          io_handle,
	          table_definition,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "table",
	 table );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_table_fprint(
	          info_handle,
	          0,
	          table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test table with a template name
	 */
	template_name = (uint8_t *) memory_allocate(
	                             sizeof( uint8_t ) * 8 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "template_name",
	 template_name );

	memory_copy_result = memory_copy(
	                      template_name,
	                      "Template",
	                      8 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "memory_copy_result",
	 memory_copy_result );

	table_definition->table_catalog_definition->template_name      = template_name;
	table_definition->table_catalog_definition->template_name_size = 8;

	template_name = NULL;

	/* Append a column and an index catalog definition to test full table_fprint paths
	 */
	result = libesedb_catalog_definition_initialize(
	          &column_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_catalog_definition_read_data(
	          column_definition,
	          esedb_test_tools_info_handle_catalog_definition_data1,
	          sizeof( esedb_test_tools_info_handle_catalog_definition_data1 ),
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	column_definition->type       = LIBESEDB_CATALOG_DEFINITION_TYPE_COLUMN;
	column_definition->identifier = 2;

	result = libesedb_table_definition_append_column_catalog_definition(
	          table_definition,
	          column_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	column_definition = NULL;

	result = libesedb_catalog_definition_initialize(
	          &index_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_catalog_definition_read_data(
	          index_definition,
	          esedb_test_tools_info_handle_catalog_definition_data1,
	          sizeof( esedb_test_tools_info_handle_catalog_definition_data1 ),
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	index_definition->type       = LIBESEDB_CATALOG_DEFINITION_TYPE_INDEX;
	index_definition->identifier = 3;

	result = libesedb_table_definition_append_index_catalog_definition(
	          table_definition,
	          index_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	index_definition = NULL;

	result = info_handle_table_fprint(
	          info_handle,
	          0,
	          table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_ESEDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test info_handle_table_fprint with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = info_handle_table_fprint(
		          info_handle,
		          0,
		          table,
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
	if( fclose( notify_stream ) != 0 )
	{
		goto on_error;
	}
	notify_stream = NULL;

	result = info_handle_free(
	          &info_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_table_free(
	          &table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table",
	 table );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_table_definition_free(
	          &table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table_definition",
	 table_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_io_handle_free(
	          &io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( table != NULL )
	{
		libesedb_table_free(
		 &table,
		 NULL );
	}
	if( table_definition != NULL )
	{
		libesedb_table_definition_free(
		 &table_definition,
		 NULL );
	}
	if( index_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &index_definition,
		 NULL );
	}
	if( column_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_definition,
		 NULL );
	}
	if( template_name != NULL )
	{
		memory_free(
		 template_name );
	}
	if( catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &catalog_definition,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libesedb_io_handle_free(
		 &io_handle,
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

	ESEDB_TEST_RUN(
	 "info_handle_initialize",
	 esedb_test_tools_info_handle_initialize );

	ESEDB_TEST_RUN(
	 "info_handle_free",
	 esedb_test_tools_info_handle_free );

	ESEDB_TEST_RUN(
	 "info_handle_get_database_state_description",
	 esedb_test_tools_info_handle_get_database_state_description );

	ESEDB_TEST_RUN(
	 "info_handle_get_column_type_description",
	 esedb_test_tools_info_handle_get_column_type_description );

	ESEDB_TEST_RUN(
	 "info_handle_signal_abort",
	 esedb_test_tools_info_handle_signal_abort );

	ESEDB_TEST_RUN(
	 "info_handle_set_ascii_codepage",
	 esedb_test_tools_info_handle_set_ascii_codepage );

	ESEDB_TEST_RUN(
	 "info_handle_open_close",
	 esedb_test_tools_info_handle_open_close );

	ESEDB_TEST_RUN(
	 "info_handle_column_fprint",
	 esedb_test_tools_info_handle_column_fprint );

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

	ESEDB_TEST_RUN(
	 "info_handle_column_fprint_synthetic",
	 esedb_test_tools_info_handle_column_fprint_synthetic );

#endif

	ESEDB_TEST_RUN(
	 "info_handle_index_fprint",
	 esedb_test_tools_info_handle_index_fprint );

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

	ESEDB_TEST_RUN(
	 "info_handle_index_fprint_synthetic",
	 esedb_test_tools_info_handle_index_fprint_synthetic );

#endif

	ESEDB_TEST_RUN(
	 "info_handle_table_fprint",
	 esedb_test_tools_info_handle_table_fprint );

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

	ESEDB_TEST_RUN(
	 "info_handle_table_fprint_synthetic",
	 esedb_test_tools_info_handle_table_fprint_synthetic );

#endif

	ESEDB_TEST_RUN(
	 "info_handle_file_fprint",
	 esedb_test_tools_info_handle_file_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

