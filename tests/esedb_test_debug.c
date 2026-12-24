/*
 * Library debug test program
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

#include "esedb_test_libbfio.h"
#include "esedb_test_libcerror.h"
#include "esedb_test_libesedb.h"
#include "esedb_test_macros.h"
#include "esedb_test_memory.h"
#include "esedb_test_unused.h"

#include "../libesedb/libesedb_debug.h"
#include "../libesedb/libesedb_definitions.h"

#if defined( HAVE_DEBUG_OUTPUT )

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

/* Tests the libesedb_debug_print_file_type function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_debug_print_file_type(
     void )
{
	/* Test invocation of function only
	 */
	libesedb_debug_print_file_type(
	 LIBESEDB_FILE_TYPE_DATABASE );

	libesedb_debug_print_file_type(
	 LIBESEDB_FILE_TYPE_STREAMING_FILE );

	libesedb_debug_print_file_type(
	 (uint32_t) -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libesedb_debug_print_database_state function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_debug_print_database_state(
     void )
{
	/* Test invocation of function only
	 */
	libesedb_debug_print_database_state(
	 1 );

	libesedb_debug_print_database_state(
	 2 );

	libesedb_debug_print_database_state(
	 3 );

	libesedb_debug_print_database_state(
	 4 );

	libesedb_debug_print_database_state(
	 5 );

	libesedb_debug_print_database_state(
	 (uint32_t) -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libesedb_debug_print_page_flags function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_debug_print_page_flags(
     void )
{
	/* Test invocation of function only
	 */
	libesedb_debug_print_page_flags(
	 0 );

	libesedb_debug_print_page_flags(
	 LIBESEDB_PAGE_FLAG_IS_ROOT );

	libesedb_debug_print_page_flags(
	 LIBESEDB_PAGE_FLAG_IS_LEAF | LIBESEDB_PAGE_FLAG_IS_PARENT );

	libesedb_debug_print_page_flags(
	 (uint32_t) -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libesedb_debug_print_page_value_definition_type function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_debug_print_page_value_definition_type(
     void )
{
	/* Test invocation of function only
	 */
	libesedb_debug_print_page_value_definition_type(
	 1 );

	libesedb_debug_print_page_value_definition_type(
	 2 );

	libesedb_debug_print_page_value_definition_type(
	 3 );

	libesedb_debug_print_page_value_definition_type(
	 4 );

	libesedb_debug_print_page_value_definition_type(
	 5 );

	libesedb_debug_print_page_value_definition_type(
	 (uint16_t) -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libesedb_debug_print_page_tag_flags function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_debug_print_page_tag_flags(
     void )
{
	/* Test invocation of function only
	 */
	libesedb_debug_print_page_tag_flags(
	 0 );

	libesedb_debug_print_page_tag_flags(
	 LIBESEDB_PAGE_TAG_FLAG_0x01 );

	libesedb_debug_print_page_tag_flags(
	 LIBESEDB_PAGE_TAG_FLAG_0x01 | LIBESEDB_PAGE_TAG_FLAG_IS_DEFUNCT | LIBESEDB_PAGE_TAG_FLAG_HAS_COMMON_KEY_SIZE );

	libesedb_debug_print_page_tag_flags(
	 (uint8_t) -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libesedb_debug_print_tagged_data_type_flags function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_debug_print_tagged_data_type_flags(
     void )
{
	/* Test invocation of function only
	 */
	libesedb_debug_print_tagged_data_type_flags(
	 0 );

	libesedb_debug_print_tagged_data_type_flags(
	 LIBESEDB_VALUE_FLAG_VARIABLE_SIZE );

	libesedb_debug_print_tagged_data_type_flags(
	 LIBESEDB_VALUE_FLAG_VARIABLE_SIZE | LIBESEDB_VALUE_FLAG_COMPRESSED | LIBESEDB_VALUE_FLAG_LONG_VALUE | LIBESEDB_VALUE_FLAG_MULTI_VALUE );

	libesedb_debug_print_tagged_data_type_flags(
	 (uint8_t) -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libesedb_debug_print_table_group_of_bits function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_debug_print_table_group_of_bits(
     void )
{
	/* Test invocation of function only
	 */
	libesedb_debug_print_table_group_of_bits(
	 0 );

	libesedb_debug_print_table_group_of_bits(
	 0x00000001 );

	libesedb_debug_print_table_group_of_bits(
	 0x00000007 );

	libesedb_debug_print_table_group_of_bits(
	 (uint32_t) -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libesedb_debug_print_column_group_of_bits function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_debug_print_column_group_of_bits(
     void )
{
	/* Test invocation of function only
	 */
	libesedb_debug_print_column_group_of_bits(
	 0 );

	libesedb_debug_print_column_group_of_bits(
	 0x00000001 );

	libesedb_debug_print_column_group_of_bits(
	 (uint32_t) -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libesedb_debug_print_index_group_of_bits function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_debug_print_index_group_of_bits(
     void )
{
	/* Test invocation of function only
	 */
	libesedb_debug_print_index_group_of_bits(
	 0 );

	libesedb_debug_print_index_group_of_bits(
	 0x00000001 );

	libesedb_debug_print_index_group_of_bits(
	 (uint32_t) -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libesedb_debug_print_file_attribute_flags function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_debug_print_file_attribute_flags(
     void )
{
	/* Test invocation of function only
	 */
	libesedb_debug_print_file_attribute_flags(
	 0 );

	libesedb_debug_print_file_attribute_flags(
	 LIBESEDB_FILE_ATTRIBUTE_FLAG_READ_ONLY );

	libesedb_debug_print_file_attribute_flags(
	 LIBESEDB_FILE_ATTRIBUTE_FLAG_READ_ONLY | LIBESEDB_FILE_ATTRIBUTE_FLAG_HIDDEN | LIBESEDB_FILE_ATTRIBUTE_FLAG_SYSTEM );

	libesedb_debug_print_file_attribute_flags(
	 (uint32_t) -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libesedb_debug_print_lcmap_flags function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_debug_print_lcmap_flags(
     void )
{
	/* Test invocation of function only
	 */
	libesedb_debug_print_lcmap_flags(
	 0 );

	libesedb_debug_print_lcmap_flags(
	 (uint32_t) -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libesedb_debug_print_log_time function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_debug_print_log_time(
     void )
{
	uint8_t log_time[ 8 ] = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 };

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libesedb_debug_print_log_time(
	          log_time,
	          8,
	          "description",
	          "",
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
	result = libesedb_debug_print_log_time(
	          NULL,
	          8,
	          "description",
	          "",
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

	result = libesedb_debug_print_log_time(
	          log_time,
	          7,
	          "description",
	          "",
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

	result = libesedb_debug_print_log_time(
	          log_time,
	          (size_t) SSIZE_MAX + 1,
	          "description",
	          "",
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

	result = libesedb_debug_print_log_time(
	          log_time,
	          8,
	          NULL,
	          "",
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

	result = libesedb_debug_print_log_time(
	          log_time,
	          8,
	          "description",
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

/* Tests the libesedb_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_debug_print_read_offsets(
     void )
{
	uint8_t data[ 16 ] = {
		0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	int result                       = 0;

	/* Test regular cases
	 */
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          data,
	          16,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_debug_print_read_offsets(
	          file_io_handle,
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
	result = libesedb_debug_print_read_offsets(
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

	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 &error );

		ESEDB_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		ESEDB_TEST_ASSERT_IS_NULL(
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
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
	 "libesedb_debug_print_file_type",
	 esedb_test_debug_print_file_type );

	ESEDB_TEST_RUN(
	 "libesedb_debug_print_database_state",
	 esedb_test_debug_print_database_state );

	ESEDB_TEST_RUN(
	 "libesedb_debug_print_page_flags",
	 esedb_test_debug_print_page_flags );

	ESEDB_TEST_RUN(
	 "libesedb_debug_print_page_value_definition_type",
	 esedb_test_debug_print_page_value_definition_type );

	ESEDB_TEST_RUN(
	 "libesedb_debug_print_page_tag_flags",
	 esedb_test_debug_print_page_tag_flags );

	ESEDB_TEST_RUN(
	 "libesedb_debug_print_tagged_data_type_flags",
	 esedb_test_debug_print_tagged_data_type_flags );

	ESEDB_TEST_RUN(
	 "libesedb_debug_print_table_group_of_bits",
	 esedb_test_debug_print_table_group_of_bits );

	ESEDB_TEST_RUN(
	 "libesedb_debug_print_column_group_of_bits",
	 esedb_test_debug_print_column_group_of_bits );

	ESEDB_TEST_RUN(
	 "libesedb_debug_print_index_group_of_bits",
	 esedb_test_debug_print_index_group_of_bits );

	ESEDB_TEST_RUN(
	 "libesedb_debug_print_file_attribute_flags",
	 esedb_test_debug_print_file_attribute_flags );

	ESEDB_TEST_RUN(
	 "libesedb_debug_print_lcmap_flags",
	 esedb_test_debug_print_lcmap_flags );

	ESEDB_TEST_RUN(
	 "libesedb_debug_print_log_time",
	 esedb_test_debug_print_log_time );

	ESEDB_TEST_RUN(
	 "libesedb_debug_print_read_offsets",
	 esedb_test_debug_print_read_offsets );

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
