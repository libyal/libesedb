/*
 * Library data_definition type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "esedb_test_functions.h"
#include "esedb_test_libbfio.h"
#include "esedb_test_libcdata.h"
#include "esedb_test_libcerror.h"
#include "esedb_test_libesedb.h"
#include "esedb_test_libfcache.h"
#include "esedb_test_libfdata.h"
#include "esedb_test_libfvalue.h"
#include "esedb_test_macros.h"
#include "esedb_test_memory.h"
#include "esedb_test_unused.h"

#include "../libesedb/libesedb_catalog_definition.h"
#include "../libesedb/libesedb_data_definition.h"
#include "../libesedb/libesedb_definitions.h"
#include "../libesedb/libesedb_io_handle.h"
#include "../libesedb/libesedb_table_definition.h"

/* Synthetic leaf page value with LINEAR tagged data:
 * header: last_fixed=1, last_var=127, var_offset=8
 * fixed col id=1: 0x01020304 (4B)
 * linear tagged entry id=256: id=256 (2B), size=4 (2B), flags=0x00 (1B), data="Lin" (3B)
 */
uint8_t esedb_test_data_def_linear_record[ 16 ] = {
	0x01, 0x7f, 0x08, 0x00,
	0x04, 0x03, 0x02, 0x01,
	0x00, 0x01, 0x04, 0x80,
	0x00, 0x4c, 0x69, 0x6e
};

uint8_t esedb_test_data_def_long_value[ 8 ] = {
	0x01, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00
};

uint8_t esedb_test_data_def_lv_compressed_segment[ 8 ] = {
	0x18, 0x10, 0x00, 0x41, 0x42, 0x43, 0x44, 0x45
};

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

/* Tests the libesedb_data_definition_initialize function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_data_definition_initialize(
     void )
{
	libcerror_error_t *error                    = NULL;
	libesedb_data_definition_t *data_definition = NULL;
	int result                                  = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests             = 1;
	int number_of_memset_fail_tests             = 1;
	int test_number                             = 0;
#endif

	/* Test regular cases
	 */
	result = libesedb_data_definition_initialize(
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "data_definition",
	 data_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_data_definition_free(
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "data_definition",
	 data_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_data_definition_initialize(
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

	data_definition = (libesedb_data_definition_t *) 0x12345678UL;

	result = libesedb_data_definition_initialize(
	          &data_definition,
	          &error );

	data_definition = NULL;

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
		/* Test libesedb_data_definition_initialize with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = libesedb_data_definition_initialize(
		          &data_definition,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( data_definition != NULL )
			{
				libesedb_data_definition_free(
				 &data_definition,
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
			 "data_definition",
			 data_definition );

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
		/* Test libesedb_data_definition_initialize with memset failing
		 */
		esedb_test_memset_attempts_before_fail = test_number;

		result = libesedb_data_definition_initialize(
		          &data_definition,
		          &error );

		if( esedb_test_memset_attempts_before_fail != -1 )
		{
			esedb_test_memset_attempts_before_fail = -1;

			if( data_definition != NULL )
			{
				libesedb_data_definition_free(
				 &data_definition,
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
			 "data_definition",
			 data_definition );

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
	if( data_definition != NULL )
	{
		libesedb_data_definition_free(
		 &data_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_data_definition_free function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_data_definition_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libesedb_data_definition_free(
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

/* Tests the libesedb_data_definition_read_data function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_data_definition_read_data(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libesedb_data_definition_read_data(
	          NULL,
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

/* Tests the libesedb_data_definition_read_record function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_data_definition_read_record(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libesedb_data_definition_read_record(
	          NULL,
	          NULL,
	          NULL,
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

/* Tests the libesedb_data_definition_read_long_value function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_data_definition_read_long_value(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libesedb_data_definition_read_long_value(
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libesedb_data_definition_read_long_value_segment function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_data_definition_read_long_value_segment(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libesedb_data_definition_read_long_value_segment(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests libesedb_data_definition_read_record with LINEAR tagged format and error cases
 * Returns 1 if successful or 0 if not
 */
int esedb_test_data_definition_read_record_linear(
     void )
{
	uint8_t image_data[ 16384 ];

	libbfio_handle_t *file_io_handle              = NULL;
	libcdata_array_t *values_array                = NULL;
	libcerror_error_t *error                      = NULL;
	libesedb_catalog_definition_t *col1           = NULL;
	libesedb_catalog_definition_t *col2           = NULL;
	libesedb_catalog_definition_t *table_cat      = NULL;
	libesedb_data_definition_t *data_definition   = NULL;
	libesedb_io_handle_t *io_handle               = NULL;
	libesedb_table_definition_t *table_definition = NULL;
	libfcache_cache_t *pages_cache                = NULL;
	libfdata_list_t *data_segments_list           = NULL;
	libfdata_vector_t *pages_vector               = NULL;
	uint8_t *data                                 = NULL;
	uint8_t *page1                                = NULL;
	size_t data_size                              = 0;
	uint32_t next_segment_offset                  = 0;
	uint8_t record_flags                          = 0;
	int number_of_values                          = 0;
	int result                                    = 0;
	int segment_index                             = 0;

	/* Build synthetic 1-page image:
	 * tag 0: LINEAR tagged record (16B at offset 0)
	 * tag 1: 8-byte long value metadata (8B at offset 16)
	 * tag 2: compressed LV segment starting with 0x18 (8B at offset 24)
	 */
	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "memory_set",
	 memory_set(
	  image_data,
	  0,
	  16384 ) );

	page1 = &( image_data[ 8192 ] );

	byte_stream_copy_from_uint32_little_endian(
	 &( page1[ 4 ] ),
	 1 );

	byte_stream_copy_from_uint16_little_endian(
	 &( page1[ 34 ] ),
	 3 );

	byte_stream_copy_from_uint32_little_endian(
	 &( page1[ 36 ] ),
	 LIBESEDB_PAGE_FLAG_IS_ROOT | LIBESEDB_PAGE_FLAG_IS_LEAF );

	byte_stream_copy_from_uint16_little_endian(
	 &( page1[ 4096 - 4 ] ),
	 16 );

	byte_stream_copy_from_uint16_little_endian(
	 &( page1[ 4096 - 2 ] ),
	 0 );

	byte_stream_copy_from_uint16_little_endian(
	 &( page1[ 4096 - 8 ] ),
	 8 );

	byte_stream_copy_from_uint16_little_endian(
	 &( page1[ 4096 - 6 ] ),
	 16 );

	byte_stream_copy_from_uint16_little_endian(
	 &( page1[ 4096 - 12 ] ),
	 8 );

	byte_stream_copy_from_uint16_little_endian(
	 &( page1[ 4096 - 10 ] ),
	 24 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "memory_copy",
	 memory_copy(
	  &( page1[ 40 ] ),
	  esedb_test_data_def_linear_record,
	  16 ) );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "memory_copy",
	 memory_copy(
	  &( page1[ 40 + 16 ] ),
	  esedb_test_data_def_long_value,
	  8 ) );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "memory_copy",
	 memory_copy(
	  &( page1[ 40 + 24 ] ),
	  esedb_test_data_def_lv_compressed_segment,
	  8 ) );

	result = libesedb_io_handle_initialize(
	          &io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->format_version  = 0x00000620;
	io_handle->format_revision = 0x00000002;
	io_handle->page_size       = 4096;

	result = libesedb_io_handle_set_pages_data_range(
	          io_handle,
	          16384,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          16384,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_vector_initialize(
	          &pages_vector,
	          (size64_t) io_handle->page_size,
	          (intptr_t *) io_handle,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_vector_t *, libfdata_cache_t *, int, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libesedb_io_handle_read_page,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_NON_MANAGED,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_vector_append_segment(
	          pages_vector,
	          &segment_index,
	          0,
	          io_handle->pages_data_offset,
	          io_handle->pages_data_size,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfcache_cache_initialize(
	          &pages_cache,
	          4,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_catalog_definition_initialize(
	          &table_cat,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	table_cat->type = LIBESEDB_CATALOG_DEFINITION_TYPE_TABLE;

	result = libesedb_table_definition_initialize(
	          &table_definition,
	          table_cat,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	table_cat = NULL;

	result = libesedb_catalog_definition_initialize(
	          &col1,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	col1->type        = LIBESEDB_CATALOG_DEFINITION_TYPE_COLUMN;
	col1->identifier  = 1;
	col1->column_type = LIBESEDB_COLUMN_TYPE_INTEGER_32BIT_SIGNED;
	col1->size        = 4;

	result = libesedb_table_definition_append_column_catalog_definition(
	          table_definition,
	          col1,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	col1 = NULL;

	result = libesedb_catalog_definition_initialize(
	          &col2,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	col2->type        = LIBESEDB_CATALOG_DEFINITION_TYPE_COLUMN;
	col2->identifier  = 256;
	col2->column_type = LIBESEDB_COLUMN_TYPE_LARGE_TEXT;
	col2->codepage    = LIBESEDB_CODEPAGE_WINDOWS_1252;

	result = libesedb_table_definition_append_column_catalog_definition(
	          table_definition,
	          col2,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	col2 = NULL;

	result = libesedb_data_definition_initialize(
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	data_definition->page_number      = 1;
	data_definition->page_offset      = 0;
	data_definition->page_value_index = 0;
	data_definition->data_offset      = 40;
	data_definition->data_size        = 16;

	/* Test libesedb_data_definition_read_data
	 */
	result = libesedb_data_definition_read_data(
	          data_definition,
	          file_io_handle,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          &data,
	          &data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 16 );

	/* Test libesedb_data_definition_read_data error cases
	 */
	result = libesedb_data_definition_read_data(
	          data_definition,
	          file_io_handle,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          NULL,
	          &data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_data_definition_read_data(
	          data_definition,
	          file_io_handle,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          &data,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_data_definition_read_data(
	          data_definition,
	          file_io_handle,
	          NULL,
	          pages_vector,
	          pages_cache,
	          &data,
	          &data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	data_definition->page_value_index = 99;

	result = libesedb_data_definition_read_data(
	          data_definition,
	          file_io_handle,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          &data,
	          &data_size,
	          &error );

	data_definition->page_value_index = 0;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcdata_array_initialize(
	          &values_array,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libesedb_data_definition_read_record error cases
	 */
	result = libesedb_data_definition_read_record(
	          data_definition,
	          file_io_handle,
	          NULL,
	          pages_vector,
	          pages_cache,
	          table_definition,
	          NULL,
	          values_array,
	          &record_flags,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_data_definition_read_record(
	          data_definition,
	          file_io_handle,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          NULL,
	          NULL,
	          values_array,
	          &record_flags,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_data_definition_read_record(
	          data_definition,
	          file_io_handle,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          table_definition,
	          NULL,
	          NULL,
	          &record_flags,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_data_definition_read_record(
	          data_definition,
	          file_io_handle,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          table_definition,
	          NULL,
	          values_array,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	data_definition->page_value_index = 99;

	result = libesedb_data_definition_read_record(
	          data_definition,
	          file_io_handle,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          table_definition,
	          NULL,
	          values_array,
	          &record_flags,
	          &error );

	data_definition->page_value_index = 0;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test regular LINEAR tagged record read
	 */
	result = libesedb_data_definition_read_record(
	          data_definition,
	          file_io_handle,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          table_definition,
	          NULL,
	          values_array,
	          &record_flags,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_get_number_of_entries(
	          values_array,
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

	/* Test LINEAR tagged record read with template_table_definition
	 */
	result = libcdata_array_clear(
	          values_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfvalue_value_free,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_data_definition_read_record(
	          data_definition,
	          file_io_handle,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          table_definition,
	          table_definition,
	          values_array,
	          &record_flags,
	          &error );

	if( result == -1 )
	{
		libcerror_error_free(
		 &error );
	}

	/* Test libesedb_data_definition_read_long_value (valid 8B and invalid 16B)
	 */
	data_definition->page_value_index = 1;
	data_definition->data_offset      = 40 + 16;
	data_definition->data_size        = 8;

	result = libesedb_data_definition_read_long_value(
	          data_definition,
	          file_io_handle,
	          pages_vector,
	          pages_cache,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	data_definition->page_value_index = 0;
	data_definition->data_offset      = 40;
	data_definition->data_size        = 16;

	result = libesedb_data_definition_read_long_value(
	          data_definition,
	          file_io_handle,
	          pages_vector,
	          pages_cache,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libesedb_data_definition_read_long_value_segment (uncompressed + compressed)
	 */
	result = libfdata_list_initialize(
	          &data_segments_list,
	          (intptr_t *) io_handle,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_NON_MANAGED,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	data_definition->page_value_index = 1;
	data_definition->data_offset      = 40 + 16;
	data_definition->data_size        = 8;

	result = libesedb_data_definition_read_long_value_segment(
	          data_definition,
	          file_io_handle,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          0,
	          data_segments_list,
	          &next_segment_offset,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "next_segment_offset",
	 next_segment_offset,
	 (uint32_t) 8 );

	data_definition->page_value_index = 2;
	data_definition->data_offset      = 40 + 24;
	data_definition->data_size        = 8;

	/* Before format revision 0x11 a leading 0x18 byte is not treated as compressed
	 */
	io_handle->format_revision = 0x0000000c;

	result = libesedb_data_definition_read_long_value_segment(
	          data_definition,
	          file_io_handle,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          8,
	          data_segments_list,
	          &next_segment_offset,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "next_segment_offset",
	 next_segment_offset,
	 (uint32_t) 16 );

	/* From format revision 0x11 onward a leading 0x18 byte indicates LZXPRESS compression
	 */
	io_handle->format_revision = LIBESEDB_FORMAT_REVISION_EXTENDED_PAGE_HEADER;

	result = libesedb_data_definition_read_long_value_segment(
	          data_definition,
	          file_io_handle,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          16,
	          data_segments_list,
	          &next_segment_offset,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "next_segment_offset",
	 next_segment_offset,
	 (uint32_t) 32 );

	/* Test error cases: NULL args, invalid page value index, zero-size segment, and offset overflow
	 */
	result = libesedb_data_definition_read_long_value_segment(
	          data_definition,
	          file_io_handle,
	          NULL,
	          pages_vector,
	          pages_cache,
	          0,
	          data_segments_list,
	          &next_segment_offset,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_data_definition_read_long_value_segment(
	          data_definition,
	          file_io_handle,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          0,
	          NULL,
	          &next_segment_offset,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_data_definition_read_long_value_segment(
	          data_definition,
	          file_io_handle,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          0,
	          data_segments_list,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	data_definition->page_value_index = 99;

	result = libesedb_data_definition_read_long_value_segment(
	          data_definition,
	          file_io_handle,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          0,
	          data_segments_list,
	          &next_segment_offset,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	data_definition->page_value_index = 1;
	data_definition->data_offset      = 40 + 24;
	data_definition->data_size        = 0;

	result = libesedb_data_definition_read_long_value_segment(
	          data_definition,
	          file_io_handle,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          32,
	          data_segments_list,
	          &next_segment_offset,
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

	data_definition->page_value_index = 2;
	data_definition->data_offset      = 40 + 24;
	data_definition->data_size        = 8;

	result = libesedb_data_definition_read_long_value_segment(
	          data_definition,
	          file_io_handle,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          UINT32_MAX,
	          data_segments_list,
	          &next_segment_offset,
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
	result = libfdata_list_free(
	          &data_segments_list,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = libcdata_array_free(
	          &values_array,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libfvalue_value_free,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_data_definition_free(
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_definition_free(
	          &table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfcache_cache_free(
	          &pages_cache,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_vector_free(
	          &pages_vector,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_io_handle_free(
	          &io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_segments_list != NULL )
	{
		libfdata_list_free(
		 &data_segments_list,
		 NULL );
	}
	if( values_array != NULL )
	{
		libcdata_array_free(
		 &values_array,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libfvalue_value_free,
		 NULL );
	}
	if( data_definition != NULL )
	{
		libesedb_data_definition_free(
		 &data_definition,
		 NULL );
	}
	if( col2 != NULL )
	{
		libesedb_catalog_definition_free(
		 &col2,
		 NULL );
	}
	if( col1 != NULL )
	{
		libesedb_catalog_definition_free(
		 &col1,
		 NULL );
	}
	if( table_definition != NULL )
	{
		libesedb_table_definition_free(
		 &table_definition,
		 NULL );
	}
	if( table_cat != NULL )
	{
		libesedb_catalog_definition_free(
		 &table_cat,
		 NULL );
	}
	if( pages_cache != NULL )
	{
		libfcache_cache_free(
		 &pages_cache,
		 NULL );
	}
	if( pages_vector != NULL )
	{
		libfdata_vector_free(
		 &pages_vector,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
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

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

	ESEDB_TEST_RUN(
	 "libesedb_data_definition_initialize",
	 esedb_test_data_definition_initialize );

	ESEDB_TEST_RUN(
	 "libesedb_data_definition_free",
	 esedb_test_data_definition_free );

	ESEDB_TEST_RUN(
	 "libesedb_data_definition_read_data",
	 esedb_test_data_definition_read_data );

	ESEDB_TEST_RUN(
	 "libesedb_data_definition_read_record",
	 esedb_test_data_definition_read_record );

	ESEDB_TEST_RUN(
	 "libesedb_data_definition_read_record_linear",
	 esedb_test_data_definition_read_record_linear );

	ESEDB_TEST_RUN(
	 "libesedb_data_definition_read_long_value",
	 esedb_test_data_definition_read_long_value );

	ESEDB_TEST_RUN(
	 "libesedb_data_definition_read_long_value_segment",
	 esedb_test_data_definition_read_long_value_segment );

#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

