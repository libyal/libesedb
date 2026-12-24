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

#if !defined( _ESEDB_TEST_RECORD_IMAGE_H )
#define _ESEDB_TEST_RECORD_IMAGE_H

#include <common.h>
#include <types.h>

#include "esedb_test_libcerror.h"
#include "esedb_test_libesedb.h"

#include "../libesedb/libesedb_table_definition.h"

#if defined( __cplusplus )
extern "C" {
#endif

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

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
         uint8_t *image_data );

/* Helper to build the table definition matching the synthetic image
 * Returns 1 if successful or -1 on error
 */
int esedb_test_record_build_table_definition(
     libesedb_table_definition_t **table_definition,
     libcerror_error_t **error );

/* Helper to set the column name on a column catalog definition
 * Returns 1 if successful or -1 on error
 */
int esedb_test_record_set_column_name(
     libesedb_table_definition_t *table_definition,
     int column_index,
     const char *name,
     libcerror_error_t **error );

/* Helper to set default column names on all unnamed columns in a table definition
 * Returns 1 if successful or -1 on error
 */
int esedb_test_record_set_default_column_names(
     libesedb_table_definition_t *table_definition,
     libcerror_error_t **error );

#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _ESEDB_TEST_RECORD_IMAGE_H ) */
