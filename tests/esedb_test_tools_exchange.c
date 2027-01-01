/*
 * Tools exchange type test program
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
#include <system_string.h>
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
#include "esedb_test_record_image.h"
#include "esedb_test_unused.h"

#include "../libesedb/libesedb_catalog_definition.h"
#include "../libesedb/libesedb_data_definition.h"
#include "../libesedb/libesedb_definitions.h"
#include "../libesedb/libesedb_io_handle.h"
#include "../libesedb/libesedb_page_tree.h"
#include "../libesedb/libesedb_record.h"
#include "../libesedb/libesedb_table_definition.h"

#include "../esedbtools/exchange.h"

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

/* Tests the exchange record export functions
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_exchange_export_record_functions(
     void )
{
	uint8_t image_data[ 16384 ];
	uint8_t valid_sid_data[ 16 ] = {
		0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05,
		0x20, 0x00, 0x00, 0x00, 0x20, 0x02, 0x00, 0x00 };
	const char *folders_binary_names[ 12 ] = {
		"L001", "S001", "Ne58", "Ne59", "N3616", "N36d0",
		"N36d1", "N36d2", "N36d3", "N36d4", "N36d5", "N36d7" };
	const char *folders_extra_names[ 2 ] = {
		"N36dc", "N3880" };
	const char *global_binary_names[ 4 ] = {
		"L001", "S001", "Ne58", "N3616" };
	const char *mailbox_binary_names[ 5 ] = {
		"L001", "S001", "Ne58", "N3616", "N3880" };
	const char *msg_binary_names[ 4 ] = {
		"L001", "S001", "Ne58", "N3616" };
	const char *per_user_names[ 2 ] = {
		"N676c", "N67d0" };

	FILE *record_file_stream                         = NULL;
	libbfio_handle_t *file_io_handle                 = NULL;
	libcerror_error_t *error                         = NULL;
	libesedb_catalog_definition_t *col11_def         = NULL;
	libesedb_catalog_definition_t *col18_def         = NULL;
	libesedb_data_definition_t *data_definition      = NULL;
	libesedb_io_handle_t *io_handle                  = NULL;
	libesedb_page_tree_t *long_values_page_tree      = NULL;
	libesedb_page_tree_t *table_page_tree            = NULL;
	libesedb_record_t *record                        = NULL;
	libesedb_table_definition_t *table_definition    = NULL;
	libfcache_cache_t *pages_cache                   = NULL;
	libfdata_vector_t *pages_vector                  = NULL;
	int name_index                                   = 0;
	int result                                       = 0;
	int segment_index                                = 0;

	/* Test error cases with an invalid record
	 */
	result = exchange_export_record_binary_data(
	          NULL,
	          0,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_32bit(
	          NULL,
	          0,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_64bit(
	          NULL,
	          0,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_filetime(
	          NULL,
	          0,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_guid(
	          NULL,
	          0,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_mapi_entryid(
	          NULL,
	          0,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_mapi_multi_value(
	          NULL,
	          0,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_sid(
	          NULL,
	          0,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_string(
	          NULL,
	          0,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_folders(
	          NULL,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_global(
	          NULL,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_mailbox(
	          NULL,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_msg(
	          NULL,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_per_user_read(
	          NULL,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Build synthetic record and patch col 11 (16-byte GUID at offset 8192+40+16+6+4+50=8308)
	 * with a valid 16-byte SID (S-1-5-32-544) which is also a valid 16-byte GUID
	 */
	if( esedb_test_record_build_image(
	     image_data ) == 0 )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( image_data[ 8192 + 40 + 16 + 6 + 4 + 50 ] ),
	     valid_sid_data,
	     16 ) == NULL )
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

	result = esedb_test_record_build_table_definition(
	          &table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_record_set_default_column_names(
	          table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

	record_file_stream = tmpfile();

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "record_file_stream",
	 record_file_stream );

	/* Temporarily treat 16-byte col 11 and multi-value col 18 as BINARY_DATA
	 */
	result = libesedb_table_definition_get_column_catalog_definition_by_index(
	          table_definition,
	          11,
	          &col11_def,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	col11_def->column_type = LIBESEDB_COLUMN_TYPE_BINARY_DATA;

	result = libesedb_table_definition_get_column_catalog_definition_by_index(
	          table_definition,
	          18,
	          &col18_def,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	col18_def->column_type = LIBESEDB_COLUMN_TYPE_BINARY_DATA;

	/* Test exchange_export_record_binary_data
	 */
	result = exchange_export_record_binary_data(
	          record,
	          14,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_binary_data(
	          record,
	          15,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_binary_data(
	          record,
	          0,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_binary_data(
	          record,
	          14,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test exchange_export_record_value_32bit (LE, BE, empty, long value fallback, errors)
	 */
	result = exchange_export_record_value_32bit(
	          record,
	          14,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_32bit(
	          record,
	          14,
	          _BYTE_STREAM_ENDIAN_BIG,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_32bit(
	          record,
	          15,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_32bit(
	          record,
	          18,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_32bit(
	          record,
	          14,
	          (uint8_t) 'X',
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_32bit(
	          record,
	          0,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_32bit(
	          record,
	          14,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test exchange_export_record_value_64bit (LE, BE, empty, long value fallback, errors)
	 */
	result = exchange_export_record_value_64bit(
	          record,
	          7,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_64bit(
	          record,
	          7,
	          _BYTE_STREAM_ENDIAN_BIG,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_64bit(
	          record,
	          15,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_64bit(
	          record,
	          18,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_64bit(
	          record,
	          14,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_64bit(
	          record,
	          7,
	          (uint8_t) 'X',
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_64bit(
	          record,
	          0,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_64bit(
	          record,
	          7,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test exchange_export_record_value_filetime (LE, BE, empty, long value fallback, errors)
	 */
	result = exchange_export_record_value_filetime(
	          record,
	          7,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_filetime(
	          record,
	          7,
	          _BYTE_STREAM_ENDIAN_BIG,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_filetime(
	          record,
	          15,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_filetime(
	          record,
	          18,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_filetime(
	          record,
	          14,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_filetime(
	          record,
	          0,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_filetime(
	          record,
	          7,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test exchange_export_record_value_mapi_entryid
	 */
	result = exchange_export_record_value_mapi_entryid(
	          record,
	          14,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_mapi_entryid(
	          record,
	          15,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_mapi_entryid(
	          record,
	          17,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_mapi_entryid(
	          record,
	          0,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_mapi_entryid(
	          record,
	          14,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test exchange_export_record_value_string
	 */
	result = exchange_export_record_value_string(
	          record,
	          14,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_string(
	          record,
	          15,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_string(
	          record,
	          0,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_string(
	          record,
	          14,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test exchange_export_record_value_guid and exchange_export_record_value_sid
	 */
	result = exchange_export_record_value_guid(
	          record,
	          11,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_guid(
	          record,
	          11,
	          _BYTE_STREAM_ENDIAN_BIG,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_guid(
	          record,
	          15,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_guid(
	          record,
	          18,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_guid(
	          record,
	          14,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_guid(
	          record,
	          0,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_guid(
	          record,
	          11,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_sid(
	          record,
	          11,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_sid(
	          record,
	          15,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_sid(
	          record,
	          18,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_sid(
	          record,
	          14,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_sid(
	          record,
	          0,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_sid(
	          record,
	          11,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test exchange_export_record_value_mapi_multi_value (non-multi-value fallback + real multi-value)
	 */
	result = exchange_export_record_value_mapi_multi_value(
	          record,
	          14,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_value_mapi_multi_value(
	          record,
	          0,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_mapi_multi_value(
	          record,
	          14,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = exchange_export_record_value_mapi_multi_value(
	          record,
	          18,
	          record_file_stream,
	          &error );

	col18_def->column_type = LIBESEDB_COLUMN_TYPE_TEXT;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test exchange_export_record_folders across column name dispatches
	 */
	result = esedb_test_record_set_column_name(
	          table_definition,
	          7,
	          "T001",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( name_index = 0;
	     name_index < 12;
	     name_index++ )
	{
		result = esedb_test_record_set_column_name(
		          table_definition,
		          11,
		          folders_binary_names[ name_index ],
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = exchange_export_record_folders(
		          record,
		          record_file_stream,
		          NULL,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = esedb_test_record_set_column_name(
	          table_definition,
	          7,
	          "Q001",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( name_index = 0;
	     name_index < 2;
	     name_index++ )
	{
		result = esedb_test_record_set_column_name(
		          table_definition,
		          11,
		          folders_extra_names[ name_index ],
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = exchange_export_record_folders(
		          record,
		          record_file_stream,
		          NULL,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Also exercise T* and Q* binary paths using col 15 (empty)
	 */
	result = esedb_test_record_set_column_name(
	          table_definition,
	          15,
	          "T002",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_folders(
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
	          "Q002",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_folders(
	          record,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test exchange_export_record_global
	 */
	for( name_index = 0;
	     name_index < 4;
	     name_index++ )
	{
		result = esedb_test_record_set_column_name(
		          table_definition,
		          11,
		          global_binary_names[ name_index ],
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = exchange_export_record_global(
		          record,
		          record_file_stream,
		          NULL,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test exchange_export_record_mailbox
	 */
	for( name_index = 0;
	     name_index < 5;
	     name_index++ )
	{
		result = esedb_test_record_set_column_name(
		          table_definition,
		          11,
		          mailbox_binary_names[ name_index ],
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = exchange_export_record_mailbox(
		          record,
		          record_file_stream,
		          NULL,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test exchange_export_record_msg
	 */
	for( name_index = 0;
	     name_index < 4;
	     name_index++ )
	{
		result = esedb_test_record_set_column_name(
		          table_definition,
		          11,
		          msg_binary_names[ name_index ],
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = exchange_export_record_msg(
		          record,
		          record_file_stream,
		          NULL,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test exchange_export_record_per_user_read
	 */
	for( name_index = 0;
	     name_index < 2;
	     name_index++ )
	{
		result = esedb_test_record_set_column_name(
		          table_definition,
		          11,
		          per_user_names[ name_index ],
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = exchange_export_record_per_user_read(
		          record,
		          record_file_stream,
		          NULL,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	col11_def->column_type = LIBESEDB_COLUMN_TYPE_GUID;

	/* Clean up
	 */
	if( fclose(
	     record_file_stream ) != 0 )
	{
		goto on_error;
	}
	record_file_stream = NULL;

	result = libesedb_record_free(
	          &record,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_free(
	          &long_values_page_tree,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_free(
	          &table_page_tree,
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
	if( record_file_stream != NULL )
	{
		fclose(
		 record_file_stream );
	}
	if( record != NULL )
	{
		libesedb_record_free(
		 &record,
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
	return( 0 );
}

/* Tests the exchange record export error functions
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_exchange_export_record_error_functions(
     void )
{
	uint8_t image_data[ 16384 ];
	char long_column_name[ 300 ];

	FILE *record_file_stream                         = NULL;
	libbfio_handle_t *file_io_handle                 = NULL;
	libcerror_error_t *error                         = NULL;
	libesedb_catalog_definition_t *col18_def         = NULL;
	libesedb_data_definition_t *data_definition      = NULL;
	libesedb_io_handle_t *io_handle                  = NULL;
	libesedb_page_tree_t *long_values_page_tree      = NULL;
	libesedb_page_tree_t *table_page_tree            = NULL;
	libesedb_record_t *record                        = NULL;
	libesedb_table_definition_t *table_definition    = NULL;
	libfcache_cache_t *pages_cache                   = NULL;
	libfdata_vector_t *pages_vector                  = NULL;
	void *memset_result                              = NULL;
	int result                                       = 0;
	int segment_index                                = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests                  = 1;
	int test_number                                  = 0;
#endif

	/* Build synthetic record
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

	result = esedb_test_record_build_table_definition(
	          &table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_record_set_default_column_names(
	          table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

	record_file_stream = tmpfile();

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "record_file_stream",
	 record_file_stream );

	/* Temporarily treat multi-value col 18 as BINARY_DATA
	 */
	result = libesedb_table_definition_get_column_catalog_definition_by_index(
	          table_definition,
	          18,
	          &col18_def,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	col18_def->column_type = LIBESEDB_COLUMN_TYPE_BINARY_DATA;

	/* Test error cases with an invalid record file stream
	 */
	result = exchange_export_record_folders(
	          record,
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

	result = exchange_export_record_global(
	          record,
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

	result = exchange_export_record_mailbox(
	          record,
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

	result = exchange_export_record_msg(
	          record,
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

	result = exchange_export_record_per_user_read(
	          record,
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

	/* Test error cases with a column name that exceeds the maximum
	 */
	memset_result = memory_set(
	                 long_column_name,
	                 'x',
	                 sizeof( long_column_name ) - 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	long_column_name[ sizeof( long_column_name ) - 1 ] = 0;

	result = esedb_test_record_set_column_name(
	          table_definition,
	          11,
	          long_column_name,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_folders(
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

	result = exchange_export_record_global(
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

	result = exchange_export_record_mailbox(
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

	result = exchange_export_record_msg(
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

	result = exchange_export_record_per_user_read(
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

#if defined( HAVE_ESEDB_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test exchange_export_record_binary_data with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = exchange_export_record_binary_data(
		          record,
		          14,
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
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test exchange_export_record_value_32bit with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = exchange_export_record_value_32bit(
		          record,
		          14,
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
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test exchange_export_record_value_64bit with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = exchange_export_record_value_64bit(
		          record,
		          14,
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
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test exchange_export_record_value_filetime with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = exchange_export_record_value_filetime(
		          record,
		          14,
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
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test exchange_export_record_value_guid with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = exchange_export_record_value_guid(
		          record,
		          14,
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
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test exchange_export_record_value_mapi_entryid with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = exchange_export_record_value_mapi_entryid(
		          record,
		          14,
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
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test exchange_export_record_value_mapi_multi_value with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = exchange_export_record_value_mapi_multi_value(
		          record,
		          18,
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
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test exchange_export_record_value_sid with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = exchange_export_record_value_sid(
		          record,
		          14,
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
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test exchange_export_record_value_string with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = exchange_export_record_value_string(
		          record,
		          14,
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

	/* Clean up
	 */
	if( fclose(
	     record_file_stream ) != 0 )
	{
		goto on_error;
	}
	record_file_stream = NULL;

	result = libesedb_record_free(
	          &record,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_free(
	          &long_values_page_tree,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_free(
	          &table_page_tree,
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
	if( record_file_stream != NULL )
	{
		fclose(
		 record_file_stream );
	}
	if( record != NULL )
	{
		libesedb_record_free(
		 &record,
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
	return( 0 );
}

/* Tests the exchange record export dispatch functions
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_exchange_export_record_dispatch_functions(
     void )
{
	uint8_t image_data[ 16384 ];
	uint8_t valid_sid_data[ 16 ] = {
		0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05,
		0x20, 0x00, 0x00, 0x00, 0x20, 0x02, 0x00, 0x00 };
	const char *folders_names[ 12 ] = {
		"Ne58x", "Ne59x", "N3616x", "N36d0x", "N36d1x", "N36d2x",
		"N36d3x", "N36d4x", "N36d5x", "N36d7x", "N36dcx", "N3880x" };
	const char *global_names[ 5 ] = {
		"N6762x", "N6768x", "N676ax", "N677fx", "MN667fx" };
	const char *mailbox_names[ 3 ] = {
		"N66a0x", "N676ax", "N676cx" };
	const char *msg_names[ 2 ] = {
		"N300bx", "N6720x" };
	const char *per_user_names[ 2 ] = {
		"N676cx", "N67d0x" };

	FILE *record_file_stream                         = NULL;
	libbfio_handle_t *file_io_handle                 = NULL;
	libcerror_error_t *error                         = NULL;
	libesedb_catalog_definition_t *col11_def         = NULL;
	libesedb_data_definition_t *data_definition      = NULL;
	libesedb_io_handle_t *io_handle                  = NULL;
	libesedb_page_tree_t *long_values_page_tree      = NULL;
	libesedb_page_tree_t *table_page_tree            = NULL;
	libesedb_record_t *record                        = NULL;
	libesedb_table_definition_t *table_definition    = NULL;
	libfcache_cache_t *pages_cache                   = NULL;
	libfdata_vector_t *pages_vector                  = NULL;
	int name_index                                   = 0;
	int result                                       = 0;
	int segment_index                                = 0;

	/* Build synthetic record and patch col 11 (16-byte GUID at offset 8192+40+16+6+4+50=8308)
	 * with a valid 16-byte SID (S-1-5-32-544) which is also a valid 16-byte GUID
	 */
	if( esedb_test_record_build_image(
	     image_data ) == 0 )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( image_data[ 8192 + 40 + 16 + 6 + 4 + 50 ] ),
	     valid_sid_data,
	     16 ) == NULL )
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

	result = esedb_test_record_build_table_definition(
	          &table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_record_set_default_column_names(
	          table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

	record_file_stream = tmpfile();

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "record_file_stream",
	 record_file_stream );

	/* Temporarily treat 16-byte col 11 as BINARY_DATA
	 */
	result = libesedb_table_definition_get_column_catalog_definition_by_index(
	          table_definition,
	          11,
	          &col11_def,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	col11_def->column_type = LIBESEDB_COLUMN_TYPE_BINARY_DATA;

	/* Test the CURRENCY and BINARY_DATA column name dispatches
	 */
	result = esedb_test_record_set_column_name(
	          table_definition,
	          7,
	          "T001",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_record_set_column_name(
	          table_definition,
	          15,
	          "T002",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_global(
	          record,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_mailbox(
	          record,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_msg(
	          record,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_per_user_read(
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
	          7,
	          "Q001",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = esedb_test_record_set_column_name(
	          table_definition,
	          15,
	          "Q002",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_global(
	          record,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_mailbox(
	          record,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_msg(
	          record,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = exchange_export_record_per_user_read(
	          record,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test exchange_export_record_folders across known column name dispatches
	 */
	for( name_index = 0;
	     name_index < 12;
	     name_index++ )
	{
		result = esedb_test_record_set_column_name(
		          table_definition,
		          11,
		          folders_names[ name_index ],
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = exchange_export_record_folders(
		          record,
		          record_file_stream,
		          NULL,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test exchange_export_record_global across known column name dispatches
	 */
	for( name_index = 0;
	     name_index < 5;
	     name_index++ )
	{
		result = esedb_test_record_set_column_name(
		          table_definition,
		          11,
		          global_names[ name_index ],
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = exchange_export_record_global(
		          record,
		          record_file_stream,
		          NULL,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test exchange_export_record_mailbox across known column name dispatches
	 */
	for( name_index = 0;
	     name_index < 3;
	     name_index++ )
	{
		result = esedb_test_record_set_column_name(
		          table_definition,
		          11,
		          mailbox_names[ name_index ],
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = exchange_export_record_mailbox(
		          record,
		          record_file_stream,
		          NULL,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test exchange_export_record_msg across known column name dispatches
	 */
	for( name_index = 0;
	     name_index < 2;
	     name_index++ )
	{
		result = esedb_test_record_set_column_name(
		          table_definition,
		          11,
		          msg_names[ name_index ],
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = exchange_export_record_msg(
		          record,
		          record_file_stream,
		          NULL,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test exchange_export_record_per_user_read across known column name dispatches
	 */
	for( name_index = 0;
	     name_index < 2;
	     name_index++ )
	{
		result = esedb_test_record_set_column_name(
		          table_definition,
		          11,
		          per_user_names[ name_index ],
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = exchange_export_record_per_user_read(
		          record,
		          record_file_stream,
		          NULL,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}

	/* Clean up
	 */
	if( fclose(
	     record_file_stream ) != 0 )
	{
		goto on_error;
	}
	record_file_stream = NULL;

	result = libesedb_record_free(
	          &record,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_free(
	          &long_values_page_tree,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_page_tree_free(
	          &table_page_tree,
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
	if( record_file_stream != NULL )
	{
		fclose(
		 record_file_stream );
	}
	if( record != NULL )
	{
		libesedb_record_free(
		 &record,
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
	 "exchange record export functions",
	 esedb_test_tools_exchange_export_record_functions );

	ESEDB_TEST_RUN(
	 "exchange record export error functions",
	 esedb_test_tools_exchange_export_record_error_functions );

	ESEDB_TEST_RUN(
	 "exchange record export dispatch functions",
	 esedb_test_tools_exchange_export_record_dispatch_functions );

#endif

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
