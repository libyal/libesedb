/*
 * OSS-Fuzz target for libesedb file type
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

#include <stddef.h>
#include <stdint.h>

/* Note that some of the OSS-Fuzz engines use C++
 */
extern "C" {

#include "ossfuzz_libbfio.h"
#include "ossfuzz_libesedb.h"

#if !defined( LIBESEDB_HAVE_BFIO )

/* Checks if a file has an ESE database file signature using a Basic File IO (bfio) handle
 * Returns 1 if true, 0 if not or -1 on error
 */
LIBESEDB_EXTERN \
int libesedb_check_file_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libesedb_error_t **error );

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
	uint16_t utf16_table_name[ 11 ] = {
		'M', 'S', 'y', 's', 'O', 'b', 'j', 'e', 'c', 't', 's'
	};

	libbfio_handle_t *file_io_handle  = NULL;
	libesedb_file_t *file             = NULL;
	libesedb_table_t *table           = NULL;
	uint32_t creation_format_revision = 0;
	uint32_t creation_format_version  = 0;
	uint32_t database_state           = 0;
	uint32_t file_type                = 0;
	uint32_t format_revision          = 0;
	uint32_t format_version           = 0;
	uint32_t page_size                = 0;
	int number_of_tables              = 0;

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
	libesedb_check_file_signature_file_io_handle(
	 file_io_handle,
	 NULL );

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
		goto on_error_libesedb;
	}
	libesedb_file_get_type(
	 file,
	 &file_type,
	 NULL );

	libesedb_file_get_format_version(
	 file,
	 &format_version,
	 &format_revision,
	 NULL );

	libesedb_file_get_creation_format_version(
	 file,
	 &creation_format_version,
	 &creation_format_revision,
	 NULL );

	libesedb_file_get_database_state(
	 file,
	 &database_state,
	 NULL );

	libesedb_file_get_page_size(
	 file,
	 &page_size,
	 NULL );

	libesedb_file_get_number_of_tables(
	 file,
	 &number_of_tables,
	 NULL );

	if( libesedb_file_get_table_by_utf8_name(
	     file,
	     (const uint8_t *) "MSysObjects",
	     11,
	     &table,
	     NULL ) == 1 )
	{
		libesedb_table_free(
		 &table,
		 NULL );
	}
	if( libesedb_file_get_table_by_utf16_name(
	     file,
	     utf16_table_name,
	     11,
	     &table,
	     NULL ) == 1 )
	{
		libesedb_table_free(
		 &table,
		 NULL );
	}
	libesedb_file_signal_abort(
	 file,
	 NULL );

	libesedb_file_close(
	 file,
	 NULL );

on_error_libesedb:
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
