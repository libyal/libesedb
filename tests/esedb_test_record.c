/*
 * Library record type test program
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

#include "esedb_test_functions.h"
#include "esedb_test_libbfio.h"
#include "esedb_test_libcerror.h"
#include "esedb_test_libesedb.h"
#include "esedb_test_libfcache.h"
#include "esedb_test_libfdata.h"
#include "esedb_test_macros.h"
#include "esedb_test_memory.h"
#include "esedb_test_unused.h"

#include "../libesedb/libesedb_catalog_definition.h"
#include "../libesedb/libesedb_data_definition.h"
#include "../libesedb/libesedb_definitions.h"
#include "../libesedb/libesedb_io_handle.h"
#include "../libesedb/libesedb_long_value.h"
#include "../libesedb/libesedb_multi_value.h"
#include "../libesedb/libesedb_page_tree.h"
#include "../libesedb/libesedb_record.h"
#include "../libesedb/libesedb_table_definition.h"

uint8_t esedb_test_record_catalog_definition_data1[ 45 ] = {
	0x08, 0x80, 0x20, 0x00, 0x02, 0x00, 0x00, 0x00, 0x01, 0x00, 0x02, 0x00, 0x00, 0x00, 0x04, 0x00,
	0x00, 0x00, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x14, 0x00, 0x00, 0x00, 0xff, 0x00,
	0x0b, 0x00, 0x4d, 0x53, 0x79, 0x73, 0x4f, 0x62, 0x6a, 0x65, 0x63, 0x74, 0x73
};

uint8_t esedb_test_record_root_header_data[ 16 ] = {
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

/* Long value header entry on page 2:
 * local_key_size=4, key={0x00,0x00,0x00,0x01}, value={last_offset=0, size=4}
 */
uint8_t esedb_test_record_lv_header_leaf[ 14 ] = {
	0x04, 0x00, 0x00, 0x00, 0x00, 0x01,
	0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00
};

/* Long value segment entry on page 2:
 * local_key_size=8, key={0x00,0x00,0x00,0x01, 0x00,0x00,0x00,0x00}, value="LONG"
 */
uint8_t esedb_test_record_lv_segment_leaf[ 14 ] = {
	0x08, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00,
	0x4c, 0x4f, 0x4e, 0x47
};

uint8_t esedb_test_record_expected_col_utf8[ 12 ] = {
	'M', 'S', 'y', 's', 'O', 'b', 'j', 'e', 'c', 't', 's', 0
};

uint16_t esedb_test_record_expected_col_utf16[ 12 ] = {
	'M', 'S', 'y', 's', 'O', 'b', 'j', 'e', 'c', 't', 's', 0
};

uint8_t esedb_test_record_expected_hello_utf8[ 6 ] = {
	'H', 'e', 'l', 'l', 'o', 0
};

uint16_t esedb_test_record_expected_hello_utf16[ 6 ] = {
	'H', 'e', 'l', 'l', 'o', 0
};

uint8_t esedb_test_record_expected_bin[ 4 ] = {
	0xde, 0xad, 0xbe, 0xef
};

uint8_t esedb_test_record_expected_lv[ 4 ] = {
	'L', 'O', 'N', 'G'
};

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

/* Helper to write a page tag and value data into a synthetic 4096-byte ESE page
 */
void esedb_test_record_write_page_tag(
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

/* Helper to add a column catalog definition to a table definition
 * Returns 1 if successful or -1 on error
 */
int esedb_test_record_add_column(
     libesedb_table_definition_t *table_definition,
     uint32_t identifier,
     uint32_t column_type,
     uint32_t size,
     uint32_t codepage,
     int parse_name,
     libcerror_error_t **error )
{
	libesedb_catalog_definition_t *column_def = NULL;

	if( libesedb_catalog_definition_initialize(
	     &column_def,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( parse_name != 0 )
	{
		if( libesedb_catalog_definition_read_data(
		     column_def,
		     esedb_test_record_catalog_definition_data1,
		     45,
		     LIBESEDB_CODEPAGE_WINDOWS_1252,
		     error ) != 1 )
		{
			libesedb_catalog_definition_free(
			 &column_def,
			 NULL );

			return( -1 );
		}
	}
	column_def->type        = LIBESEDB_CATALOG_DEFINITION_TYPE_COLUMN;
	column_def->identifier  = identifier;
	column_def->column_type = column_type;
	column_def->size        = size;
	column_def->codepage    = codepage;

	if( libesedb_table_definition_append_column_catalog_definition(
	     table_definition,
	     column_def,
	     error ) != 1 )
	{
		libesedb_catalog_definition_free(
		 &column_def,
		 NULL );

		return( -1 );
	}
	return( 1 );
}

/* Helper to build a rich 2-page ESE image (page 1 = record leaf, page 2 = long values leaf)
 * Columns in table_definition:
 *   0: id=1   BOOLEAN (1B) = 1
 *   1: id=2   UINT8 (1B) = 0x7f
 *   2: id=3   INT16 (2B) = 0x1234
 *   3: id=4   UINT16 (2B) = 0x5678
 *   4: id=5   INT32 (4B) = 0x11223344
 *   5: id=6   UINT32 (4B) = 0x55667788
 *   6: id=7   INT64 (8B) = 0x0102030405060708
 *   7: id=8   CURRENCY (8B) = 0x1122334455667788
 *   8: id=9   DATE_TIME (8B) = 0x01d0000000000000
 *   9: id=10  FLOAT_32BIT (4B) = 1.5f (0x3fc00000)
 *  10: id=11  DOUBLE_64BIT (8B) = 2.5 (0x4004000000000000)
 *  11: id=12  GUID (16B)
 *  12: id=128 TEXT (var, cp1252) = "Hello" (5B)
 *  13: id=129 TEXT (var, UTF-16LE cp1200) = "Hi" (4B)
 *  14: id=130 BINARY_DATA (var) = {0xde,0xad,0xbe,0xef} (4B)
 *  15: id=131 BINARY_DATA (var, NULL/empty)
 *  16: id=256 LARGE_TEXT (tagged, plain ASCII) = "Tag" (3B)
 *  17: id=257 LARGE_BINARY_DATA (tagged, LONG_VALUE flag, key={1,0,0,0})
 *  18: id=258 TEXT (tagged, MULTI_VALUE flag, 2 ASCII entries "Hi","Yo")
 *  19: id=259 LARGE_TEXT (tagged, absent -> NULL)
 * Returns the record leaf value length
 */
uint16_t esedb_test_record_build_image(
          uint8_t *image_data )
{
	uint8_t leaf_buf[ 256 ];
	uint8_t *page1 = NULL;
	uint8_t *page2 = NULL;
	uint8_t *rec   = NULL;
	size_t off     = 0;
	size_t tag_off = 0;

	if( memory_set(
	     image_data,
	     0,
	     16384 ) == NULL )
	{
		return( 0 );
	}
	if( memory_set(
	     leaf_buf,
	     0,
	     sizeof( leaf_buf ) ) == NULL )
	{
		return( 0 );
	}
	/* Leaf prefix: local_key_size=4, key={0x01,0x00,0x00,0x00}
	 */
	leaf_buf[ 0 ] = 0x04;
	leaf_buf[ 1 ] = 0x00;
	leaf_buf[ 2 ] = 0x01;
	rec           = &( leaf_buf[ 6 ] );

	/* Record header: last_fixed=12, last_var=131, var_offset=4+66=70 (0x0046)
	 * Fixed total bytes: 1+1+2+2+4+4+8+8+8+4+8+16 = 66
	 */
	rec[ 0 ] = 12;
	rec[ 1 ] = 131;
	byte_stream_copy_from_uint16_little_endian(
	 &( rec[ 2 ] ),
	 70 );
	off = 4;

	/* id=1 BOOLEAN
	 */
	rec[ off++ ] = 1;
	/* id=2 UINT8
	 */
	rec[ off++ ] = 0x7f;
	/* id=3 INT16
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( rec[ off ] ),
	 0x1234 );
	off += 2;
	/* id=4 UINT16
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( rec[ off ] ),
	 0x5678 );
	off += 2;
	/* id=5 INT32
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( rec[ off ] ),
	 0x11223344UL );
	off += 4;
	/* id=6 UINT32
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( rec[ off ] ),
	 0x55667788UL );
	off += 4;
	/* id=7 INT64
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( rec[ off ] ),
	 0x0102030405060708ULL );
	off += 8;
	/* id=8 CURRENCY
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( rec[ off ] ),
	 0x1122334455667788ULL );
	off += 8;
	/* id=9 DATE_TIME (FILETIME)
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( rec[ off ] ),
	 0x01d0000000000000ULL );
	off += 8;
	/* id=10 FLOAT_32BIT = 1.5f
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( rec[ off ] ),
	 0x3fc00000UL );
	off += 4;
	/* id=11 DOUBLE_64BIT = 2.5
	 */
	byte_stream_copy_from_uint64_little_endian(
	 &( rec[ off ] ),
	 0x4004000000000000ULL );
	off += 8;
	/* id=12 GUID (16B)
	 */
	rec[ off ]      = 0x01;
	rec[ off + 15 ] = 0x10;
	off            += 16;

	/* Variable size offsets (4 entries: id 128..131):
	 * id=128: "Hello" (5B) -> cumulative 5
	 * id=129: "Hi" UTF-16LE (4B) -> cumulative 9
	 * id=130: {de,ad,be,ef} (4B) -> cumulative 13
	 * id=131: NULL -> 0x8000 | 13
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( rec[ off ] ),
	 5 );
	off += 2;
	byte_stream_copy_from_uint16_little_endian(
	 &( rec[ off ] ),
	 9 );
	off += 2;
	byte_stream_copy_from_uint16_little_endian(
	 &( rec[ off ] ),
	 13 );
	off += 2;
	byte_stream_copy_from_uint16_little_endian(
	 &( rec[ off ] ),
	 0x800d );
	off += 2;

	/* Variable values data
	 */
	rec[ off++ ] = 'H';
	rec[ off++ ] = 'e';
	rec[ off++ ] = 'l';
	rec[ off++ ] = 'l';
	rec[ off++ ] = 'o';

	rec[ off++ ] = 'H';
	rec[ off++ ] = 0x00;
	rec[ off++ ] = 'i';
	rec[ off++ ] = 0x00;

	rec[ off++ ] = 0xde;
	rec[ off++ ] = 0xad;
	rec[ off++ ] = 0xbe;
	rec[ off++ ] = 0xef;

	/* Tagged data (INDEX format): 3 entries -> index table is 12 bytes
	 * Entry 0: id=256, offset=12 (no flags), data="Tag" (3B) -> ends at 15
	 * Entry 1: id=257, offset=15 | 0x4000 (flags), flags=LONG_VALUE(0x04), key={1,0,0,0} (5B) -> ends at 20
	 * Entry 2: id=258, offset=20 | 0x4000 (flags), flags=MULTI_VALUE(0x08), mv={0x04,0x00,0x06,0x00,'H','i','Y','o'} (9B) -> ends at 29
	 */
	tag_off = off;

	byte_stream_copy_from_uint16_little_endian(
	 &( rec[ tag_off ] ),
	 256 );
	byte_stream_copy_from_uint16_little_endian(
	 &( rec[ tag_off + 2 ] ),
	 12 );

	byte_stream_copy_from_uint16_little_endian(
	 &( rec[ tag_off + 4 ] ),
	 257 );
	byte_stream_copy_from_uint16_little_endian(
	 &( rec[ tag_off + 6 ] ),
	 15 | 0x4000 );

	byte_stream_copy_from_uint16_little_endian(
	 &( rec[ tag_off + 8 ] ),
	 258 );
	byte_stream_copy_from_uint16_little_endian(
	 &( rec[ tag_off + 10 ] ),
	 20 | 0x4000 );

	off = tag_off + 12;

	/* id=256 data: "Tag"
	 */
	rec[ off++ ] = 'T';
	rec[ off++ ] = 'a';
	rec[ off++ ] = 'g';

	/* id=257 data: flags=LONG_VALUE + key {1,0,0,0}
	 */
	rec[ off++ ] = LIBESEDB_VALUE_FLAG_LONG_VALUE;
	rec[ off++ ] = 0x01;
	rec[ off++ ] = 0x00;
	rec[ off++ ] = 0x00;
	rec[ off++ ] = 0x00;

	/* id=258 data: flags=MULTI_VALUE + 2 entries "Hi", "Yo"
	 */
	rec[ off++ ] = LIBESEDB_VALUE_FLAG_MULTI_VALUE;
	rec[ off++ ] = 0x04;
	rec[ off++ ] = 0x00;
	rec[ off++ ] = 0x06;
	rec[ off++ ] = 0x00;
	rec[ off++ ] = 'H';
	rec[ off++ ] = 'i';
	rec[ off++ ] = 'Y';
	rec[ off++ ] = 'o';

	page1 = &( image_data[ 8192 ] );
	page2 = &( image_data[ 12288 ] );

	/* Page 1: table root leaf page
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( page1[ 4 ] ),
	 1 );

	byte_stream_copy_from_uint32_little_endian(
	 &( page1[ 24 ] ),
	 2 );

	byte_stream_copy_from_uint16_little_endian(
	 &( page1[ 34 ] ),
	 2 );

	byte_stream_copy_from_uint32_little_endian(
	 &( page1[ 36 ] ),
	 LIBESEDB_PAGE_FLAG_IS_ROOT | LIBESEDB_PAGE_FLAG_IS_LEAF );

	esedb_test_record_write_page_tag(
	 page1,
	 0,
	 0,
	 16,
	 0,
	 esedb_test_record_root_header_data );

	esedb_test_record_write_page_tag(
	 page1,
	 1,
	 16,
	 (uint16_t) ( 6 + off ),
	 0,
	 leaf_buf );

	/* Page 2: long values root leaf page
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( page2[ 4 ] ),
	 2 );

	byte_stream_copy_from_uint32_little_endian(
	 &( page2[ 24 ] ),
	 4 );

	byte_stream_copy_from_uint16_little_endian(
	 &( page2[ 34 ] ),
	 3 );

	byte_stream_copy_from_uint32_little_endian(
	 &( page2[ 36 ] ),
	 LIBESEDB_PAGE_FLAG_IS_ROOT | LIBESEDB_PAGE_FLAG_IS_LEAF | LIBESEDB_PAGE_FLAG_IS_LONG_VALUE );

	esedb_test_record_write_page_tag(
	 page2,
	 0,
	 0,
	 16,
	 0,
	 esedb_test_record_root_header_data );

	esedb_test_record_write_page_tag(
	 page2,
	 1,
	 16,
	 14,
	 0,
	 esedb_test_record_lv_header_leaf );

	esedb_test_record_write_page_tag(
	 page2,
	 2,
	 30,
	 14,
	 0,
	 esedb_test_record_lv_segment_leaf );

	return( (uint16_t) ( 6 + off ) );
}

/* Helper to build the matching table definition with all 20 columns
 * Returns 1 if successful or -1 on error
 */
int esedb_test_record_build_table_definition(
     libesedb_table_definition_t **table_definition,
     libcerror_error_t **error )
{
	libesedb_catalog_definition_t *table_catalog_def = NULL;

	if( libesedb_catalog_definition_initialize(
	     &table_catalog_def,
	     error ) != 1 )
	{
		return( -1 );
	}
	table_catalog_def->type                    = LIBESEDB_CATALOG_DEFINITION_TYPE_TABLE;
	table_catalog_def->identifier              = 2;
	table_catalog_def->father_data_page_number = 1;

	if( libesedb_table_definition_initialize(
	     table_definition,
	     table_catalog_def,
	     error ) != 1 )
	{
		libesedb_catalog_definition_free(
		 &table_catalog_def,
		 NULL );

		return( -1 );
	}
	if( ( esedb_test_record_add_column( *table_definition, 1, LIBESEDB_COLUMN_TYPE_BOOLEAN, 1, 0, 1, error ) != 1 )
	 || ( esedb_test_record_add_column( *table_definition, 2, LIBESEDB_COLUMN_TYPE_INTEGER_8BIT_UNSIGNED, 1, 0, 0, error ) != 1 )
	 || ( esedb_test_record_add_column( *table_definition, 3, LIBESEDB_COLUMN_TYPE_INTEGER_16BIT_SIGNED, 2, 0, 0, error ) != 1 )
	 || ( esedb_test_record_add_column( *table_definition, 4, LIBESEDB_COLUMN_TYPE_INTEGER_16BIT_UNSIGNED, 2, 0, 0, error ) != 1 )
	 || ( esedb_test_record_add_column( *table_definition, 5, LIBESEDB_COLUMN_TYPE_INTEGER_32BIT_SIGNED, 4, 0, 0, error ) != 1 )
	 || ( esedb_test_record_add_column( *table_definition, 6, LIBESEDB_COLUMN_TYPE_INTEGER_32BIT_UNSIGNED, 4, 0, 0, error ) != 1 )
	 || ( esedb_test_record_add_column( *table_definition, 7, LIBESEDB_COLUMN_TYPE_INTEGER_64BIT_SIGNED, 8, 0, 0, error ) != 1 )
	 || ( esedb_test_record_add_column( *table_definition, 8, LIBESEDB_COLUMN_TYPE_CURRENCY, 8, 0, 0, error ) != 1 )
	 || ( esedb_test_record_add_column( *table_definition, 9, LIBESEDB_COLUMN_TYPE_DATE_TIME, 8, 0, 0, error ) != 1 )
	 || ( esedb_test_record_add_column( *table_definition, 10, LIBESEDB_COLUMN_TYPE_FLOAT_32BIT, 4, 0, 0, error ) != 1 )
	 || ( esedb_test_record_add_column( *table_definition, 11, LIBESEDB_COLUMN_TYPE_DOUBLE_64BIT, 8, 0, 0, error ) != 1 )
	 || ( esedb_test_record_add_column( *table_definition, 12, LIBESEDB_COLUMN_TYPE_GUID, 16, 0, 0, error ) != 1 )
	 || ( esedb_test_record_add_column( *table_definition, 128, LIBESEDB_COLUMN_TYPE_TEXT, 255, LIBESEDB_CODEPAGE_WINDOWS_1252, 0, error ) != 1 )
	 || ( esedb_test_record_add_column( *table_definition, 129, LIBESEDB_COLUMN_TYPE_TEXT, 255, 1200, 0, error ) != 1 )
	 || ( esedb_test_record_add_column( *table_definition, 130, LIBESEDB_COLUMN_TYPE_BINARY_DATA, 255, 0, 0, error ) != 1 )
	 || ( esedb_test_record_add_column( *table_definition, 131, LIBESEDB_COLUMN_TYPE_BINARY_DATA, 255, 0, 0, error ) != 1 )
	 || ( esedb_test_record_add_column( *table_definition, 256, LIBESEDB_COLUMN_TYPE_LARGE_TEXT, 0, LIBESEDB_CODEPAGE_WINDOWS_1252, 0, error ) != 1 )
	 || ( esedb_test_record_add_column( *table_definition, 257, LIBESEDB_COLUMN_TYPE_LARGE_BINARY_DATA, 0, 0, 0, error ) != 1 )
	 || ( esedb_test_record_add_column( *table_definition, 258, LIBESEDB_COLUMN_TYPE_TEXT, 255, LIBESEDB_CODEPAGE_WINDOWS_1252, 0, error ) != 1 )
	 || ( esedb_test_record_add_column( *table_definition, 259, LIBESEDB_COLUMN_TYPE_LARGE_TEXT, 0, LIBESEDB_CODEPAGE_WINDOWS_1252, 0, error ) != 1 ) )
	{
		libesedb_table_definition_free(
		 table_definition,
		 NULL );

		return( -1 );
	}
	return( 1 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

/* Tests the libesedb_record_free function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_record_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libesedb_record_free(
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

/* Tests libesedb_record_initialize and all record value / column getters
 * Returns 1 if successful or 0 if not
 */
int esedb_test_record_all_getters(
     void )
{
	uint8_t binary_data[ 64 ];
	uint8_t image_data[ 16384 ];
	uint8_t utf8_string[ 64 ];
	uint16_t utf16_string[ 64 ];

	libbfio_handle_t *file_io_handle              = NULL;
	libcerror_error_t *error                      = NULL;
	libesedb_catalog_definition_t *column_def     = NULL;
	libesedb_data_definition_t *data_definition   = NULL;
	libesedb_io_handle_t *io_handle               = NULL;
	libesedb_long_value_t *long_value             = NULL;
	libesedb_multi_value_t *multi_value           = NULL;
	libesedb_page_tree_t *long_values_page_tree   = NULL;
	libesedb_page_tree_t *table_page_tree         = NULL;
	libesedb_record_t *record                     = NULL;
	libesedb_table_definition_t *table_definition = NULL;
	libfcache_cache_t *pages_cache                = NULL;
	libfdata_vector_t *pages_vector               = NULL;
	uint8_t *raw_value_data                       = NULL;
	size64_t lv_data_size                         = 0;
	size_t binary_data_size                       = 0;
	size_t raw_value_data_size                    = 0;
	size_t utf16_string_size                      = 0;
	size_t utf8_string_size                       = 0;
	uint64_t value_64bit                          = 0;
	uint64_t value_filetime                       = 0;
	uint32_t column_identifier                    = 0;
	uint32_t column_type                          = 0;
	uint32_t value_32bit                          = 0;
	uint16_t value_16bit                          = 0;
	uint8_t raw_value_flags                       = 0;
	uint8_t value_8bit                            = 0;
	uint8_t value_boolean                         = 0;
	uint8_t value_data_flags                      = 0;
	double value_float_64bit                      = 0.0;
	float value_float_32bit                       = 0.0f;
	int number_of_mv                              = 0;
	int number_of_values                          = 0;
	int result                                    = 0;
	int segment_index                             = 0;

	/* Build synthetic 2-page ESE image and table definition
	 */
	esedb_test_record_build_image(
	 image_data );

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

	/* Test libesedb_record_initialize error cases
	 */
	result = libesedb_record_initialize(
	          NULL,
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
	 -1 );

	libcerror_error_free(
	 &error );

	record = (libesedb_record_t *) 0x12345678UL;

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

	record = NULL;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_initialize(
	          &record,
	          file_io_handle,
	          io_handle,
	          NULL,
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
	 -1 );

	libcerror_error_free(
	 &error );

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
	          NULL,
	          long_values_page_tree,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test regular libesedb_record_initialize
	 */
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

	data_definition = NULL;

	/* Test libesedb_record_get_number_of_values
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

	result = libesedb_record_get_number_of_values(
	          NULL,
	          &number_of_values,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test column catalog definition and metadata getters (entry 0)
	 */
	result = libesedb_record_get_column_catalog_definition(
	          (libesedb_internal_record_t *) record,
	          0,
	          &column_def,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "column_def",
	 column_def );

	result = libesedb_record_get_column_catalog_definition(
	          NULL,
	          0,
	          &column_def,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_column_identifier(
	          record,
	          0,
	          &column_identifier,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "column_identifier",
	 column_identifier,
	 (uint32_t) 1 );

	result = libesedb_record_get_column_identifier(
	          NULL,
	          0,
	          &column_identifier,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_column_type(
	          record,
	          0,
	          &column_type,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "column_type",
	 column_type,
	 (uint32_t) LIBESEDB_COLUMN_TYPE_BOOLEAN );

	result = libesedb_record_get_column_type(
	          NULL,
	          0,
	          &column_type,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test column name getters (entry 0 has name "MSysObjects")
	 */
	result = libesedb_record_get_utf8_column_name_size(
	          record,
	          0,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 12 );

	result = libesedb_record_get_utf8_column_name(
	          record,
	          0,
	          utf8_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf8_string,
	          esedb_test_record_expected_col_utf8,
	          12 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_record_get_utf16_column_name_size(
	          record,
	          0,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 12 );

	result = libesedb_record_get_utf16_column_name(
	          record,
	          0,
	          utf16_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf16_string,
	          esedb_test_record_expected_col_utf16,
	          sizeof( uint16_t ) * 12 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_record_get_utf8_column_name_size(
	          NULL,
	          0,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_utf8_column_name(
	          NULL,
	          0,
	          utf8_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_utf16_column_name_size(
	          NULL,
	          0,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_utf16_column_name(
	          NULL,
	          0,
	          utf16_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libesedb_record_get_value, get_value_data_size, get_value_data, get_value_data_flags
	 */
	result = libesedb_record_get_value(
	          record,
	          14,
	          &raw_value_data,
	          &raw_value_data_size,
	          &raw_value_flags,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "raw_value_data_size",
	 raw_value_data_size,
	 (size_t) 4 );

	result = libesedb_record_get_value_data_size(
	          record,
	          14,
	          &binary_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "binary_data_size",
	 binary_data_size,
	 (size_t) 4 );

	result = libesedb_record_get_value_data(
	          record,
	          14,
	          binary_data,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          binary_data,
	          esedb_test_record_expected_bin,
	          4 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_record_get_value_data_flags(
	          record,
	          17,
	          &value_data_flags,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT8(
	 "value_data_flags",
	 value_data_flags,
	 (uint8_t) LIBESEDB_VALUE_FLAG_LONG_VALUE );

	/* Test NULL value (entry 15) on raw data getters
	 */
	result = libesedb_record_get_value_data_size(
	          record,
	          15,
	          &binary_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "binary_data_size",
	 binary_data_size,
	 (size_t) 0 );

	result = libesedb_record_get_value_data(
	          record,
	          15,
	          binary_data,
	          64,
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

	/* Error cases for raw data getters
	 */
	result = libesedb_record_get_value(
	          NULL,
	          0,
	          &raw_value_data,
	          &raw_value_data_size,
	          &raw_value_flags,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_data_size(
	          NULL,
	          0,
	          &binary_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_data(
	          NULL,
	          0,
	          binary_data,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_data_flags(
	          NULL,
	          0,
	          &value_data_flags,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test boolean, 8bit, 16bit, 32bit, 64bit, filetime, float32, float64 getters
	 */
	result = libesedb_record_get_value_boolean(
	          record,
	          0,
	          &value_boolean,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT8(
	 "value_boolean",
	 value_boolean,
	 (uint8_t) 1 );

	result = libesedb_record_get_value_boolean(
	          record,
	          1,
	          &value_boolean,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_boolean(
	          NULL,
	          0,
	          &value_boolean,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_8bit(
	          record,
	          1,
	          &value_8bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT8(
	 "value_8bit",
	 value_8bit,
	 (uint8_t) 0x7f );

	result = libesedb_record_get_value_8bit(
	          record,
	          0,
	          &value_8bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_8bit(
	          NULL,
	          1,
	          &value_8bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_16bit(
	          record,
	          2,
	          &value_16bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT16(
	 "value_16bit",
	 value_16bit,
	 (uint16_t) 0x1234 );

	result = libesedb_record_get_value_16bit(
	          record,
	          3,
	          &value_16bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT16(
	 "value_16bit",
	 value_16bit,
	 (uint16_t) 0x5678 );

	result = libesedb_record_get_value_16bit(
	          record,
	          0,
	          &value_16bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_16bit(
	          NULL,
	          2,
	          &value_16bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_32bit(
	          record,
	          4,
	          &value_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 0x11223344UL );

	result = libesedb_record_get_value_32bit(
	          record,
	          5,
	          &value_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 0x55667788UL );

	result = libesedb_record_get_value_32bit(
	          record,
	          0,
	          &value_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_32bit(
	          NULL,
	          4,
	          &value_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_64bit(
	          record,
	          6,
	          &value_64bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 0x0102030405060708ULL );

	result = libesedb_record_get_value_64bit(
	          record,
	          7,
	          &value_64bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 0x1122334455667788ULL );

	result = libesedb_record_get_value_64bit(
	          record,
	          0,
	          &value_64bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_64bit(
	          NULL,
	          6,
	          &value_64bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_filetime(
	          record,
	          8,
	          &value_filetime,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT64(
	 "value_filetime",
	 value_filetime,
	 (uint64_t) 0x01d0000000000000ULL );

	result = libesedb_record_get_value_filetime(
	          record,
	          0,
	          &value_filetime,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_filetime(
	          NULL,
	          8,
	          &value_filetime,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_floating_point_32bit(
	          record,
	          9,
	          &value_float_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_FLOAT(
	 "value_float_32bit",
	 value_float_32bit,
	 0.0F );

	result = libesedb_record_get_value_floating_point_32bit(
	          record,
	          0,
	          &value_float_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_floating_point_32bit(
	          NULL,
	          9,
	          &value_float_32bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_floating_point_64bit(
	          record,
	          10,
	          &value_float_64bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "value_float_64bit",
	 ( value_float_64bit == 2.5 ),
	 1 );

	result = libesedb_record_get_value_floating_point_64bit(
	          record,
	          0,
	          &value_float_64bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_floating_point_64bit(
	          NULL,
	          10,
	          &value_float_64bit,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test UTF-8 and UTF-16 string getters (ASCII entry 12, UTF-16LE entry 13, tagged entry 16, NULL entry 19)
	 */
	result = libesedb_record_get_value_utf8_string_size(
	          record,
	          12,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 6 );

	result = libesedb_record_get_value_utf8_string(
	          record,
	          12,
	          utf8_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf8_string,
	          esedb_test_record_expected_hello_utf8,
	          6 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_record_get_value_utf16_string_size(
	          record,
	          12,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_string_size",
	 utf16_string_size,
	 (size_t) 6 );

	result = libesedb_record_get_value_utf16_string(
	          record,
	          12,
	          utf16_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf16_string,
	          esedb_test_record_expected_hello_utf16,
	          sizeof( uint16_t ) * 6 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* UTF-16LE column (entry 13)
	 */
	result = libesedb_record_get_value_utf8_string_size(
	          record,
	          13,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 3 );

	/* Tagged plain text column (entry 16)
	 */
	result = libesedb_record_get_value_utf8_string_size(
	          record,
	          16,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 4 );

	/* NULL tagged text column (entry 19)
	 */
	result = libesedb_record_get_value_utf8_string_size(
	          record,
	          19,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_record_get_value_utf8_string(
	          record,
	          19,
	          utf8_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_record_get_value_utf16_string_size(
	          record,
	          19,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_record_get_value_utf16_string(
	          record,
	          19,
	          utf16_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* String getter error cases
	 */
	result = libesedb_record_get_value_utf8_string_size(
	          NULL,
	          12,
	          &utf8_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_utf8_string(
	          NULL,
	          12,
	          utf8_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_utf16_string_size(
	          NULL,
	          12,
	          &utf16_string_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_utf16_string(
	          NULL,
	          12,
	          utf16_string,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test binary data getters (entry 14, GUID entry 11, NULL entry 15)
	 */
	result = libesedb_record_get_value_binary_data_size(
	          record,
	          14,
	          &binary_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "binary_data_size",
	 binary_data_size,
	 (size_t) 4 );

	result = libesedb_record_get_value_binary_data(
	          record,
	          14,
	          binary_data,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_record_get_value_binary_data_size(
	          record,
	          11,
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

	result = libesedb_record_get_value_binary_data_size(
	          record,
	          15,
	          &binary_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_record_get_value_binary_data(
	          record,
	          15,
	          binary_data,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_record_get_value_binary_data_size(
	          NULL,
	          14,
	          &binary_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_value_binary_data(
	          NULL,
	          14,
	          binary_data,
	          64,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test long value detection and retrieval (entry 17 = long value, entry 14 = not long value)
	 */
	result = libesedb_record_is_long_value(
	          record,
	          14,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_record_is_long_value(
	          record,
	          17,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_record_is_long_value(
	          NULL,
	          17,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_long_value(
	          record,
	          14,
	          &long_value,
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

	result = libesedb_record_get_long_value(
	          record,
	          17,
	          &long_value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "long_value",
	 long_value );

	result = libesedb_long_value_get_data_size(
	          long_value,
	          &lv_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_UINT64(
	 "lv_data_size",
	 lv_data_size,
	 (uint64_t) 4 );

	result = libesedb_long_value_get_data(
	          long_value,
	          binary_data,
	          4,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          binary_data,
	          esedb_test_record_expected_lv,
	          4 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_long_value_free(
	          &long_value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_record_get_long_value(
	          NULL,
	          17,
	          &long_value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_long_value(
	          record,
	          17,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test multi value detection and retrieval (entry 18 = multi value, entry 14 = not multi value)
	 */
	result = libesedb_record_is_multi_value(
	          record,
	          14,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libesedb_record_is_multi_value(
	          record,
	          18,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_record_is_multi_value(
	          NULL,
	          18,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_multi_value(
	          record,
	          14,
	          &multi_value,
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

	result = libesedb_record_get_multi_value(
	          record,
	          18,
	          &multi_value,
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
	          &number_of_mv,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_mv",
	 number_of_mv,
	 2 );

	result = libesedb_multi_value_free(
	          &multi_value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_record_get_multi_value(
	          NULL,
	          18,
	          &multi_value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libesedb_record_get_multi_value(
	          record,
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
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
	if( multi_value != NULL )
	{
		libesedb_multi_value_free(
		 &multi_value,
		 NULL );
	}
	if( long_value != NULL )
	{
		libesedb_long_value_free(
		 &long_value,
		 NULL );
	}
	if( record != NULL )
	{
		libesedb_record_free(
		 &record,
		 NULL );
	}
	if( data_definition != NULL )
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
	 "libesedb_record_free",
	 esedb_test_record_free );

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

	ESEDB_TEST_RUN(
	 "libesedb_record_all_getters",
	 esedb_test_record_all_getters );

#endif

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
