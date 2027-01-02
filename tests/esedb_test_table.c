/*
 * Library table type test program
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
#include "esedb_test_macros.h"
#include "esedb_test_memory.h"
#include "esedb_test_unused.h"

#include "../libesedb/libesedb_catalog_definition.h"
#include "../libesedb/libesedb_column.h"
#include "../libesedb/libesedb_definitions.h"
#include "../libesedb/libesedb_index.h"
#include "../libesedb/libesedb_io_handle.h"
#include "../libesedb/libesedb_record.h"
#include "../libesedb/libesedb_table.h"
#include "../libesedb/libesedb_table_definition.h"

uint8_t esedb_test_table_catalog_definition_data2[ 97 ] = {
	0x07, 0x82, 0x1f, 0x00, 0x0f, 0x00, 0x00, 0x00, 0x02, 0x00, 0x27, 0x02, 0x00, 0x00, 0x0c, 0x00,
	0x00, 0x00, 0xd0, 0x07, 0x00, 0x00, 0x90, 0x10, 0x00, 0x00, 0xb0, 0x04, 0x00, 0x00, 0x80, 0x14,
	0x00, 0x14, 0x80, 0x2f, 0x00, 0x53, 0x53, 0x79, 0x73, 0x74, 0x65, 0x6d, 0x5f, 0x4d, 0x75, 0x73,
	0x69, 0x63, 0x5f, 0x41, 0x72, 0x74, 0x69, 0x73, 0x74, 0x6d, 0x73, 0x73, 0x72, 0x63, 0x68, 0x2e,
	0x64, 0x6c, 0x6c, 0x21, 0x43, 0x6f, 0x6e, 0x63, 0x61, 0x74, 0x56, 0x65, 0x63, 0x74, 0x56, 0x61,
	0x6c, 0x75, 0x65, 0x73, 0x00, 0x01, 0x04, 0x00, 0x01, 0x26, 0x02, 0x00, 0x00, 0x0c, 0x00, 0x00,
	0x00
};

uint8_t esedb_test_table_root_header_data[ 16 ] = {
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

uint8_t esedb_test_table_leaf_value[ 14 ] = {
	0x04, 0x00, 0x01, 0x00, 0x00, 0x00,
	0x01, 0x7f, 0x08, 0x00, 0x2a, 0x00, 0x00, 0x00
};

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

/* Helper to write a page tag and value data into a synthetic 4096-byte ESE page
 */
void esedb_test_table_write_page_tag(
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

/* Tests the libesedb_table_initialize function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_table_initialize(
     void )
{
	libcerror_error_t *error                                     = NULL;
	libesedb_catalog_definition_t *long_value_catalog_definition = NULL;
	libesedb_catalog_definition_t *table_catalog_definition      = NULL;
	libesedb_io_handle_t *io_handle                              = NULL;
	libesedb_table_t *table                                      = NULL;
	libesedb_table_definition_t *table_definition                = NULL;
	int result                                                   = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests                              = 10;
	int number_of_memset_fail_tests                              = 1;
	int test_number                                              = 0;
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

	result = libesedb_catalog_definition_initialize(
	          &table_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	table_catalog_definition->type                    = LIBESEDB_CATALOG_DEFINITION_TYPE_TABLE;
	table_catalog_definition->identifier              = 2;
	table_catalog_definition->father_data_page_number = 1;

	result = libesedb_table_definition_initialize(
	          &table_definition,
	          table_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	table_catalog_definition = NULL;

	/* Test regular cases (without long value catalog definition)
	 */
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

	result = libesedb_table_free(
	          &table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases (with long value catalog definition)
	 */
	result = libesedb_catalog_definition_initialize(
	          &long_value_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	long_value_catalog_definition->type                    = LIBESEDB_CATALOG_DEFINITION_TYPE_LONG_VALUE;
	long_value_catalog_definition->identifier              = 4;
	long_value_catalog_definition->father_data_page_number = 2;

	result = libesedb_table_definition_set_long_value_catalog_definition(
	          table_definition,
	          long_value_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	long_value_catalog_definition = NULL;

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

	result = libesedb_table_free(
	          &table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libesedb_table_initialize(
	          NULL,
	          NULL,
	          io_handle,
	          table_definition,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	table = (libesedb_table_t *) 0x12345678UL;

	result = libesedb_table_initialize(
	          &table,
	          NULL,
	          io_handle,
	          table_definition,
	          NULL,
	          &error );

	table = NULL;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_initialize(
	          &table,
	          NULL,
	          NULL,
	          table_definition,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_initialize(
	          &table,
	          NULL,
	          io_handle,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_ESEDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libesedb_table_initialize with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = libesedb_table_initialize(
		          &table,
		          NULL,
		          io_handle,
		          table_definition,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( table != NULL )
			{
				libesedb_table_free(
				 &table,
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
			 "table",
			 table );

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
		/* Test libesedb_table_initialize with memset failing
		 */
		esedb_test_memset_attempts_before_fail = test_number;

		result = libesedb_table_initialize(
		          &table,
		          NULL,
		          io_handle,
		          table_definition,
		          NULL,
		          &error );

		if( esedb_test_memset_attempts_before_fail != -1 )
		{
			esedb_test_memset_attempts_before_fail = -1;

			if( table != NULL )
			{
				libesedb_table_free(
				 &table,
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
			 "table",
			 table );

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
	result = libesedb_table_definition_free(
	          &table_definition,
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
	if( table != NULL )
	{
		libesedb_table_free(
		 &table,
		 NULL );
	}
	if( long_value_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &long_value_catalog_definition,
		 NULL );
	}
	if( table_definition != NULL )
	{
		libesedb_table_definition_free(
		 &table_definition,
		 NULL );
	}
	if( table_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &table_catalog_definition,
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

/* Tests the libesedb_table_free function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_table_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libesedb_table_free(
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

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

/* Tests the libesedb_table getters, columns, indexes, and records functions
 * Returns 1 if successful or 0 if not
 */
int esedb_test_table_getters(
     void )
{
	uint8_t image_data[ 16384 ];
	uint8_t utf8_string[ 64 ];
	uint16_t utf16_string[ 64 ];

	libbfio_handle_t *file_io_handle                          = NULL;
	libcerror_error_t *error                                  = NULL;
	libesedb_catalog_definition_t *column_catalog_definition  = NULL;
	libesedb_catalog_definition_t *index_catalog_definition   = NULL;
	libesedb_catalog_definition_t *table_catalog_definition   = NULL;
	libesedb_catalog_definition_t *template_catalog_def       = NULL;
	libesedb_catalog_definition_t *template_column_def        = NULL;
	libesedb_column_t *column                                 = NULL;
	libesedb_index_t *index                                   = NULL;
	libesedb_io_handle_t *io_handle                           = NULL;
	libesedb_record_t *record                                 = NULL;
	libesedb_table_t *table                                   = NULL;
	libesedb_table_definition_t *table_definition             = NULL;
	libesedb_table_definition_t *template_table_definition    = NULL;
	uint8_t *page1                                            = NULL;
	size_t utf16_string_size                                  = 0;
	size_t utf8_string_size                                   = 0;
	uint32_t identifier                                       = 0;
	int number_of_columns                                     = 0;
	int number_of_indexes                                     = 0;
	int number_of_records                                     = 0;
	int result                                                = 0;

	/* Build synthetic 1-page table image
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
	 15 );

	byte_stream_copy_from_uint16_little_endian(
	 &( page1[ 34 ] ),
	 2 );

	byte_stream_copy_from_uint32_little_endian(
	 &( page1[ 36 ] ),
	 LIBESEDB_PAGE_FLAG_IS_ROOT | LIBESEDB_PAGE_FLAG_IS_LEAF );

	esedb_test_table_write_page_tag(
	 page1,
	 0,
	 0,
	 16,
	 0,
	 esedb_test_table_root_header_data );

	esedb_test_table_write_page_tag(
	 page1,
	 1,
	 16,
	 14,
	 0,
	 esedb_test_table_leaf_value );

	/* Initialize test objects
	 */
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

	/* Create table catalog definition with name and template name
	 */
	result = libesedb_catalog_definition_initialize(
	          &table_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_catalog_definition_read_data(
	          table_catalog_definition,
	          esedb_test_table_catalog_definition_data2,
	          97,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	table_catalog_definition->type                    = LIBESEDB_CATALOG_DEFINITION_TYPE_TABLE;
	table_catalog_definition->identifier              = 15;
	table_catalog_definition->father_data_page_number = 1;

	result = libesedb_table_definition_initialize(
	          &table_definition,
	          table_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	table_catalog_definition = NULL;

	/* Append 1 column and 1 index to table_definition
	 */
	result = libesedb_catalog_definition_initialize(
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	column_catalog_definition->type        = LIBESEDB_CATALOG_DEFINITION_TYPE_COLUMN;
	column_catalog_definition->identifier  = 1;
	column_catalog_definition->column_type = LIBESEDB_COLUMN_TYPE_INTEGER_32BIT_SIGNED;
	column_catalog_definition->size        = 4;

	result = libesedb_table_definition_append_column_catalog_definition(
	          table_definition,
	          column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	column_catalog_definition = NULL;

	result = libesedb_catalog_definition_initialize(
	          &index_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	index_catalog_definition->type                    = LIBESEDB_CATALOG_DEFINITION_TYPE_INDEX;
	index_catalog_definition->identifier              = 3;
	index_catalog_definition->father_data_page_number = 1;

	result = libesedb_table_definition_append_index_catalog_definition(
	          table_definition,
	          index_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	index_catalog_definition = NULL;

	/* Create template table definition with 1 column
	 */
	result = libesedb_catalog_definition_initialize(
	          &template_catalog_def,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	template_catalog_def->type = LIBESEDB_CATALOG_DEFINITION_TYPE_TABLE;

	result = libesedb_table_definition_initialize(
	          &template_table_definition,
	          template_catalog_def,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	template_catalog_def = NULL;

	result = libesedb_catalog_definition_initialize(
	          &template_column_def,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	template_column_def->type        = LIBESEDB_CATALOG_DEFINITION_TYPE_COLUMN;
	template_column_def->identifier  = 1;
	template_column_def->column_type = LIBESEDB_COLUMN_TYPE_INTEGER_32BIT_SIGNED;
	template_column_def->size        = 4;

	result = libesedb_table_definition_append_column_catalog_definition(
	          template_table_definition,
	          template_column_def,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	template_column_def = NULL;

	result = libesedb_table_initialize(
	          &table,
	          file_io_handle,
	          io_handle,
	          table_definition,
	          template_table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libesedb_table_get_identifier
	 */
	result = libesedb_table_get_identifier(
	          table,
	          &identifier,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "identifier",
	 identifier,
	 (uint32_t) 15 );

	result = libesedb_table_get_identifier(
	          NULL,
	          &identifier,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_identifier(
	          table,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test UTF-8 / UTF-16 name getters
	 */
	result = libesedb_table_get_utf8_name_size(
	          table,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 21 );

	result = libesedb_table_get_utf8_name(
	          table,
	          utf8_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_get_utf16_name_size(
	          table,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 21 );

	result = libesedb_table_get_utf16_name(
	          table,
	          utf16_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test UTF-8 / UTF-16 template name getters
	 */
	result = libesedb_table_get_utf8_template_name_size(
	          table,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 28 );

	result = libesedb_table_get_utf8_template_name(
	          table,
	          utf8_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_get_utf16_template_name_size(
	          table,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 28 );

	result = libesedb_table_get_utf16_template_name(
	          table,
	          utf16_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Error cases for name and template name getters
	 */
	result = libesedb_table_get_utf8_name_size(
	          NULL,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_utf8_name(
	          NULL,
	          utf8_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_utf16_name_size(
	          NULL,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_utf16_name(
	          NULL,
	          utf16_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_utf8_template_name_size(
	          NULL,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_utf8_template_name(
	          NULL,
	          utf8_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_utf16_template_name_size(
	          NULL,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_utf16_template_name(
	          NULL,
	          utf16_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libesedb_table_get_number_of_columns (with and without template table)
	 */
	result = libesedb_table_get_number_of_columns(
	          table,
	          &number_of_columns,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_columns",
	 number_of_columns,
	 2 );

	result = libesedb_table_get_number_of_columns(
	          table,
	          &number_of_columns,
	          LIBESEDB_GET_COLUMN_FLAG_IGNORE_TEMPLATE_TABLE,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_columns",
	 number_of_columns,
	 1 );

	result = libesedb_table_get_number_of_columns(
	          NULL,
	          &number_of_columns,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_number_of_columns(
	          table,
	          NULL,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_number_of_columns(
	          table,
	          &number_of_columns,
	          0xff,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libesedb_table_get_column (template column 0, table column 1, and ignore template)
	 */
	result = libesedb_table_get_column(
	          table,
	          0,
	          &column,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "column",
	 column );

	result = libesedb_column_free(
	          &column,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_get_column(
	          table,
	          1,
	          &column,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_column_free(
	          &column,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_get_column(
	          table,
	          0,
	          &column,
	          LIBESEDB_GET_COLUMN_FLAG_IGNORE_TEMPLATE_TABLE,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_column_free(
	          &column,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_get_column(
	          NULL,
	          0,
	          &column,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_column(
	          table,
	          0,
	          NULL,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	column = (libesedb_column_t *) 0x12345678UL;

	result = libesedb_table_get_column(
	          table,
	          0,
	          &column,
	          0,
	          &error );

	column = NULL;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_column(
	          table,
	          0,
	          &column,
	          0xff,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_column(
	          table,
	          99,
	          &column,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libesedb_table_get_number_of_indexes and libesedb_table_get_index
	 */
	result = libesedb_table_get_number_of_indexes(
	          table,
	          &number_of_indexes,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_indexes",
	 number_of_indexes,
	 1 );

	result = libesedb_table_get_number_of_indexes(
	          NULL,
	          &number_of_indexes,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_index(
	          table,
	          0,
	          &index,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "index",
	 index );

	result = libesedb_index_free(
	          &index,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_get_index(
	          NULL,
	          0,
	          &index,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_index(
	          table,
	          0,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	index = (libesedb_index_t *) 0x12345678UL;

	result = libesedb_table_get_index(
	          table,
	          0,
	          &index,
	          &error );

	index = NULL;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_index(
	          table,
	          99,
	          &index,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Re-initialize table without template table to test record retrieval
	 */
	result = libesedb_table_free(
	          &table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_initialize(
	          &table,
	          file_io_handle,
	          io_handle,
	          table_definition,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libesedb_table_get_number_of_records and libesedb_table_get_record
	 */
	result = libesedb_table_get_number_of_records(
	          table,
	          &number_of_records,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_records",
	 number_of_records,
	 1 );

	result = libesedb_table_get_number_of_records(
	          NULL,
	          &number_of_records,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_record(
	          table,
	          0,
	          &record,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "record",
	 record );

	result = libesedb_record_free(
	          &record,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_get_record(
	          NULL,
	          0,
	          &record,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_record(
	          table,
	          0,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	record = (libesedb_record_t *) 0x12345678UL;

	result = libesedb_table_get_record(
	          table,
	          0,
	          &record,
	          &error );

	record = NULL;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_record(
	          table,
	          99,
	          &record,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test error cases when internal table_definition is missing
	 */
	( (libesedb_internal_table_t *) table )->table_definition = NULL;

	result = libesedb_table_get_identifier(
	          table,
	          &identifier,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_utf8_name_size(
	          table,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_utf8_name(
	          table,
	          utf8_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_utf16_name_size(
	          table,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_utf16_name(
	          table,
	          utf16_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_utf8_template_name_size(
	          table,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_utf8_template_name(
	          table,
	          utf8_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_utf16_template_name_size(
	          table,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_utf16_template_name(
	          table,
	          utf16_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_number_of_columns(
	          table,
	          &number_of_columns,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_column(
	          table,
	          0,
	          &column,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_number_of_indexes(
	          table,
	          &number_of_indexes,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_table_get_index(
	          table,
	          0,
	          &index,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	( (libesedb_internal_table_t *) table )->table_definition = table_definition;

	/* Clean up
	 */
	result = libesedb_table_free(
	          &table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_definition_free(
	          &template_table_definition,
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
	if( record != NULL )
	{
		libesedb_record_free(
		 &record,
		 NULL );
	}
	if( index != NULL )
	{
		libesedb_index_free(
		 &index,
		 NULL );
	}
	if( column != NULL )
	{
		libesedb_column_free(
		 &column,
		 NULL );
	}
	if( table != NULL )
	{
		libesedb_table_free(
		 &table,
		 NULL );
	}
	if( template_column_def != NULL )
	{
		libesedb_catalog_definition_free(
		 &template_column_def,
		 NULL );
	}
	if( template_table_definition != NULL )
	{
		libesedb_table_definition_free(
		 &template_table_definition,
		 NULL );
	}
	if( template_catalog_def != NULL )
	{
		libesedb_catalog_definition_free(
		 &template_catalog_def,
		 NULL );
	}
	if( index_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &index_catalog_definition,
		 NULL );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	if( table_definition != NULL )
	{
		libesedb_table_definition_free(
		 &table_definition,
		 NULL );
	}
	if( table_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &table_catalog_definition,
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
	 "libesedb_table_initialize",
	 esedb_test_table_initialize );

#endif

	ESEDB_TEST_RUN(
	 "libesedb_table_free",
	 esedb_test_table_free );

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

	ESEDB_TEST_RUN(
	 "libesedb_table_getters",
	 esedb_test_table_getters );

#endif

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
