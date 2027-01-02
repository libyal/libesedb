/*
 * Windows search functions test program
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

#include "../esedbtools/windows_search.h"

/* Tests the windows_search_decode function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_windows_search_decode(
     void )
{
	uint8_t decoded_data[ 64 ];
	uint8_t encoded_data[ 64 ];
	uint8_t round_trip_data[ 64 ];

	libcerror_error_t *error = NULL;
	size_t data_size         = 0;
	int result               = 0;

	/* Test regular cases
	 * Decoding is an involution for a given data size:
	 * decoding the encoded data twice returns the original data
	 */
	for( data_size = 1;
	     data_size <= 64;
	     data_size++ )
	{
		if( memory_set(
		     encoded_data,
		     (int) ( data_size & 0xff ),
		     data_size ) == NULL )
		{
			goto on_error;
		}
		result = windows_search_decode(
		          decoded_data,
		          data_size,
		          encoded_data,
		          data_size,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ESEDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = windows_search_decode(
		          round_trip_data,
		          data_size,
		          decoded_data,
		          data_size,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ESEDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = memory_compare(
		          round_trip_data,
		          encoded_data,
		          data_size );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
	/* Test error cases
	 */
	result = windows_search_decode(
	          NULL,
	          16,
	          encoded_data,
	          16,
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

	result = windows_search_decode(
	          decoded_data,
	          16,
	          NULL,
	          16,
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

	result = windows_search_decode(
	          decoded_data,
	          (size_t) SSIZE_MAX + 1,
	          encoded_data,
	          (size_t) SSIZE_MAX + 1,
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

	result = windows_search_decode(
	          decoded_data,
	          4,
	          encoded_data,
	          16,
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

/* Tests the windows_search_export_compressed_string_value function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_windows_search_export_compressed_string_value(
     void )
{
	uint8_t decoded_value_data[ 16 ];
	uint8_t encoded_value_data[ 16 ];
	uint8_t file_data[ 16 ];

	FILE *record_file_stream        = NULL;
	libcerror_error_t *error        = NULL;
	void *memset_result             = NULL;
	size_t data_size                = 0;
	int result                      = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 3;
	int test_number                 = 0;
#endif

	/* Test error cases
	 */
	result = windows_search_export_compressed_string_value(
	          NULL,
	          16,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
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

	result = windows_search_export_compressed_string_value(
	          encoded_value_data,
	          0,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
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

	result = windows_search_export_compressed_string_value(
	          encoded_value_data,
	          (size_t) SSIZE_MAX + 1,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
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

	result = windows_search_export_compressed_string_value(
	          encoded_value_data,
	          16,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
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

	/* Test an uncompressed value (compression type 4 )
	 */
	if( memory_set(
	     decoded_value_data,
	     0,
	     sizeof( decoded_value_data ) ) == NULL )
	{
		goto on_error;
	}
	decoded_value_data[ 0 ] = 0x04;
	decoded_value_data[ 1 ] = 'H';
	decoded_value_data[ 2 ] = 'e';
	decoded_value_data[ 3 ] = 'l';
	decoded_value_data[ 4 ] = 'l';
	decoded_value_data[ 5 ] = 'o';

	/* Create the value data that decodes to the decoded value data
	 */
	result = windows_search_decode(
	          encoded_value_data,
	          6,
	          decoded_value_data,
	          6,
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
	result = windows_search_export_compressed_string_value(
	          encoded_value_data,
	          6,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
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
	             file_data,
	             1,
	             sizeof( file_data ),
	             record_file_stream );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 5 );

	result = memory_compare(
	          file_data,
	          &( decoded_value_data[ 1 ] ),
	          5 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	if( fclose( record_file_stream ) != 0 )
	{
		goto on_error;
	}
	record_file_stream = NULL;

	/* Test an 8-bit compressed UTF-16 value (compression type 1 )
	 */
	if( memory_set(
	     decoded_value_data,
	     0,
	     sizeof( decoded_value_data ) ) == NULL )
	{
		goto on_error;
	}
	decoded_value_data[ 0 ] = 0x01;
	decoded_value_data[ 1 ] = 'H';
	decoded_value_data[ 2 ] = 'e';
	decoded_value_data[ 3 ] = 'l';
	decoded_value_data[ 4 ] = 'l';
	decoded_value_data[ 5 ] = 'o';

	result = windows_search_decode(
	          encoded_value_data,
	          6,
	          decoded_value_data,
	          6,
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
	result = windows_search_export_compressed_string_value(
	          encoded_value_data,
	          6,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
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
	             file_data,
	             1,
	             sizeof( file_data ),
	             record_file_stream );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 5 );

	result = memory_compare(
	          file_data,
	          &( decoded_value_data[ 1 ] ),
	          5 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	if( fclose( record_file_stream ) != 0 )
	{
		goto on_error;
	}
	record_file_stream = NULL;

	/* Test a run-length compressed UTF-16 value (compression type 0 )
	 * The run-length compressed data consists of records with the format
	 * [ compression size byte ][ compression byte ][ compression size literal bytes ]
	 * Each literal byte is expanded into a 2-byte little-endian UTF-16 character
	 */
	if( memory_set(
	     decoded_value_data,
	     0,
	     sizeof( decoded_value_data ) ) == NULL )
	{
		goto on_error;
	}
	decoded_value_data[ 0 ] = 0x00;
	decoded_value_data[ 1 ] = 0x02;
	decoded_value_data[ 2 ] = 0x00;
	decoded_value_data[ 3 ] = 'H';
	decoded_value_data[ 4 ] = 'i';

	result = windows_search_decode(
	          encoded_value_data,
	          5,
	          decoded_value_data,
	          5,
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
	result = windows_search_export_compressed_string_value(
	          encoded_value_data,
	          5,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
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
	             file_data,
	             1,
	             sizeof( file_data ),
	             record_file_stream );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 2 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "file_data[ 0 ]",
	 (int) file_data[ 0 ],
	 (int) 'H' );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "file_data[ 1 ]",
	 (int) file_data[ 1 ],
	 (int) 'i' );

	if( fclose( record_file_stream ) != 0 )
	{
		goto on_error;
	}
	record_file_stream = NULL;

	/* Test an unsupporteded compression type
	 */
	if( memory_set(
	     decoded_value_data,
	     0,
	     sizeof( decoded_value_data ) ) == NULL )
	{
		goto on_error;
	}
	decoded_value_data[ 0 ] = 0x05;
	decoded_value_data[ 1 ] = 'H';
	decoded_value_data[ 2 ] = 'i';

	result = windows_search_decode(
	          encoded_value_data,
	          3,
	          decoded_value_data,
	          3,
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
	result = windows_search_export_compressed_string_value(
	          encoded_value_data,
	          3,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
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
	             file_data,
	             1,
	             sizeof( file_data ),
	             record_file_stream );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 0 );

	if( fclose( record_file_stream ) != 0 )
	{
		goto on_error;
	}
	record_file_stream = NULL;

	/* Test compression type 0x02 (byte-index LZXPRESS Huffman) error and fallback cases
	 */
	record_file_stream = tmpfile();

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "record_file_stream",
	 record_file_stream );

	/* Size < 3 error case
	 */
	decoded_value_data[ 0 ] = 0x02;
	decoded_value_data[ 1 ] = 0x00;

	result = windows_search_decode(
	          encoded_value_data,
	          2,
	          decoded_value_data,
	          2,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = windows_search_export_compressed_string_value(
	          encoded_value_data,
	          2,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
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

	/* Size >= 3 with invalid Huffman data (exercises decompression error handling)
	 */
	memset_result = memory_set(
	                 decoded_value_data,
	                 0,
	                 sizeof( decoded_value_data ) );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	decoded_value_data[ 0 ] = 0x02;
	decoded_value_data[ 1 ] = 0x04;
	decoded_value_data[ 2 ] = 0x00;

	result = windows_search_decode(
	          encoded_value_data,
	          16,
	          decoded_value_data,
	          16,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = windows_search_export_compressed_string_value(
	          encoded_value_data,
	          16,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Compression type 0 with invalid run-length compressed data (truncated)
	 */
	decoded_value_data[ 0 ] = 0x00;
	decoded_value_data[ 1 ] = 0x02;
	decoded_value_data[ 2 ] = 0x00;
	decoded_value_data[ 3 ] = 0x00;

	result = windows_search_decode(
	          encoded_value_data,
	          4,
	          decoded_value_data,
	          4,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = windows_search_export_compressed_string_value(
	          encoded_value_data,
	          4,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Compression type 0 with high surrogate at end of UTF-16 stream
	 */
	decoded_value_data[ 0 ] = 0x00;
	decoded_value_data[ 1 ] = 0x01;
	decoded_value_data[ 2 ] = 0x41;
	decoded_value_data[ 3 ] = 0x00;
	decoded_value_data[ 4 ] = 0x01;
	decoded_value_data[ 5 ] = 0x00;
	decoded_value_data[ 6 ] = 0xd8;

	result = windows_search_decode(
	          encoded_value_data,
	          7,
	          decoded_value_data,
	          7,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = windows_search_export_compressed_string_value(
	          encoded_value_data,
	          7,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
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
	/* Test windows_search_export_compressed_string_value with malloc failing
	 * on compression type 0x02, 0x00, and 0x01
	 */
	decoded_value_data[ 0 ] = 0x02;
	decoded_value_data[ 1 ] = 0x04;
	decoded_value_data[ 2 ] = 0x00;

	result = windows_search_decode(
	          encoded_value_data,
	          16,
	          decoded_value_data,
	          16,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = windows_search_export_compressed_string_value(
		          encoded_value_data,
		          16,
		          LIBESEDB_CODEPAGE_WINDOWS_1252,
		          record_file_stream,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;
		}
		else if( result == -1 )
		{
			ESEDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	decoded_value_data[ 0 ] = 0x00;
	decoded_value_data[ 1 ] = 0x01;
	decoded_value_data[ 2 ] = 0x41;
	decoded_value_data[ 3 ] = 0x00;

	result = windows_search_decode(
	          encoded_value_data,
	          4,
	          decoded_value_data,
	          4,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = windows_search_export_compressed_string_value(
		          encoded_value_data,
		          4,
		          LIBESEDB_CODEPAGE_WINDOWS_1252,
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
	decoded_value_data[ 0 ] = 0x01;
	decoded_value_data[ 1 ] = 'A';
	decoded_value_data[ 2 ] = 'B';

	result = windows_search_decode(
	          encoded_value_data,
	          3,
	          decoded_value_data,
	          3,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = windows_search_export_compressed_string_value(
		          encoded_value_data,
		          3,
		          LIBESEDB_CODEPAGE_WINDOWS_1252,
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

	if( fclose( record_file_stream ) != 0 )
	{
		goto on_error;
	}
	record_file_stream = NULL;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( record_file_stream != NULL )
	{
		fclose(
		 record_file_stream );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

/* Tests the windows search record export functions
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_windows_search_export_record_functions(
     void )
{
	static const char *compressed_string_names[ 56 ] = {
		"System_Kind",
		"System_Title",
		"System_Author",
		"System_Comment",
		"System_ItemUrl",
		"System_Subject",
		"System_FileName",
		"System_Identity",
		"System_ItemName",
		"System_ItemType",
		"System_KindText",
		"System_MIMEType",
		"System_Copyright",
		"System_FileOwner",
		"System_Media_MCDI",
		"System_RatingText",
		"System_ItemAuthors",
		"System_Music_Genre",
		"System_ParsingName",
		"System_ComputerName",
		"System_ItemTypeText",
		"System_Music_Artist",
		"System_Search_Store",
		"System_FileExtension",
		"System_Message_Store",
		"System_FlagStatusText",
		"System_ImportanceText",
		"System_ItemNamePrefix",
		"System_Media_SubTitle",
		"System_Message_ToName",
		"System_Music_Composer",
		"System_ItemNameDisplay",
		"System_ItemPathDisplay",
		"System_Media_ContentID",
		"System_Media_Publisher",
		"System_Music_PartOfSet",
		"System_Image_Dimensions",
		"System_ItemParticipants",
		"System_Message_FromName",
		"System_Music_AlbumTitle",
		"System_Calendar_Location",
		"System_Message_CcAddress",
		"System_Message_ToAddress",
		"System_Music_AlbumArtist",
		"System_Media_CollectionID",
		"System_Media_DateReleased",
		"System_Message_SenderName",
		"System_Search_AutoSummary",
		"System_Message_FromAddress",
		"System_Media_ClassPrimaryID",
		"System_Message_MessageClass",
		"System_ItemFolderNameDisplay",
		"System_ItemFolderPathDisplay",
		"System_ItemPathDisplayNarrow",
		"System_Message_SenderAddress",
		"System_Link_TargetParsingPath" };
	static const char *compressed_string_names2[ 7 ] = {
		"System_Media_ClassSecondaryID",
		"System_Message_ConversationID",
		"System_RecordedTV_EpisodeName",
		"System_Calendar_ShowTimeAsText",
		"System_Media_CollectionGroupID",
		"System_ItemFolderPathDisplayNarrow",
		"System_RecordedTV_ProgramDescription" };
	static const char *filetime_names[ 14 ] = {
		"System_DueDate",
		"System_EndDate",
		"System_ItemDate",
		"System_DateCreated",
		"System_DateAccessed",
		"System_DateAcquired",
		"System_DateImported",
		"System_DateModified",
		"System_Photo_DateTaken",
		"System_Message_DateSent",
		"System_Media_DateEncoded",
		"System_Search_GatherTime",
		"System_Document_DateSaved",
		"System_Document_DateCreated" };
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
	int name_index                                = 0;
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
	result = windows_search_export_record_value_32bit(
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

	result = windows_search_export_record_value_64bit(
	          NULL,
	          0,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          (uint8_t) 0,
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

	result = windows_search_export_record_value_filetime(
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

	result = windows_search_export_record_value_compressed_string(
	          NULL,
	          0,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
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

	result = windows_search_export_record_value_utf16_string(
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

	result = windows_search_export_record_systemindex_0a(
	          NULL,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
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

	result = windows_search_export_record_systemindex_gthr(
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
	/* Test windows_search_export_record_value_32bit with a binary data value
	 */
	result = windows_search_export_record_value_32bit(
	          record,
	          14,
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

	/* Test windows_search_export_record_value_32bit error cases
	 */
	result = windows_search_export_record_value_32bit(
	          record,
	          14,
	          (uint8_t) 3,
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

	result = windows_search_export_record_value_32bit(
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

	result = windows_search_export_record_value_32bit(
	          record,
	          100,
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

	/* Test windows_search_export_record_value_32bit with big-endian byte order
	 */
	result = windows_search_export_record_value_32bit(
	          record,
	          14,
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

	/* Test windows_search_export_record_value_64bit
	 */
	result = windows_search_export_record_value_64bit(
	          record,
	          14,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          (uint8_t) 99,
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

	result = windows_search_export_record_value_64bit(
	          record,
	          14,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          (uint8_t) 0,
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

	result = windows_search_export_record_value_64bit(
	          record,
	          14,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          (uint8_t) 0,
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

	result = windows_search_export_record_value_64bit(
	          record,
	          17,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          (uint8_t) 0,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test 64-bit, 32-bit wrong size, and filetime with col 8 as 8-byte BINARY_DATA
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

	result = windows_search_export_record_value_32bit(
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

	result = windows_search_export_record_value_64bit(
	          record,
	          8,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          (uint8_t) 0,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = windows_search_export_record_value_64bit(
	          record,
	          8,
	          _BYTE_STREAM_ENDIAN_BIG,
	          (uint8_t) 1,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = windows_search_export_record_value_filetime(
	          record,
	          8,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = windows_search_export_record_value_filetime(
	          record,
	          8,
	          _BYTE_STREAM_ENDIAN_BIG,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_ESEDB_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = windows_search_export_record_value_filetime(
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

	/* Test windows_search_export_record_value_filetime error cases
	 */
	result = windows_search_export_record_value_filetime(
	          record,
	          0,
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

	result = windows_search_export_record_value_filetime(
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

	/* Test windows_search_export_record_value_compressed_string
	 */
	result = windows_search_export_record_value_compressed_string(
	          record,
	          14,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test long value branch of windows_search_export_record_value_compressed_string (col 17)
	 */
	result = windows_search_export_record_value_compressed_string(
	          record,
	          17,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test multi-value branch of windows_search_export_record_value_compressed_string (col 18 as BINARY_DATA)
	 */
	result = libesedb_table_definition_get_column_catalog_definition_by_index(
	          table_definition,
	          18,
	          &column_def,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	column_def->column_type = LIBESEDB_COLUMN_TYPE_BINARY_DATA;

	result = windows_search_export_record_value_compressed_string(
	          record,
	          18,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
	          record_file_stream,
	          NULL,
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

		result = windows_search_export_record_value_compressed_string(
		          record,
		          18,
		          LIBESEDB_CODEPAGE_WINDOWS_1252,
		          record_file_stream,
		          NULL,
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

	result = windows_search_export_record_value_compressed_string(
	          record,
	          8,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
	          record_file_stream,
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

	/* Test windows_search_export_record_value_utf16_string
	 */
	result = windows_search_export_record_value_utf16_string(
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

	/* Test inline UTF-16 binary value (col 13 as BINARY_DATA)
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

	result = windows_search_export_record_value_utf16_string(
	          record,
	          13,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = windows_search_export_record_value_utf16_string(
	          record,
	          13,
	          _BYTE_STREAM_ENDIAN_BIG,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_ESEDB_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = windows_search_export_record_value_utf16_string(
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

	result = windows_search_export_record_value_utf16_string(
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

	/* Test the systemindex export functions with a record that contains
	 * values with unsupporteded column names
	 */
	result = windows_search_export_record_systemindex_0a(
	          record,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
	          record_file_stream,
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

	result = windows_search_export_record_systemindex_gthr(
	          record,
	          record_file_stream,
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

	/* Test windows_search_export_record_systemindex_0a and systemindex_gthr with known column names
	 */
	result = esedb_test_record_set_default_column_names(
	          table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

	for( name_index = 0;
	     name_index < 14;
	     name_index++ )
	{
		result = esedb_test_record_set_column_name(
		          table_definition,
		          8,
		          filetime_names[ name_index ],
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = windows_search_export_record_systemindex_0a(
		          record,
		          LIBESEDB_CODEPAGE_WINDOWS_1252,
		          record_file_stream,
		          NULL,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	for( name_index = 0;
	     name_index < 56;
	     name_index++ )
	{
		result = esedb_test_record_set_column_name(
		          table_definition,
		          14,
		          compressed_string_names[ name_index ],
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = windows_search_export_record_systemindex_0a(
		          record,
		          LIBESEDB_CODEPAGE_WINDOWS_1252,
		          record_file_stream,
		          NULL,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	for( name_index = 0;
	     name_index < 7;
	     name_index++ )
	{
		result = esedb_test_record_set_column_name(
		          table_definition,
		          14,
		          compressed_string_names2[ name_index ],
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = windows_search_export_record_systemindex_0a(
		          record,
		          LIBESEDB_CODEPAGE_WINDOWS_1252,
		          record_file_stream,
		          NULL,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Also test 64-bit, 32-bit, and remaining filetime/compressed string columns in SystemIndex_0A
	 */
	result = esedb_test_record_set_column_name(
	          table_definition,
	          8,
	          "System_Message_DateReceived",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_record_set_column_name(
	          table_definition,
	          14,
	          "__SDID",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = windows_search_export_record_systemindex_0a(
	          record,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_record_set_column_name(
	          table_definition,
	          8,
	          "System_RecordedTV_RecordingTime",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = windows_search_export_record_systemindex_0a(
	          record,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_record_set_column_name(
	          table_definition,
	          8,
	          "System_ThumbnailCacheId",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = windows_search_export_record_systemindex_0a(
	          record,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_record_set_column_name(
	          table_definition,
	          8,
	          "System_Size",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = windows_search_export_record_systemindex_0a(
	          record,
	          LIBESEDB_CODEPAGE_WINDOWS_1252,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test SystemIndex_Gthr with FileName1, FileName2, and LastModified
	 */
	result = esedb_test_record_set_column_name(
	          table_definition,
	          8,
	          "LastModified",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

	result = esedb_test_record_set_column_name(
	          table_definition,
	          13,
	          "FileName1",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = windows_search_export_record_systemindex_gthr(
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
	          13,
	          "FileName2",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = windows_search_export_record_systemindex_gthr(
	          record,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	column_def->column_type = LIBESEDB_COLUMN_TYPE_TEXT;

	result = libesedb_table_definition_get_column_catalog_definition_by_index(
	          table_definition,
	          8,
	          &column_def,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	column_def->column_type = LIBESEDB_COLUMN_TYPE_DATE_TIME;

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

	ESEDB_TEST_RUN(
	 "windows_search_decode",
	 esedb_test_tools_windows_search_decode );

	ESEDB_TEST_RUN(
	 "windows_search_export_compressed_string_value",
	 esedb_test_tools_windows_search_export_compressed_string_value );

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

	ESEDB_TEST_RUN(
	 "windows_search_export_record_functions",
	 esedb_test_tools_windows_search_export_record_functions );

#endif

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
