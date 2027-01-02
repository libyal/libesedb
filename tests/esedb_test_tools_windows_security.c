/*
 * Windows security functions test program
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
#include <types.h>

#if defined( __clang_analyzer__ )
#include <errno.h>
#endif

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
#include "esedb_test_record_image.h"
#include "esedb_test_unused.h"

#include "../libesedb/libesedb_catalog_definition.h"
#include "../libesedb/libesedb_data_definition.h"
#include "../libesedb/libesedb_definitions.h"
#include "../libesedb/libesedb_io_handle.h"
#include "../libesedb/libesedb_page_tree.h"
#include "../libesedb/libesedb_record.h"
#include "../libesedb/libesedb_table_definition.h"

#include "../esedbtools/windows_security.h"

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

/* Tests the windows security record export functions
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_windows_security_export_record_functions(
     void )
{
	uint8_t image_data[ 16384 ];
	uint8_t record_value_data[ 64 ];

	FILE *record_file_stream                      = NULL;
	libbfio_handle_t *file_io_handle              = NULL;
	libcerror_error_t *error                      = NULL;
	libesedb_catalog_definition_t *column_def     = NULL;
	libesedb_data_definition_t *data_definition   = NULL;
	libesedb_io_handle_t *io_handle               = NULL;
	libesedb_page_tree_t *long_values_page_tree   = NULL;
	libesedb_page_tree_t *table_page_tree         = NULL;
	libesedb_record_t *record                     = NULL;
	libesedb_table_definition_t *table_definition = NULL;
	libfcache_cache_t *pages_cache                = NULL;
	libfdata_vector_t *pages_vector               = NULL;
	size_t data_size                              = 0;
	size_t value_data_size                        = 0;
	int number_of_values                          = 0;
	int result                                    = 0;
	int segment_index                             = 0;
	int value_entry                               = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests               = 2;
	int test_number                               = 0;
#endif

	/* Test error cases with an invalid record
	 */
	result = windows_security_export_record_value_filetime(
	          NULL,
	          0,
	          _BYTE_STREAM_ENDIAN_LITTLE,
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

	result = windows_security_export_record_value_utf16_string(
	          NULL,
	          0,
	          _BYTE_STREAM_ENDIAN_LITTLE,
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

	result = windows_security_export_record_smtblversion(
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

	result = windows_security_export_record_smtblsection(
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

	/* Build a synthetic record and test the record export functions
	 */
	if( esedb_test_record_build_image(
	     image_data ) == 0 )
	{
		goto on_error;
	}
	result = libesedb_io_handle_initialize(
	          &io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->format_version  = 0x00000620;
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

	result = esedb_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          16384,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfcache_cache_initialize(
	          &pages_cache,
	          4,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_record_build_table_definition(
	          &table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_page_tree_initialize(
	          &table_page_tree,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          2,
	          1,
	          table_definition,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_page_tree_initialize(
	          &long_values_page_tree,
	          io_handle,
	          pages_vector,
	          pages_cache,
	          4,
	          2,
	          table_definition,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_page_tree_get_leaf_value_by_index(
	          table_page_tree,
	          file_io_handle,
	          0,
	          &data_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_record_initialize(
	          &record,
	          file_io_handle,
	          io_handle,
	          table_definition,
	          NULL,
	          pages_vector,
	          pages_cache,
	          pages_vector,
	          pages_cache,
	          data_definition,
	          long_values_page_tree,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	record_file_stream = tmpfile();

	if( record_file_stream == NULL )
	{
		goto on_error;
	}
	/* Test windows_security_export_record_value_filetime with a binary data value
	 */
	result = windows_security_export_record_value_filetime(
	          record,
	          14,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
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

	/* Test windows_security_export_record_value_filetime error cases
	 */
	result = windows_security_export_record_value_filetime(
	          record,
	          8,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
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

	result = windows_security_export_record_value_filetime(
	          record,
	          14,
	          _BYTE_STREAM_ENDIAN_LITTLE,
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

	/* Test windows_security_export_record_value_utf16_string
	 */
	result = windows_security_export_record_value_utf16_string(
	          record,
	          17,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( fflush( record_file_stream ) != 0 )
	{
		goto on_error;
	}
	rewind( record_file_stream );

#if defined( __clang_analyzer__ )
	(void) errno;
	errno = 0;
#endif
	data_size = fread(
	             record_value_data,
	             1,
	             sizeof( record_value_data ),
	             record_file_stream );

	ESEDB_TEST_ASSERT_NOT_EQUAL_INT(
	 "data_size",
	 (int) data_size,
	 0 );

	result = windows_security_export_record_value_utf16_string(
	          record,
	          8,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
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

	result = windows_security_export_record_value_utf16_string(
	          record,
	          14,
	          _BYTE_STREAM_ENDIAN_LITTLE,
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

	/* Test windows_security_export_record_value_filetime with a valid 8-byte binary value
	 */
	result = libesedb_table_definition_get_column_catalog_definition_by_index(
	          table_definition,
	          8,
	          &column_def,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	column_def->column_type = LIBESEDB_COLUMN_TYPE_BINARY_DATA;

	result = windows_security_export_record_value_filetime(
	          record,
	          8,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = windows_security_export_record_value_filetime(
	          record,
	          8,
	          _BYTE_STREAM_ENDIAN_BIG,
	          record_file_stream,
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
		esedb_test_malloc_attempts_before_fail = test_number;

		result = windows_security_export_record_value_filetime(
		          record,
		          8,
		          _BYTE_STREAM_ENDIAN_LITTLE,
		          record_file_stream,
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

	column_def->column_type = LIBESEDB_COLUMN_TYPE_DATE_TIME;

	/* Test windows_security_export_record_value_utf16_string with a valid inline binary value
	 */
	result = libesedb_table_definition_get_column_catalog_definition_by_index(
	          table_definition,
	          13,
	          &column_def,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	column_def->column_type = LIBESEDB_COLUMN_TYPE_BINARY_DATA;

	result = windows_security_export_record_value_utf16_string(
	          record,
	          13,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = windows_security_export_record_value_utf16_string(
	          record,
	          13,
	          _BYTE_STREAM_ENDIAN_BIG,
	          record_file_stream,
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
		esedb_test_malloc_attempts_before_fail = test_number;

		result = windows_security_export_record_value_utf16_string(
		          record,
		          13,
		          _BYTE_STREAM_ENDIAN_LITTLE,
		          record_file_stream,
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

	column_def->column_type = LIBESEDB_COLUMN_TYPE_TEXT;

	/* Test windows_security_export_record_value_filetime with empty binary value (col 15)
	 */
	result = windows_security_export_record_value_filetime(
	          record,
	          15,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test windows_security_export_record_smtblversion and smtblsection
	 */
	result = esedb_test_record_set_default_column_names(
	          table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_record_set_column_name(
	          table_definition,
	          15,
	          "ConfigTimeStamp",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_record_set_column_name(
	          table_definition,
	          17,
	          "ProfileDescription",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = windows_security_export_record_smtblversion(
	          record,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_record_set_column_name(
	          table_definition,
	          15,
	          "AnalyzeTimeStamp",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = windows_security_export_record_smtblversion(
	          record,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_record_set_column_name(
	          table_definition,
	          17,
	          "Name",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = windows_security_export_record_smtblsection(
	          record,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = windows_security_export_record_smtblversion(
	          record,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = windows_security_export_record_smtblsection(
	          record,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test the number of values in the record
	 */
	result = libesedb_record_get_number_of_values(
	          record,
	          &number_of_values,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_values",
	 number_of_values,
	 20 );

	for( value_entry = 0;
	     value_entry < number_of_values;
	     value_entry++ )
	{
		result = libesedb_record_get_value_data_size(
		          record,
		          value_entry,
		          &value_data_size,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ESEDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( fclose( record_file_stream ) != 0 )
	{
		goto on_error;
	}
	record_file_stream = NULL;

	if( libesedb_record_free(
	     &record,
	     &error ) != 1 )
	{
		goto on_error;
	}
	record = NULL;

	if( libesedb_page_tree_free(
	     &long_values_page_tree,
	     &error ) != 1 )
	{
		goto on_error;
	}
	long_values_page_tree = NULL;

	if( libesedb_page_tree_free(
	     &table_page_tree,
	     &error ) != 1 )
	{
		goto on_error;
	}
	table_page_tree = NULL;

	if( libesedb_table_definition_free(
	     &table_definition,
	     &error ) != 1 )
	{
		goto on_error;
	}
	table_definition = NULL;

	if( libfcache_cache_free(
	     &pages_cache,
	     &error ) != 1 )
	{
		goto on_error;
	}
	pages_cache = NULL;

	if( libfdata_vector_free(
	     &pages_vector,
	     &error ) != 1 )
	{
		goto on_error;
	}
	pages_vector = NULL;

	if( esedb_test_close_file_io_handle(
	     &file_io_handle,
	     &error ) != 0 )
	{
		goto on_error;
	}

	if( libesedb_io_handle_free(
	     &io_handle,
	     &error ) != 1 )
	{
		goto on_error;
	}
	io_handle = NULL;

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
	else if( data_definition != NULL )
	{
		libesedb_data_definition_free(
		 &data_definition,
		 NULL );
	}
	if( long_values_page_tree != NULL )
	{
		libesedb_page_tree_free(
		 &long_values_page_tree,
		 NULL );
	}
	if( table_page_tree != NULL )
	{
		libesedb_page_tree_free(
		 &table_page_tree,
		 NULL );
	}
	if( table_definition != NULL )
	{
		libesedb_table_definition_free(
		 &table_definition,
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
	if( record_file_stream != NULL )
	{
		fclose(
		 record_file_stream );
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
	 "windows_security_export_record_functions",
	 esedb_test_tools_windows_security_export_record_functions );

#endif

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
