/*
 * Synthetic ESE record image functions for testing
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
#include <memory.h>
#include <narrow_string.h>
#include <types.h>

#include "esedb_test_libcerror.h"
#include "esedb_test_libesedb.h"

#include "../libesedb/libesedb_catalog_definition.h"
#include "../libesedb/libesedb_definitions.h"
#include "../libesedb/libesedb_table_definition.h"

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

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

/* Helper to set the column name on a column catalog definition
 * Returns 1 if successful or -1 on error
 */
int esedb_test_record_set_column_name(
     libesedb_table_definition_t *table_definition,
     int column_index,
     const char *name,
     libcerror_error_t **error )
{
	libesedb_catalog_definition_t *column_def = NULL;
	uint8_t *new_name                         = NULL;
	size_t name_length                        = 0;

	if( ( table_definition == NULL )
	 || ( name == NULL ) )
	{
		return( -1 );
	}
	if( libesedb_table_definition_get_column_catalog_definition_by_index(
	     table_definition,
	     column_index,
	     &column_def,
	     error ) != 1 )
	{
		return( -1 );
	}
	name_length = narrow_string_length(
	               name );

	if( name_length > 0 )
	{
		new_name = (uint8_t *) memory_allocate(
		                        sizeof( uint8_t ) * name_length );

		if( new_name == NULL )
		{
			return( -1 );
		}
		if( memory_copy(
		     new_name,
		     name,
		     name_length ) == NULL )
		{
			memory_free(
			 new_name );

			return( -1 );
		}
	}
	if( column_def->name != NULL )
	{
		memory_free(
		 column_def->name );
	}
	column_def->name      = new_name;
	column_def->name_size = name_length;

	return( 1 );
}

/* Helper to set default column names on all unnamed columns in a table definition
 * Returns 1 if successful or -1 on error
 */
int esedb_test_record_set_default_column_names(
     libesedb_table_definition_t *table_definition,
     libcerror_error_t **error )
{
	libesedb_catalog_definition_t *column_def = NULL;
	int column_index                          = 0;
	int number_of_columns                     = 0;

	if( libesedb_table_definition_get_number_of_column_catalog_definitions(
	     table_definition,
	     &number_of_columns,
	     error ) != 1 )
	{
		return( -1 );
	}
	for( column_index = 0;
	     column_index < number_of_columns;
	     column_index++ )
	{
		if( libesedb_table_definition_get_column_catalog_definition_by_index(
		     table_definition,
		     column_index,
		     &column_def,
		     error ) != 1 )
		{
			return( -1 );
		}
		if( column_def->name == NULL )
		{
			if( esedb_test_record_set_column_name(
			     table_definition,
			     column_index,
			     "col",
			     error ) != 1 )
			{
				return( -1 );
			}
		}
	}
	return( 1 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */
