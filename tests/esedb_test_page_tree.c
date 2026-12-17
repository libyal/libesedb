/*
 * Library page_tree type testing program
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

#include "../libesedb/libesedb_data_definition.h"
#include "../libesedb/libesedb_definitions.h"
#include "../libesedb/libesedb_io_handle.h"
#include "../libesedb/libesedb_page.h"
#include "../libesedb/libesedb_page_tree.h"
#include "../libesedb/libesedb_page_tree_key.h"

/* Root header with initial_number_of_pages=1, parent_fdp=1, extent_space=0, space_tree_page_number=4
 */
uint8_t esedb_test_page_tree_root_header[ 16 ] = {
	0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00
};

/* Branch entry 1: local_key_size=2, key={0x00,0x02}, child_page_number=2
 */
uint8_t esedb_test_page_tree_branch1[ 8 ] = {
	0x02, 0x00, 0x00, 0x02, 0x02, 0x00, 0x00, 0x00
};

/* Branch entry 2: local_key_size=2, key={0x00,0x04}, child_page_number=3
 */
uint8_t esedb_test_page_tree_branch2[ 8 ] = {
	0x02, 0x00, 0x00, 0x04, 0x03, 0x00, 0x00, 0x00
};

/* Common key prefix on page 2: {0x00}
 */
uint8_t esedb_test_page_tree_common_key[ 1 ] = {
	0x00
};

/* Leaf entry on page 2 with HAS_COMMON_KEY_SIZE: common_key_size=1, local_key_size=1, key={0x01}, data="A"
 */
uint8_t esedb_test_page_tree_leaf1[ 6 ] = {
	0x01, 0x00, 0x01, 0x00, 0x01, 0x41
};

/* Leaf entry on page 3 without common key: local_key_size=2, key={0x00,0x03}, data="B"
 */
uint8_t esedb_test_page_tree_leaf2[ 5 ] = {
	0x02, 0x00, 0x00, 0x03, 0x42
};

/* Space tree leaf value on page 4
 */
uint8_t esedb_test_page_tree_space_leaf[ 8 ] = {
	0x02, 0x00, 0x01, 0x00, 0x04, 0x00, 0x00, 0x00
};

uint8_t esedb_test_page_tree_search_key1[ 2 ] = {
	0x00, 0x01
};

uint8_t esedb_test_page_tree_search_key2[ 2 ] = {
	0x00, 0x03
};

uint8_t esedb_test_page_tree_search_missing[ 2 ] = {
	0x00, 0x02
};

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

/* Tests the libesedb_page_tree_initialize function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_page_tree_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libesedb_io_handle_t *io_handle = NULL;
	libesedb_page_tree_t *page_tree = NULL;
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

	/* Test page_tree initialization
	 */
	result = libesedb_page_tree_initialize(
	          &page_tree,
	          io_handle,
	          NULL,
	          NULL,
	          0,
	          1,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "page_tree",
	 page_tree );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_page_tree_free(
	          &page_tree,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "page_tree",
	 page_tree );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_page_tree_initialize(
	          NULL,
	          io_handle,
	          NULL,
	          NULL,
	          0,
	          1,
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

	page_tree = (libesedb_page_tree_t *) 0x12345678UL;

	result = libesedb_page_tree_initialize(
	          &page_tree,
	          io_handle,
	          NULL,
	          NULL,
	          0,
	          1,
	          NULL,
	          NULL,
	          &error );

	page_tree = NULL;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libesedb_page_tree_initialize(
	          &page_tree,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          1,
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

#if defined( HAVE_ESEDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libesedb_page_tree_initialize with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = libesedb_page_tree_initialize(
		          &page_tree,
		          io_handle,
		          NULL,
		          NULL,
		          0,
		          1,
		          NULL,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( page_tree != NULL )
			{
				libesedb_page_tree_free(
				 &page_tree,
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
			 "page_tree",
			 page_tree );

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
		/* Test libesedb_page_tree_initialize with memset failing
		 */
		esedb_test_memset_attempts_before_fail = test_number;

		result = libesedb_page_tree_initialize(
		          &page_tree,
		          io_handle,
		          NULL,
		          NULL,
		          0,
		          1,
		          NULL,
		          NULL,
		          &error );

		if( esedb_test_memset_attempts_before_fail != -1 )
		{
			esedb_test_memset_attempts_before_fail = -1;

			if( page_tree != NULL )
			{
				libesedb_page_tree_free(
				 &page_tree,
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
			 "page_tree",
			 page_tree );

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
	if( page_tree != NULL )
	{
		libesedb_page_tree_free(
		 &page_tree,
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

/* Tests the libesedb_page_tree_free function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_page_tree_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libesedb_page_tree_free(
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

/* Tests the libesedb_page_tree_read_root_page_header function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_page_tree_read_root_page_header(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libesedb_page_tree_read_root_page_header(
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

/* Helper to write a page tag and value data into a synthetic 4096-byte ESE page
 */
void esedb_test_page_tree_write_page_tag(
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

/* Helper to build a synthetic 4-page B-tree image (24576 bytes)
 */
void esedb_test_page_tree_build_image(
      uint8_t *image_data )
{
	uint8_t *page1 = NULL;
	uint8_t *page2 = NULL;
	uint8_t *page3 = NULL;
	uint8_t *page4 = NULL;

	if( memory_set(
	     image_data,
	     0,
	     24576 ) == NULL )
	{
		return;
	}
	page1 = &( image_data[ 8192 ] );
	page2 = &( image_data[ 12288 ] );
	page3 = &( image_data[ 16384 ] );
	page4 = &( image_data[ 20480 ] );

	/* Page 1: branch root page pointing to pages 2 and 3, space tree at page 4
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( page1[ 4 ] ),
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( page1[ 24 ] ),
	 2 );

	byte_stream_copy_from_uint16_little_endian(
	 &( page1[ 34 ] ),
	 3 );

	byte_stream_copy_from_uint32_little_endian(
	 &( page1[ 36 ] ),
	 LIBESEDB_PAGE_FLAG_IS_ROOT );

	esedb_test_page_tree_write_page_tag(
	 page1,
	 0,
	 0,
	 16,
	 0,
	 esedb_test_page_tree_root_header );

	esedb_test_page_tree_write_page_tag(
	 page1,
	 1,
	 16,
	 8,
	 0,
	 esedb_test_page_tree_branch1 );

	esedb_test_page_tree_write_page_tag(
	 page1,
	 2,
	 24,
	 8,
	 0,
	 esedb_test_page_tree_branch2 );

	/* Page 2: leaf page (next_page=3) with common key prefix, 1 live leaf, 1 defunct leaf
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( page2[ 4 ] ),
	 2 );

	byte_stream_copy_from_uint32_little_endian(
	 &( page2[ 20 ] ),
	 3 );

	byte_stream_copy_from_uint32_little_endian(
	 &( page2[ 24 ] ),
	 2 );

	byte_stream_copy_from_uint16_little_endian(
	 &( page2[ 34 ] ),
	 3 );

	byte_stream_copy_from_uint32_little_endian(
	 &( page2[ 36 ] ),
	 LIBESEDB_PAGE_FLAG_IS_LEAF );

	esedb_test_page_tree_write_page_tag(
	 page2,
	 0,
	 0,
	 1,
	 0,
	 esedb_test_page_tree_common_key );

	esedb_test_page_tree_write_page_tag(
	 page2,
	 1,
	 2,
	 6,
	 LIBESEDB_PAGE_TAG_FLAG_HAS_COMMON_KEY_SIZE,
	 esedb_test_page_tree_leaf1 );

	esedb_test_page_tree_write_page_tag(
	 page2,
	 2,
	 8,
	 6,
	 LIBESEDB_PAGE_TAG_FLAG_IS_DEFUNCT,
	 esedb_test_page_tree_leaf1 );

	/* Page 3: leaf page (previous_page=2, next_page=0) with 1 live leaf
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( page3[ 4 ] ),
	 3 );

	byte_stream_copy_from_uint32_little_endian(
	 &( page3[ 16 ] ),
	 2 );

	byte_stream_copy_from_uint32_little_endian(
	 &( page3[ 24 ] ),
	 2 );

	byte_stream_copy_from_uint16_little_endian(
	 &( page3[ 34 ] ),
	 2 );

	byte_stream_copy_from_uint32_little_endian(
	 &( page3[ 36 ] ),
	 LIBESEDB_PAGE_FLAG_IS_LEAF );

	esedb_test_page_tree_write_page_tag(
	 page3,
	 0,
	 0,
	 0,
	 0,
	 NULL );

	esedb_test_page_tree_write_page_tag(
	 page3,
	 1,
	 0,
	 5,
	 0,
	 esedb_test_page_tree_leaf2 );

	/* Page 4: space tree root leaf page
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( page4[ 4 ] ),
	 4 );

	byte_stream_copy_from_uint32_little_endian(
	 &( page4[ 24 ] ),
	 2 );

	byte_stream_copy_from_uint16_little_endian(
	 &( page4[ 34 ] ),
	 2 );

	byte_stream_copy_from_uint32_little_endian(
	 &( page4[ 36 ] ),
	 LIBESEDB_PAGE_FLAG_IS_ROOT | LIBESEDB_PAGE_FLAG_IS_LEAF | LIBESEDB_PAGE_FLAG_IS_SPACE_TREE );

	esedb_test_page_tree_write_page_tag(
	 page4,
	 0,
	 0,
	 16,
	 0,
	 esedb_test_page_tree_root_header );

	esedb_test_page_tree_write_page_tag(
	 page4,
	 1,
	 16,
	 8,
	 0,
	 esedb_test_page_tree_space_leaf );
}

/* Tests the libesedb_page_tree traversal, lookup, and space tree functions
 * Returns 1 if successful or 0 if not
 */
int esedb_test_page_tree_operations(
     void )
{
	uint8_t image_data[ 24576 ];

	libbfio_handle_t *file_io_handle            = NULL;
	libcerror_error_t *error                    = NULL;
	libesedb_data_definition_t *data_definition = NULL;
	libesedb_io_handle_t *io_handle             = NULL;
	libesedb_page_t *root_page                  = NULL;
	libesedb_page_tree_t *page_tree             = NULL;
	libesedb_page_tree_key_t *search_key        = NULL;
	libfcache_cache_t *pages_cache              = NULL;
	libfdata_vector_t *pages_vector             = NULL;
	uint32_t first_leaf_page_number             = 0;
	int number_of_leaf_values                   = 0;
	int result                                  = 0;
	int segment_index                           = 0;

	/* Initialize test
	 */
	esedb_test_page_tree_build_image(
	 image_data );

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
	          24576,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          24576,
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
	          8,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_initialize(
	          &page_tree,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          2,
	          1,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libesedb_page_tree_read_root_page_header
	 */
	result = libfdata_vector_get_element_value_by_index(
	          pages_vector,
	          (intptr_t *) file_io_handle,
	          (libfdata_cache_t *) pages_cache,
	          0,
	          (intptr_t **) &root_page,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_read_root_page_header(
	          page_tree,
	          root_page,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libesedb_page_tree_read_space_trees
	 */
	result = libesedb_page_tree_read_space_trees(
	          page_tree,
	          file_io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_read_space_trees(
	          NULL,
	          file_io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libesedb_page_tree_get_get_first_leaf_page_number (branch -> page 2)
	 */
	result = libesedb_page_tree_get_get_first_leaf_page_number(
	          page_tree,
	          file_io_handle,
	          &first_leaf_page_number,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "first_leaf_page_number",
	 first_leaf_page_number,
	 (uint32_t) 2 );

	result = libesedb_page_tree_get_get_first_leaf_page_number(
	          NULL,
	          file_io_handle,
	          &first_leaf_page_number,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Re-initialize page_tree so page_block_tree is fresh for get_number_of_leaf_values
	 */
	result = libesedb_page_tree_free(
	          &page_tree,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_initialize(
	          &page_tree,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          1,
	          1,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libesedb_page_tree_get_number_of_leaf_values (walks page 2 -> page 3)
	 */
	result = libesedb_page_tree_get_number_of_leaf_values(
	          page_tree,
	          file_io_handle,
	          &number_of_leaf_values,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_leaf_values",
	 number_of_leaf_values,
	 2 );

	result = libesedb_page_tree_get_number_of_leaf_values(
	          NULL,
	          file_io_handle,
	          &number_of_leaf_values,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_page_tree_get_number_of_leaf_values(
	          page_tree,
	          file_io_handle,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libesedb_page_tree_get_leaf_value_by_index (index 0 on page 2, index 1 on page 3)
	 */
	result = libesedb_page_tree_get_leaf_value_by_index(
	          page_tree,
	          file_io_handle,
	          0,
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "data_definition",
	 data_definition );

	result = libesedb_data_definition_free(
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_get_leaf_value_by_index(
	          page_tree,
	          file_io_handle,
	          1,
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "data_definition",
	 data_definition );

	result = libesedb_data_definition_free(
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_get_leaf_value_by_index(
	          NULL,
	          file_io_handle,
	          0,
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_page_tree_get_leaf_value_by_index(
	          page_tree,
	          file_io_handle,
	          -1,
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_page_tree_get_leaf_value_by_index(
	          page_tree,
	          file_io_handle,
	          5,
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libesedb_page_tree_get_leaf_value_by_key (found on page 2, found on page 3, not found)
	 */
	result = libesedb_page_tree_key_initialize(
	          &search_key,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	search_key->type = LIBESEDB_KEY_TYPE_INDEX_VALUE;

	result = libesedb_page_tree_key_set_data(
	          search_key,
	          esedb_test_page_tree_search_key1,
	          2,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_get_leaf_value_by_key(
	          page_tree,
	          file_io_handle,
	          search_key,
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "data_definition",
	 data_definition );

	result = libesedb_data_definition_free(
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_key_free(
	          &search_key,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_key_initialize(
	          &search_key,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	search_key->type = LIBESEDB_KEY_TYPE_INDEX_VALUE;

	result = libesedb_page_tree_key_set_data(
	          search_key,
	          esedb_test_page_tree_search_key2,
	          2,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_get_leaf_value_by_key(
	          page_tree,
	          file_io_handle,
	          search_key,
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "data_definition",
	 data_definition );

	result = libesedb_data_definition_free(
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_key_free(
	          &search_key,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_key_initialize(
	          &search_key,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	search_key->type = LIBESEDB_KEY_TYPE_INDEX_VALUE;

	result = libesedb_page_tree_key_set_data(
	          search_key,
	          esedb_test_page_tree_search_missing,
	          2,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_get_leaf_value_by_key(
	          page_tree,
	          file_io_handle,
	          search_key,
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_page_tree_get_leaf_value_by_key(
	          NULL,
	          file_io_handle,
	          search_key,
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_page_tree_get_leaf_value_by_key(
	          page_tree,
	          file_io_handle,
	          NULL,
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libesedb_page_tree_key_free(
	          &search_key,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_free(
	          &page_tree,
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
	if( data_definition != NULL )
	{
		libesedb_data_definition_free(
		 &data_definition,
		 NULL );
	}
	if( search_key != NULL )
	{
		libesedb_page_tree_key_free(
		 &search_key,
		 NULL );
	}
	if( page_tree != NULL )
	{
		libesedb_page_tree_free(
		 &page_tree,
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
	 "libesedb_page_tree_initialize",
	 esedb_test_page_tree_initialize );

	ESEDB_TEST_RUN(
	 "libesedb_page_tree_free",
	 esedb_test_page_tree_free );

	ESEDB_TEST_RUN(
	 "libesedb_page_tree_read_root_page_header",
	 esedb_test_page_tree_read_root_page_header );

	ESEDB_TEST_RUN(
	 "libesedb_page_tree_operations",
	 esedb_test_page_tree_operations );

#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

