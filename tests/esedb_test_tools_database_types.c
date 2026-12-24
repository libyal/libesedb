/*
 * Database types functions test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "esedb_test_libcdata.h"
#include "esedb_test_libcerror.h"
#include "esedb_test_macros.h"
#include "esedb_test_unused.h"

#include "../esedbtools/database_types.h"

/* Helper to append a table name entry to a libcdata array
 * Returns 1 if successful or -1 on error
 */
static int esedb_test_tools_database_types_append_table_name(
      libcdata_array_t *table_names,
      system_character_t *table_name,
      libcerror_error_t **error )
{
	int table_name_entry_index = 0;

	if( libcdata_array_append_entry(
	     table_names,
	     &table_name_entry_index,
	     (intptr_t *) table_name,
	     error ) != 1 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests the database_type_determine function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_database_type_determine(
     void )
{
	libcdata_array_t *table_names = NULL;
	libcerror_error_t *error      = NULL;
	int database_type             = 0;
	int result                    = 0;

	/* Test error cases
	 */
	result = database_type_determine(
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

	result = database_type_determine(
	          &database_type,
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

	/* Test an empty array of table names
	 */
	result = libcdata_array_initialize(
	          &table_names,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = database_type_determine(
	          &database_type,
	          table_names,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "database_type",
	 database_type,
	 DATABASE_TYPE_UNKNOWN );

	/* Test a table name that does not match any known database type
	 */
	result = esedb_test_tools_database_types_append_table_name(
	          table_names,
	          _SYSTEM_STRING( "NotATable" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = database_type_determine(
	          &database_type,
	          table_names,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "database_type",
	 database_type,
	 DATABASE_TYPE_UNKNOWN );

	/* Test an array with a missing table name entry
	 */
	result = esedb_test_tools_database_types_append_table_name(
	          table_names,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = database_type_determine(
	          &database_type,
	          table_names,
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

	result = libcdata_array_free(
	          &table_names,
	          NULL,
	          NULL );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test Exchange database table names
	 */
	result = libcdata_array_initialize(
	          &table_names,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_tools_database_types_append_table_name(
	          table_names,
	          _SYSTEM_STRING( "Folders" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_tools_database_types_append_table_name(
	          table_names,
	          _SYSTEM_STRING( "Global" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_tools_database_types_append_table_name(
	          table_names,
	          _SYSTEM_STRING( "Mailbox" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = database_type_determine(
	          &database_type,
	          table_names,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "database_type",
	 database_type,
	 DATABASE_TYPE_EXCHANGE );

	result = libcdata_array_free(
	          &table_names,
	          NULL,
	          NULL );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test SRUM database table names
	 */
	result = libcdata_array_initialize(
	          &table_names,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_tools_database_types_append_table_name(
	          table_names,
	          _SYSTEM_STRING( "SruDbIdMapTable" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = database_type_determine(
	          &database_type,
	          table_names,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "database_type",
	 database_type,
	 DATABASE_TYPE_SRUM );

	result = libcdata_array_free(
	          &table_names,
	          NULL,
	          NULL );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test WebCache database table names
	 */
	result = libcdata_array_initialize(
	          &table_names,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_tools_database_types_append_table_name(
	          table_names,
	          _SYSTEM_STRING( "Containers" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_tools_database_types_append_table_name(
	          table_names,
	          _SYSTEM_STRING( "LeakFiles" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = database_type_determine(
	          &database_type,
	          table_names,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "database_type",
	 database_type,
	 DATABASE_TYPE_WEBCACHE );

	result = libcdata_array_free(
	          &table_names,
	          NULL,
	          NULL );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test Windows Search database table names
	 */
	result = libcdata_array_initialize(
	          &table_names,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_tools_database_types_append_table_name(
	          table_names,
	          _SYSTEM_STRING( "SystemIndex_0A" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_tools_database_types_append_table_name(
	          table_names,
	          _SYSTEM_STRING( "SystemIndex_Gthr" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = database_type_determine(
	          &database_type,
	          table_names,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "database_type",
	 database_type,
	 DATABASE_TYPE_WINDOWS_SEARCH );

	result = libcdata_array_free(
	          &table_names,
	          NULL,
	          NULL );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test Windows Security database table names
	 */
	result = libcdata_array_initialize(
	          &table_names,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_tools_database_types_append_table_name(
	          table_names,
	          _SYSTEM_STRING( "SmTblSection" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_tools_database_types_append_table_name(
	          table_names,
	          _SYSTEM_STRING( "SmTblVersion" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = database_type_determine(
	          &database_type,
	          table_names,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "database_type",
	 database_type,
	 DATABASE_TYPE_WINDOWS_SECURITY );

	result = libcdata_array_free(
	          &table_names,
	          NULL,
	          NULL );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test mixed table names where the database type with the
	 * most matching table names is determined
	 */
	result = libcdata_array_initialize(
	          &table_names,
	          0,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_tools_database_types_append_table_name(
	          table_names,
	          _SYSTEM_STRING( "Containers" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_tools_database_types_append_table_name(
	          table_names,
	          _SYSTEM_STRING( "Folders" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_tools_database_types_append_table_name(
	          table_names,
	          _SYSTEM_STRING( "Global" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = esedb_test_tools_database_types_append_table_name(
	          table_names,
	          _SYSTEM_STRING( "Mailbox" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = database_type_determine(
	          &database_type,
	          table_names,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "database_type",
	 database_type,
	 DATABASE_TYPE_EXCHANGE );

	result = libcdata_array_free(
	          &table_names,
	          NULL,
	          NULL );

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
	if( table_names != NULL )
	{
		libcdata_array_free(
		 &table_names,
		 NULL,
		 NULL );
	}
	return( 0 );
}

/* Tests the database_type_descriptions array
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_database_type_descriptions(
     void )
{
	int database_type_index = 0;

	for( database_type_index = 0;
	     database_type_index < NUMBER_OF_DATABASE_TYPES;
	     database_type_index++ )
	{
		ESEDB_TEST_ASSERT_IS_NOT_NULL(
		 "database_type_descriptions",
		 database_type_descriptions[ database_type_index ] );
	}
	return( 1 );

on_error:
	return( 0 );
}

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
	 "database_type_determine",
	 esedb_test_tools_database_type_determine );

	ESEDB_TEST_RUN(
	 "database_type_descriptions",
	 esedb_test_tools_database_type_descriptions );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
