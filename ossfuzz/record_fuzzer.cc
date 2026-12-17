/*
 * OSS-Fuzz target for libesedb record type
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
	uint8_t utf8_column_name[ 128 ];
	uint16_t utf16_column_name[ 128 ];
	uint8_t value_data[ 4096 ];
	uint16_t utf16_value_string[ 2048 ];

	libbfio_handle_t *file_io_handle      = NULL;
	libesedb_file_t *file                 = NULL;
	libesedb_long_value_t *long_value     = NULL;
	libesedb_multi_value_t *multi_value   = NULL;
	libesedb_record_t *record             = NULL;
	libesedb_table_t *table               = NULL;
	size64_t long_value_data_size         = 0;
	size_t binary_data_size               = 0;
	size_t data_segment_size              = 0;
	size_t utf8_column_name_size          = 0;
	size_t utf8_string_size               = 0;
	size_t utf16_column_name_size         = 0;
	size_t utf16_string_size              = 0;
	size_t value_data_size                = 0;
	double value_floating_point_64bit     = 0.0;
	float value_floating_point_32bit      = 0.0f;
	uint64_t value_64bit                  = 0;
	uint32_t column_identifier            = 0;
	uint32_t column_type                  = 0;
	uint32_t multi_value_column_type      = 0;
	uint32_t value_32bit                  = 0;
	uint16_t value_16bit                  = 0;
	uint8_t value_8bit                    = 0;
	uint8_t value_boolean                 = 0;
	uint8_t value_data_flags              = 0;
	int data_segment_index                = 0;
	int multi_value_index                 = 0;
	int number_of_data_segments           = 0;
	int number_of_multi_values            = 0;
	int number_of_records                 = 0;
	int number_of_tables                  = 0;
	int number_of_values                  = 0;
	int record_index                      = 0;
	int table_index                       = 0;
	int value_index                       = 0;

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
		if( libesedb_table_get_number_of_records(
		     table,
		     &number_of_records,
		     NULL ) != 1 )
		{
			libesedb_table_free(
			 &table,
			 NULL );

			continue;
		}
		for( record_index = 0;
		     ( record_index < number_of_records ) && ( record_index < 16 );
		     record_index++ )
		{
			if( libesedb_table_get_record(
			     table,
			     record_index,
			     &record,
			     NULL ) != 1 )
			{
				continue;
			}
			if( libesedb_record_get_number_of_values(
			     record,
			     &number_of_values,
			     NULL ) != 1 )
			{
				libesedb_record_free(
				 &record,
				 NULL );

				continue;
			}
			for( value_index = 0;
			     ( value_index < number_of_values ) && ( value_index < 32 );
			     value_index++ )
			{
				libesedb_record_get_column_identifier(
				 record,
				 value_index,
				 &column_identifier,
				 NULL );

				column_type = 0;

				libesedb_record_get_column_type(
				 record,
				 value_index,
				 &column_type,
				 NULL );

				if( ( libesedb_record_get_utf8_column_name_size(
				       record,
				       value_index,
				       &utf8_column_name_size,
				       NULL ) == 1 )
				 && ( utf8_column_name_size > 0 )
				 && ( utf8_column_name_size <= 128 ) )
				{
					libesedb_record_get_utf8_column_name(
					 record,
					 value_index,
					 utf8_column_name,
					 128,
					 NULL );
				}
				if( ( libesedb_record_get_utf16_column_name_size(
				       record,
				       value_index,
				       &utf16_column_name_size,
				       NULL ) == 1 )
				 && ( utf16_column_name_size > 0 )
				 && ( utf16_column_name_size <= 128 ) )
				{
					libesedb_record_get_utf16_column_name(
					 record,
					 value_index,
					 utf16_column_name,
					 128,
					 NULL );
				}
				if( ( libesedb_record_get_value_data_size(
				       record,
				       value_index,
				       &value_data_size,
				       NULL ) == 1 )
				 && ( value_data_size > 0 )
				 && ( value_data_size <= 4096 ) )
				{
					libesedb_record_get_value_data(
					 record,
					 value_index,
					 value_data,
					 4096,
					 NULL );
				}
				libesedb_record_get_value_data_flags(
				 record,
				 value_index,
				 &value_data_flags,
				 NULL );

				libesedb_record_is_long_value(
				 record,
				 value_index,
				 NULL );

				libesedb_record_is_multi_value(
				 record,
				 value_index,
				 NULL );

				if( libesedb_record_get_long_value(
				     record,
				     value_index,
				     &long_value,
				     NULL ) == 1 )
				{
					if( ( libesedb_long_value_get_data_size(
					       long_value,
					       &long_value_data_size,
					       NULL ) == 1 )
					 && ( long_value_data_size > 0 )
					 && ( long_value_data_size <= 4096 ) )
					{
						libesedb_long_value_get_data(
						 long_value,
						 value_data,
						 4096,
						 NULL );
					}
					if( libesedb_long_value_get_number_of_data_segments(
					     long_value,
					     &number_of_data_segments,
					     NULL ) == 1 )
					{
						for( data_segment_index = 0;
						     ( data_segment_index < number_of_data_segments ) && ( data_segment_index < 8 );
						     data_segment_index++ )
						{
							if( ( libesedb_long_value_get_data_segment_size(
							       long_value,
							       data_segment_index,
							       &data_segment_size,
							       NULL ) == 1 )
							 && ( data_segment_size > 0 )
							 && ( data_segment_size <= 4096 ) )
							{
								libesedb_long_value_get_data_segment(
								 long_value,
								 data_segment_index,
								 value_data,
								 4096,
								 NULL );
							}
						}
					}
					if( ( libesedb_long_value_get_utf8_string_size(
					       long_value,
					       &utf8_string_size,
					       NULL ) == 1 )
					 && ( utf8_string_size > 0 )
					 && ( utf8_string_size <= 4096 ) )
					{
						libesedb_long_value_get_utf8_string(
						 long_value,
						 value_data,
						 4096,
						 NULL );
					}
					if( ( libesedb_long_value_get_utf16_string_size(
					       long_value,
					       &utf16_string_size,
					       NULL ) == 1 )
					 && ( utf16_string_size > 0 )
					 && ( utf16_string_size <= 2048 ) )
					{
						libesedb_long_value_get_utf16_string(
						 long_value,
						 utf16_value_string,
						 2048,
						 NULL );
					}
					libesedb_long_value_free(
					 &long_value,
					 NULL );
				}
				if( libesedb_record_get_multi_value(
				     record,
				     value_index,
				     &multi_value,
				     NULL ) == 1 )
				{
					multi_value_column_type = 0;

					libesedb_multi_value_get_column_type(
					 multi_value,
					 &multi_value_column_type,
					 NULL );

					if( libesedb_multi_value_get_number_of_values(
					     multi_value,
					     &number_of_multi_values,
					     NULL ) == 1 )
					{
						for( multi_value_index = 0;
						     ( multi_value_index < number_of_multi_values ) && ( multi_value_index < 16 );
						     multi_value_index++ )
						{
							if( ( libesedb_multi_value_get_value_data_size(
							       multi_value,
							       multi_value_index,
							       &value_data_size,
							       NULL ) == 1 )
							 && ( value_data_size > 0 )
							 && ( value_data_size <= 4096 ) )
							{
								libesedb_multi_value_get_value_data(
								 multi_value,
								 multi_value_index,
								 value_data,
								 4096,
								 NULL );
							}
							switch( multi_value_column_type )
							{
								case LIBESEDB_COLUMN_TYPE_INTEGER_8BIT_UNSIGNED:
									libesedb_multi_value_get_value_8bit(
									 multi_value,
									 multi_value_index,
									 &value_8bit,
									 NULL );
									break;

								case LIBESEDB_COLUMN_TYPE_INTEGER_16BIT_SIGNED:
								case LIBESEDB_COLUMN_TYPE_INTEGER_16BIT_UNSIGNED:
									libesedb_multi_value_get_value_16bit(
									 multi_value,
									 multi_value_index,
									 &value_16bit,
									 NULL );
									break;

								case LIBESEDB_COLUMN_TYPE_INTEGER_32BIT_SIGNED:
								case LIBESEDB_COLUMN_TYPE_INTEGER_32BIT_UNSIGNED:
									libesedb_multi_value_get_value_32bit(
									 multi_value,
									 multi_value_index,
									 &value_32bit,
									 NULL );
									break;

								case LIBESEDB_COLUMN_TYPE_CURRENCY:
								case LIBESEDB_COLUMN_TYPE_INTEGER_64BIT_SIGNED:
									libesedb_multi_value_get_value_64bit(
									 multi_value,
									 multi_value_index,
									 &value_64bit,
									 NULL );
									break;

								case LIBESEDB_COLUMN_TYPE_FLOAT_32BIT:
									libesedb_multi_value_get_value_floating_point_32bit(
									 multi_value,
									 multi_value_index,
									 &value_floating_point_32bit,
									 NULL );
									break;

								case LIBESEDB_COLUMN_TYPE_DOUBLE_64BIT:
									libesedb_multi_value_get_value_floating_point_64bit(
									 multi_value,
									 multi_value_index,
									 &value_floating_point_64bit,
									 NULL );
									break;

								case LIBESEDB_COLUMN_TYPE_DATE_TIME:
									libesedb_multi_value_get_value_filetime(
									 multi_value,
									 multi_value_index,
									 &value_64bit,
									 NULL );
									break;

								case LIBESEDB_COLUMN_TYPE_TEXT:
								case LIBESEDB_COLUMN_TYPE_LARGE_TEXT:
									if( ( libesedb_multi_value_get_value_utf8_string_size(
									       multi_value,
									       multi_value_index,
									       &utf8_string_size,
									       NULL ) == 1 )
									 && ( utf8_string_size > 0 )
									 && ( utf8_string_size <= 4096 ) )
									{
										libesedb_multi_value_get_value_utf8_string(
										 multi_value,
										 multi_value_index,
										 value_data,
										 4096,
										 NULL );
									}
									if( ( libesedb_multi_value_get_value_utf16_string_size(
									       multi_value,
									       multi_value_index,
									       &utf16_string_size,
									       NULL ) == 1 )
									 && ( utf16_string_size > 0 )
									 && ( utf16_string_size <= 2048 ) )
									{
										libesedb_multi_value_get_value_utf16_string(
										 multi_value,
										 multi_value_index,
										 utf16_value_string,
										 2048,
										 NULL );
									}
									break;

								case LIBESEDB_COLUMN_TYPE_BINARY_DATA:
								case LIBESEDB_COLUMN_TYPE_LARGE_BINARY_DATA:
								case LIBESEDB_COLUMN_TYPE_SUPER_LARGE_VALUE:
								case LIBESEDB_COLUMN_TYPE_GUID:
									if( ( libesedb_multi_value_get_value_binary_data_size(
									       multi_value,
									       multi_value_index,
									       &binary_data_size,
									       NULL ) == 1 )
									 && ( binary_data_size > 0 )
									 && ( binary_data_size <= 4096 ) )
									{
										libesedb_multi_value_get_value_binary_data(
										 multi_value,
										 multi_value_index,
										 value_data,
										 4096,
										 NULL );
									}
									break;

								default:
									break;
							}
						}
					}
					libesedb_multi_value_free(
					 &multi_value,
					 NULL );
				}
				switch( column_type )
				{
					case LIBESEDB_COLUMN_TYPE_BOOLEAN:
						libesedb_record_get_value_boolean(
						 record,
						 value_index,
						 &value_boolean,
						 NULL );
						break;

					case LIBESEDB_COLUMN_TYPE_INTEGER_8BIT_UNSIGNED:
						libesedb_record_get_value_8bit(
						 record,
						 value_index,
						 &value_8bit,
						 NULL );
						break;

					case LIBESEDB_COLUMN_TYPE_INTEGER_16BIT_SIGNED:
					case LIBESEDB_COLUMN_TYPE_INTEGER_16BIT_UNSIGNED:
						libesedb_record_get_value_16bit(
						 record,
						 value_index,
						 &value_16bit,
						 NULL );
						break;

					case LIBESEDB_COLUMN_TYPE_INTEGER_32BIT_SIGNED:
					case LIBESEDB_COLUMN_TYPE_INTEGER_32BIT_UNSIGNED:
						libesedb_record_get_value_32bit(
						 record,
						 value_index,
						 &value_32bit,
						 NULL );
						break;

					case LIBESEDB_COLUMN_TYPE_CURRENCY:
					case LIBESEDB_COLUMN_TYPE_INTEGER_64BIT_SIGNED:
						libesedb_record_get_value_64bit(
						 record,
						 value_index,
						 &value_64bit,
						 NULL );
						break;

					case LIBESEDB_COLUMN_TYPE_DATE_TIME:
						libesedb_record_get_value_filetime(
						 record,
						 value_index,
						 &value_64bit,
						 NULL );
						break;

					case LIBESEDB_COLUMN_TYPE_FLOAT_32BIT:
						libesedb_record_get_value_floating_point_32bit(
						 record,
						 value_index,
						 &value_floating_point_32bit,
						 NULL );
						break;

					case LIBESEDB_COLUMN_TYPE_DOUBLE_64BIT:
						libesedb_record_get_value_floating_point_64bit(
						 record,
						 value_index,
						 &value_floating_point_64bit,
						 NULL );
						break;

					case LIBESEDB_COLUMN_TYPE_TEXT:
					case LIBESEDB_COLUMN_TYPE_LARGE_TEXT:
						if( ( libesedb_record_get_value_utf8_string_size(
						       record,
						       value_index,
						       &utf8_string_size,
						       NULL ) == 1 )
						 && ( utf8_string_size > 0 )
						 && ( utf8_string_size <= 4096 ) )
						{
							libesedb_record_get_value_utf8_string(
							 record,
							 value_index,
							 value_data,
							 4096,
							 NULL );
						}
						if( ( libesedb_record_get_value_utf16_string_size(
						       record,
						       value_index,
						       &utf16_string_size,
						       NULL ) == 1 )
						 && ( utf16_string_size > 0 )
						 && ( utf16_string_size <= 2048 ) )
						{
							libesedb_record_get_value_utf16_string(
							 record,
							 value_index,
							 utf16_value_string,
							 2048,
							 NULL );
						}
						break;

					case LIBESEDB_COLUMN_TYPE_BINARY_DATA:
					case LIBESEDB_COLUMN_TYPE_LARGE_BINARY_DATA:
					case LIBESEDB_COLUMN_TYPE_SUPER_LARGE_VALUE:
					case LIBESEDB_COLUMN_TYPE_GUID:
						if( ( libesedb_record_get_value_binary_data_size(
						       record,
						       value_index,
						       &binary_data_size,
						       NULL ) == 1 )
						 && ( binary_data_size > 0 )
						 && ( binary_data_size <= 4096 ) )
						{
							libesedb_record_get_value_binary_data(
							 record,
							 value_index,
							 value_data,
							 4096,
							 NULL );
						}
						break;

					default:
						break;
				}
			}
			libesedb_record_free(
			 &record,
			 NULL );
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
