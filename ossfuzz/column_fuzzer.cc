/*
 * OSS-Fuzz target for libesedb column type
 *
 * Copyright (C) 2011-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include <stddef.h>
#include <stdint.h>

/* Note that some of the OSS-Fuzz engines use C++
 */
extern "C" {

#include "ossfuzz_libbfio.h"
#include "ossfuzz_libesedb.h"

#if !defined( LIBESEDB_HAVE_BFIO )

/* Opens a file using a Basic File IO (bfio) handle
 * Returns 1 if successful or -1 on error
 */
LIBESEDB_EXTERN \
int libesedb_file_open_file_io_handle(
     libesedb_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libesedb_error_t **error );

#endif /* !defined( LIBESEDB_HAVE_BFIO ) */

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	uint8_t utf8_name[ 128 ];
	uint16_t utf16_name[ 128 ];

	libbfio_handle_t *file_io_handle = NULL;
	libesedb_column_t *column        = NULL;
	libesedb_file_t *file            = NULL;
	libesedb_table_t *table          = NULL;
	size_t utf8_name_size            = 0;
	size_t utf16_name_size           = 0;
	uint32_t column_type             = 0;
	uint32_t identifier              = 0;
	uint8_t flags                    = 0;
	int column_index                 = 0;
	int flags_index                  = 0;
	int number_of_columns            = 0;
	int number_of_tables             = 0;
	int table_index                  = 0;

	if( libbfio_memory_range_initialize(
	     &file_io_handle,
	     NULL ) != 1 )
	{
		return( 0 );
	}
	if( libbfio_memory_range_set(
	     file_io_handle,
	     (uint8_t *) data,
	     size,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libesedb_file_initialize(
	     &file,
	     NULL ) != 1 )
	{
		goto on_error_libbfio;
	}
	if( libesedb_file_open_file_io_handle(
	     file,
	     file_io_handle,
	     LIBESEDB_OPEN_READ,
	     NULL ) != 1 )
	{
		goto on_error_libesedb_file;
	}
	if( libesedb_file_get_number_of_tables(
	     file,
	     &number_of_tables,
	     NULL ) != 1 )
	{
		goto on_error_libesedb_file;
	}
	for( table_index = 0;
	     ( table_index < number_of_tables ) && ( table_index < 8 );
	     table_index++ )
	{
		if( libesedb_file_get_table(
		     file,
		     table_index,
		     &table,
		     NULL ) != 1 )
		{
			continue;
		}
		for( flags_index = 0;
		     flags_index < 2;
		     flags_index++ )
		{
			if( flags_index == 0 )
			{
				flags = 0;
			}
			else
			{
				flags = LIBESEDB_GET_COLUMN_FLAG_IGNORE_TEMPLATE_TABLE;
			}
			if( libesedb_table_get_number_of_columns(
			     table,
			     &number_of_columns,
			     flags,
			     NULL ) != 1 )
			{
				continue;
			}
			for( column_index = 0;
			     ( column_index < number_of_columns ) && ( column_index < 32 );
			     column_index++ )
			{
				if( libesedb_table_get_column(
				     table,
				     column_index,
				     &column,
				     flags,
				     NULL ) != 1 )
				{
					continue;
				}
				libesedb_column_get_identifier(
				 column,
				 &identifier,
				 NULL );

				libesedb_column_get_type(
				 column,
				 &column_type,
				 NULL );

				if( ( libesedb_column_get_utf8_name_size(
				       column,
				       &utf8_name_size,
				       NULL ) == 1 )
				 && ( utf8_name_size > 0 )
				 && ( utf8_name_size <= 128 ) )
				{
					libesedb_column_get_utf8_name(
					 column,
					 utf8_name,
					 128,
					 NULL );
				}
				if( ( libesedb_column_get_utf16_name_size(
				       column,
				       &utf16_name_size,
				       NULL ) == 1 )
				 && ( utf16_name_size > 0 )
				 && ( utf16_name_size <= 128 ) )
				{
					libesedb_column_get_utf16_name(
					 column,
					 utf16_name,
					 128,
					 NULL );
				}
				libesedb_column_free(
				 &column,
				 NULL );
			}
		}
		libesedb_table_free(
		 &table,
		 NULL );
	}
	libesedb_file_close(
	 file,
	 NULL );

on_error_libesedb_file:
	libesedb_file_free(
	 &file,
	 NULL );

on_error_libbfio:
	libbfio_handle_free(
	 &file_io_handle,
	 NULL );

	return( 0 );
}

} /* extern "C" */
