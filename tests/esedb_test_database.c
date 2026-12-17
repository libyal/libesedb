/*
 * Library database type test program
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
#include "esedb_test_libcerror.h"
#include "esedb_test_libesedb.h"
#include "esedb_test_libfcache.h"
#include "esedb_test_libfdata.h"
#include "esedb_test_macros.h"
#include "esedb_test_memory.h"
#include "esedb_test_unused.h"

#include "../libesedb/libesedb_database.h"
#include "../libesedb/libesedb_definitions.h"
#include "../libesedb/libesedb_io_handle.h"
#include "../libesedb/libesedb_page.h"

uint8_t esedb_test_database_root_header_data[ 16 ] = {
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

uint8_t esedb_test_database_leaf_value_data[ 8 ] = {
	0x02, 0x00, 0x01, 0x00, 0xaa, 0xbb, 0xcc, 0xdd
};

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

/* Tests the libesedb_database_initialize function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_database_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libesedb_database_t *database   = NULL;
	libesedb_io_handle_t *io_handle = NULL;
	int result                      = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 3;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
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
	io_handle->file_size       = 16777216;
	io_handle->page_size       = 4096;

	/* Test regular cases
	 */
	result = libesedb_database_initialize(
	          &database,
	          io_handle,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "database",
	 database );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_database_free(
	          &database,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "database",
	 database );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_database_initialize(
	          NULL,
	          io_handle,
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

	database = (libesedb_database_t *) 0x12345678UL;

	result = libesedb_database_initialize(
	          &database,
	          io_handle,
	          NULL,
	          NULL,
	          &error );

	database = NULL;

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
		/* Test libesedb_database_initialize with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = libesedb_database_initialize(
		          &database,
		          io_handle,
		          NULL,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( database != NULL )
			{
				libesedb_database_free(
				 &database,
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
			 "database",
			 database );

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
		/* Test libesedb_database_initialize with memset failing
		 */
		esedb_test_memset_attempts_before_fail = test_number;

		result = libesedb_database_initialize(
		          &database,
		          io_handle,
		          NULL,
		          NULL,
		          &error );

		if( esedb_test_memset_attempts_before_fail != -1 )
		{
			esedb_test_memset_attempts_before_fail = -1;

			if( database != NULL )
			{
				libesedb_database_free(
				 &database,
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
			 "database",
			 database );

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
	if( database != NULL )
	{
		libesedb_database_free(
		 &database,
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

/* Tests the libesedb_database_free function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_database_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libesedb_database_free(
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

/* Helper to write a page tag and value data into a synthetic 4096-byte ESE page
 */
void esedb_test_database_write_page_tag(
      uint8_t *page_data,
      uint16_t tag_index,
      uint16_t value_offset,
      uint16_t value_size,
      uint8_t tag_flags,
      const uint8_t *value_data )
{
	size_t tag_position = 4096 - ( (size_t) ( tag_index + 1 ) * 4 );
	uint16_t encoded    = (uint16_t) ( ( (uint16_t) tag_flags << 13 ) | ( value_offset & 0x1fff ) );

	byte_stream_copy_from_uint16_little_endian(
	 &( page_data[ tag_position ] ),
	 value_size );

	byte_stream_copy_from_uint16_little_endian(
	 &( page_data[ tag_position + 2 ] ),
	 encoded );

	if( ( value_data != NULL )
	 && ( value_size > 0 ) )
	{
		if( memory_copy(
		     &( page_data[ 40 + value_offset ] ),
		     value_data,
		     value_size ) == NULL )
		{
			return;
		}
	}
}

/* Tests the libesedb_database_read_values_from_leaf_page function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_database_read_values_from_leaf_page(
     void )
{
	uint8_t page_data[ 4096 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libesedb_database_t *database    = NULL;
	libesedb_io_handle_t *io_handle  = NULL;
	libesedb_page_t *branch_page     = NULL;
	libesedb_page_t *leaf_page       = NULL;
	int current_leaf_value_index     = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libesedb_io_handle_initialize(
	          &io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->format_revision = 0x0000000c;
	io_handle->file_size       = 16384;
	io_handle->page_size       = 4096;

	result = libesedb_database_initialize(
	          &database,
	          io_handle,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Build a leaf page with 1 defunct tag and 1 live tag
	 */
	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "memory_set",
	 memory_set(
	  page_data,
	  0,
	  4096 ) );

	byte_stream_copy_from_uint32_little_endian(
	 &( page_data[ 4 ] ),
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( page_data[ 24 ] ),
	 LIBESEDB_FDP_OBJECT_IDENTIFIER_DATABASE );

	byte_stream_copy_from_uint16_little_endian(
	 &( page_data[ 34 ] ),
	 3 );

	byte_stream_copy_from_uint32_little_endian(
	 &( page_data[ 36 ] ),
	 LIBESEDB_PAGE_FLAG_IS_ROOT | LIBESEDB_PAGE_FLAG_IS_LEAF );

	esedb_test_database_write_page_tag(
	 page_data,
	 0,
	 0,
	 16,
	 0,
	 esedb_test_database_root_header_data );

	esedb_test_database_write_page_tag(
	 page_data,
	 1,
	 16,
	 8,
	 LIBESEDB_PAGE_TAG_FLAG_IS_DEFUNCT,
	 esedb_test_database_leaf_value_data );

	esedb_test_database_write_page_tag(
	 page_data,
	 2,
	 24,
	 8,
	 0,
	 esedb_test_database_leaf_value_data );

	result = esedb_test_open_file_io_handle(
	          &file_io_handle,
	          page_data,
	          4096,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_initialize(
	          &leaf_page,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_read_file_io_handle(
	          leaf_page,
	          io_handle,
	          file_io_handle,
	          0,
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

	/* Test regular cases
	 */
	result = libesedb_database_read_values_from_leaf_page(
	          database,
	          leaf_page,
	          &current_leaf_value_index,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "current_leaf_value_index",
	 current_leaf_value_index,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_database_read_values_from_leaf_page(
	          NULL,
	          leaf_page,
	          &current_leaf_value_index,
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

	result = libesedb_database_read_values_from_leaf_page(
	          database,
	          leaf_page,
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

	result = libesedb_database_read_values_from_leaf_page(
	          database,
	          NULL,
	          &current_leaf_value_index,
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

	/* Test INT_MAX overflow on current_leaf_value_index
	 */
	current_leaf_value_index = INT_MAX;

	result = libesedb_database_read_values_from_leaf_page(
	          database,
	          leaf_page,
	          &current_leaf_value_index,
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

	current_leaf_value_index = 0;

	/* Test non-leaf page error
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( page_data[ 36 ] ),
	 LIBESEDB_PAGE_FLAG_IS_ROOT );

	result = esedb_test_open_file_io_handle(
	          &file_io_handle,
	          page_data,
	          4096,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_initialize(
	          &branch_page,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_read_file_io_handle(
	          branch_page,
	          io_handle,
	          file_io_handle,
	          0,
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

	result = libesedb_database_read_values_from_leaf_page(
	          database,
	          branch_page,
	          &current_leaf_value_index,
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
	result = libesedb_page_free(
	          &branch_page,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_free(
	          &leaf_page,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_database_free(
	          &database,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( branch_page != NULL )
	{
		libesedb_page_free(
		 &branch_page,
		 NULL );
	}
	if( leaf_page != NULL )
	{
		libesedb_page_free(
		 &leaf_page,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( database != NULL )
	{
		libesedb_database_free(
		 &database,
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

/* Tests the libesedb_database_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_database_read_file_io_handle(
     void )
{
	uint8_t image_data[ 16384 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libesedb_database_t *database    = NULL;
	libesedb_io_handle_t *io_handle  = NULL;
	libfcache_cache_t *pages_cache   = NULL;
	libfdata_vector_t *pages_vector  = NULL;
	uint8_t *page1                   = NULL;
	int result                       = 0;
	int segment_index                = 0;

	/* Initialize test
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

	byte_stream_copy_from_uint32_little_endian(
	 &( page1[ 24 ] ),
	 LIBESEDB_FDP_OBJECT_IDENTIFIER_DATABASE );

	byte_stream_copy_from_uint16_little_endian(
	 &( page1[ 34 ] ),
	 2 );

	byte_stream_copy_from_uint32_little_endian(
	 &( page1[ 36 ] ),
	 LIBESEDB_PAGE_FLAG_IS_ROOT | LIBESEDB_PAGE_FLAG_IS_LEAF );

	esedb_test_database_write_page_tag(
	 page1,
	 0,
	 0,
	 16,
	 0,
	 esedb_test_database_root_header_data );

	esedb_test_database_write_page_tag(
	 page1,
	 1,
	 16,
	 8,
	 0,
	 esedb_test_database_leaf_value_data );

	result = libesedb_io_handle_initialize(
	          &io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

	result = libesedb_database_initialize(
	          &database,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libesedb_database_read_file_io_handle(
	          database,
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
	result = libesedb_database_read_file_io_handle(
	          NULL,
	          file_io_handle,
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

	result = libesedb_database_read_file_io_handle(
	          database,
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

	/* Test duplicate page loop detection (re-reading same database with populated page_block_tree)
	 */
	result = libesedb_database_read_file_io_handle(
	          database,
	          file_io_handle,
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
	result = libesedb_database_free(
	          &database,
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
	if( database != NULL )
	{
		libesedb_database_free(
		 &database,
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
	 "libesedb_database_initialize",
	 esedb_test_database_initialize );

	ESEDB_TEST_RUN(
	 "libesedb_database_free",
	 esedb_test_database_free );

	ESEDB_TEST_RUN(
	 "libesedb_database_read_values_from_leaf_page",
	 esedb_test_database_read_values_from_leaf_page );

	ESEDB_TEST_RUN(
	 "libesedb_database_read_file_io_handle",
	 esedb_test_database_read_file_io_handle );

#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

