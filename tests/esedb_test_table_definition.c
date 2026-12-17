/*
 * Library table_definition type test program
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
#include <file_stream.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "esedb_test_libcerror.h"
#include "esedb_test_libesedb.h"
#include "esedb_test_macros.h"
#include "esedb_test_memory.h"
#include "esedb_test_unused.h"

#include "../libesedb/libesedb_catalog_definition.h"
#include "../libesedb/libesedb_definitions.h"
#include "../libesedb/libesedb_table_definition.h"

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

/* Tests the libesedb_table_definition_initialize function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_table_definition_initialize(
     void )
{
	libcerror_error_t *error                                = NULL;
	libesedb_catalog_definition_t *table_catalog_definition = NULL;
	libesedb_table_definition_t *table_definition           = NULL;
	int result                                              = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests                         = 3;
	int number_of_memset_fail_tests                         = 1;
	int test_number                                         = 0;
#endif

	/* Initialize test
	 */
	result = libesedb_catalog_definition_initialize(
	          &table_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "table_catalog_definition",
	 table_catalog_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	table_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_TABLE;

	/* Test regular cases
	 */
	result = libesedb_table_definition_initialize(
	          &table_definition,
	          table_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "table_definition",
	 table_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	table_definition->table_catalog_definition = NULL;

	result = libesedb_table_definition_free(
	          &table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table_definition",
	 table_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_table_definition_initialize(
	          NULL,
	          table_catalog_definition,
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

	table_definition = (libesedb_table_definition_t *) 0x12345678UL;

	result = libesedb_table_definition_initialize(
	          &table_definition,
	          table_catalog_definition,
	          &error );

	table_definition = NULL;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libesedb_table_definition_initialize(
	          &table_definition,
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

	table_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_COLUMN;

	result = libesedb_table_definition_initialize(
	          &table_definition,
	          table_catalog_definition,
	          &error );

	table_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_TABLE;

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
		/* Test libesedb_table_definition_initialize with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = libesedb_table_definition_initialize(
		          &table_definition,
		          table_catalog_definition,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( table_definition != NULL )
			{
				table_definition->table_catalog_definition = NULL;

				libesedb_table_definition_free(
				 &table_definition,
				 NULL );
			}
		}
		else
		{
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			ESEDB_TEST_ASSERT_IS_NULL(
			 "table_definition",
			 table_definition );

			ESEDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libesedb_table_definition_initialize with memset failing
		 */
		esedb_test_memset_attempts_before_fail = test_number;

		result = libesedb_table_definition_initialize(
		          &table_definition,
		          table_catalog_definition,
		          &error );

		if( esedb_test_memset_attempts_before_fail != -1 )
		{
			esedb_test_memset_attempts_before_fail = -1;

			if( table_definition != NULL )
			{
				table_definition->table_catalog_definition = NULL;

				libesedb_table_definition_free(
				 &table_definition,
				 NULL );
			}
		}
		else
		{
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			ESEDB_TEST_ASSERT_IS_NULL(
			 "table_definition",
			 table_definition );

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
	result = libesedb_catalog_definition_free(
	          &table_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table_catalog_definition",
	 table_catalog_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( table_definition != NULL )
	{
		table_definition->table_catalog_definition = NULL;

		libesedb_table_definition_free(
		 &table_definition,
		 NULL );
	}
	if( table_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &table_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_table_definition_free function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_table_definition_free(
     void )
{
	libcerror_error_t *error                                     = NULL;
	libesedb_catalog_definition_t *callback_catalog_definition   = NULL;
	libesedb_catalog_definition_t *long_value_catalog_definition = NULL;
	libesedb_catalog_definition_t *table_catalog_definition      = NULL;
	libesedb_table_definition_t *table_definition                = NULL;
	int result                                                   = 0;

	/* Test regular cases with all sub-definitions populated
	 */
	result = libesedb_catalog_definition_initialize(
	          &table_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	table_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_TABLE;

	result = libesedb_table_definition_initialize(
	          &table_definition,
	          table_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	table_catalog_definition = NULL;

	result = libesedb_catalog_definition_initialize(
	          &long_value_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	long_value_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_LONG_VALUE;

	result = libesedb_table_definition_set_long_value_catalog_definition(
	          table_definition,
	          long_value_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	long_value_catalog_definition = NULL;

	result = libesedb_catalog_definition_initialize(
	          &callback_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	callback_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_CALLBACK;

	result = libesedb_table_definition_set_callback_catalog_definition(
	          table_definition,
	          callback_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	callback_catalog_definition = NULL;

	result = libesedb_table_definition_free(
	          &table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table_definition",
	 table_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_table_definition_free(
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
	if( callback_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &callback_catalog_definition,
		 NULL );
	}
	if( long_value_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &long_value_catalog_definition,
		 NULL );
	}
	if( table_definition != NULL )
	{
		libesedb_table_definition_free(
		 &table_definition,
		 NULL );
	}
	if( table_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &table_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_table_definition_set_long_value_catalog_definition function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_table_definition_set_long_value_catalog_definition(
     void )
{
	libcerror_error_t *error                                     = NULL;
	libesedb_catalog_definition_t *long_value_catalog_definition = NULL;
	libesedb_catalog_definition_t *table_catalog_definition      = NULL;
	libesedb_table_definition_t *table_definition                = NULL;
	int result                                                   = 0;

	/* Initialize test
	 */
	result = libesedb_catalog_definition_initialize(
	          &table_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	table_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_TABLE;

	result = libesedb_table_definition_initialize(
	          &table_definition,
	          table_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	table_catalog_definition = NULL;

	result = libesedb_catalog_definition_initialize(
	          &long_value_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	long_value_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_LONG_VALUE;

	/* Test error cases before setting
	 */
	result = libesedb_table_definition_set_long_value_catalog_definition(
	          NULL,
	          long_value_catalog_definition,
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

	result = libesedb_table_definition_set_long_value_catalog_definition(
	          table_definition,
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

	long_value_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_COLUMN;

	result = libesedb_table_definition_set_long_value_catalog_definition(
	          table_definition,
	          long_value_catalog_definition,
	          &error );

	long_value_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_LONG_VALUE;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = libesedb_table_definition_set_long_value_catalog_definition(
	          table_definition,
	          long_value_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test setting when already set
	 */
	result = libesedb_table_definition_set_long_value_catalog_definition(
	          table_definition,
	          long_value_catalog_definition,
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

	long_value_catalog_definition = NULL;

	/* Clean up
	 */
	result = libesedb_table_definition_free(
	          &table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table_definition",
	 table_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( long_value_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &long_value_catalog_definition,
		 NULL );
	}
	if( table_definition != NULL )
	{
		libesedb_table_definition_free(
		 &table_definition,
		 NULL );
	}
	if( table_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &table_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_table_definition_set_callback_catalog_definition function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_table_definition_set_callback_catalog_definition(
     void )
{
	libcerror_error_t *error                                   = NULL;
	libesedb_catalog_definition_t *callback_catalog_definition = NULL;
	libesedb_catalog_definition_t *table_catalog_definition    = NULL;
	libesedb_table_definition_t *table_definition              = NULL;
	int result                                                 = 0;

	/* Initialize test
	 */
	result = libesedb_catalog_definition_initialize(
	          &table_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	table_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_TABLE;

	result = libesedb_table_definition_initialize(
	          &table_definition,
	          table_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	table_catalog_definition = NULL;

	result = libesedb_catalog_definition_initialize(
	          &callback_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	callback_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_CALLBACK;

	/* Test error cases before setting
	 */
	result = libesedb_table_definition_set_callback_catalog_definition(
	          NULL,
	          callback_catalog_definition,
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

	result = libesedb_table_definition_set_callback_catalog_definition(
	          table_definition,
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

	callback_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_COLUMN;

	result = libesedb_table_definition_set_callback_catalog_definition(
	          table_definition,
	          callback_catalog_definition,
	          &error );

	callback_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_CALLBACK;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = libesedb_table_definition_set_callback_catalog_definition(
	          table_definition,
	          callback_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test setting when already set
	 */
	result = libesedb_table_definition_set_callback_catalog_definition(
	          table_definition,
	          callback_catalog_definition,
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

	callback_catalog_definition = NULL;

	/* Clean up
	 */
	result = libesedb_table_definition_free(
	          &table_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table_definition",
	 table_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( callback_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &callback_catalog_definition,
		 NULL );
	}
	if( table_definition != NULL )
	{
		libesedb_table_definition_free(
		 &table_definition,
		 NULL );
	}
	if( table_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &table_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_table_definition column catalog definition functions
 * Returns 1 if successful or 0 if not
 */
int esedb_test_table_definition_column_catalog_definitions(
     void )
{
	libcerror_error_t *error                                 = NULL;
	libesedb_catalog_definition_t *column_catalog_definition = NULL;
	libesedb_catalog_definition_t *retrieved_definition      = NULL;
	libesedb_catalog_definition_t *table_catalog_definition  = NULL;
	libesedb_table_definition_t *table_definition            = NULL;
	int number_of_definitions                                = 0;
	int result                                               = 0;

	/* Initialize test
	 */
	result = libesedb_catalog_definition_initialize(
	          &table_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	table_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_TABLE;

	result = libesedb_table_definition_initialize(
	          &table_definition,
	          table_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	table_catalog_definition = NULL;

	result = libesedb_catalog_definition_initialize(
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	column_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_COLUMN;

	/* Test regular cases
	 */
	result = libesedb_table_definition_get_number_of_column_catalog_definitions(
	          table_definition,
	          &number_of_definitions,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_definitions",
	 number_of_definitions,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_table_definition_append_column_catalog_definition(
	          table_definition,
	          column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	column_catalog_definition = NULL;

	result = libesedb_table_definition_get_number_of_column_catalog_definitions(
	          table_definition,
	          &number_of_definitions,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_definitions",
	 number_of_definitions,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_table_definition_get_column_catalog_definition_by_index(
	          table_definition,
	          0,
	          &retrieved_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "retrieved_definition",
	 retrieved_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_table_definition_get_number_of_column_catalog_definitions(
	          NULL,
	          &number_of_definitions,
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

	result = libesedb_table_definition_get_number_of_column_catalog_definitions(
	          table_definition,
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

	result = libesedb_table_definition_get_column_catalog_definition_by_index(
	          NULL,
	          0,
	          &retrieved_definition,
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

	result = libesedb_table_definition_get_column_catalog_definition_by_index(
	          table_definition,
	          -1,
	          &retrieved_definition,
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

	result = libesedb_table_definition_get_column_catalog_definition_by_index(
	          table_definition,
	          1,
	          &retrieved_definition,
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

	result = libesedb_table_definition_append_column_catalog_definition(
	          NULL,
	          retrieved_definition,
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

	result = libesedb_table_definition_append_column_catalog_definition(
	          table_definition,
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

	result = libesedb_catalog_definition_initialize(
	          &column_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	column_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_INDEX;

	result = libesedb_table_definition_append_column_catalog_definition(
	          table_definition,
	          column_catalog_definition,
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

	/* Clean up
	 */
	result = libesedb_catalog_definition_free(
	          &column_catalog_definition,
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

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table_definition",
	 table_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( column_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &column_catalog_definition,
		 NULL );
	}
	if( table_definition != NULL )
	{
		libesedb_table_definition_free(
		 &table_definition,
		 NULL );
	}
	if( table_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &table_catalog_definition,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_table_definition index catalog definition functions
 * Returns 1 if successful or 0 if not
 */
int esedb_test_table_definition_index_catalog_definitions(
     void )
{
	libcerror_error_t *error                                = NULL;
	libesedb_catalog_definition_t *index_catalog_definition = NULL;
	libesedb_catalog_definition_t *retrieved_definition     = NULL;
	libesedb_catalog_definition_t *table_catalog_definition = NULL;
	libesedb_table_definition_t *table_definition           = NULL;
	int number_of_definitions                               = 0;
	int result                                              = 0;

	/* Initialize test
	 */
	result = libesedb_catalog_definition_initialize(
	          &table_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	table_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_TABLE;

	result = libesedb_table_definition_initialize(
	          &table_definition,
	          table_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	table_catalog_definition = NULL;

	result = libesedb_catalog_definition_initialize(
	          &index_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	index_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_INDEX;

	/* Test regular cases
	 */
	result = libesedb_table_definition_get_number_of_index_catalog_definitions(
	          table_definition,
	          &number_of_definitions,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_definitions",
	 number_of_definitions,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_table_definition_append_index_catalog_definition(
	          table_definition,
	          index_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	index_catalog_definition = NULL;

	result = libesedb_table_definition_get_number_of_index_catalog_definitions(
	          table_definition,
	          &number_of_definitions,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "number_of_definitions",
	 number_of_definitions,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_table_definition_get_index_catalog_definition_by_index(
	          table_definition,
	          0,
	          &retrieved_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "retrieved_definition",
	 retrieved_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_table_definition_get_number_of_index_catalog_definitions(
	          NULL,
	          &number_of_definitions,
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

	result = libesedb_table_definition_get_number_of_index_catalog_definitions(
	          table_definition,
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

	result = libesedb_table_definition_get_index_catalog_definition_by_index(
	          NULL,
	          0,
	          &retrieved_definition,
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

	result = libesedb_table_definition_get_index_catalog_definition_by_index(
	          table_definition,
	          -1,
	          &retrieved_definition,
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

	result = libesedb_table_definition_get_index_catalog_definition_by_index(
	          table_definition,
	          1,
	          &retrieved_definition,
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

	result = libesedb_table_definition_append_index_catalog_definition(
	          NULL,
	          retrieved_definition,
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

	result = libesedb_table_definition_append_index_catalog_definition(
	          table_definition,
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

	result = libesedb_catalog_definition_initialize(
	          &index_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	index_catalog_definition->type = LIBESEDB_CATALOG_DEFINITION_TYPE_COLUMN;

	result = libesedb_table_definition_append_index_catalog_definition(
	          table_definition,
	          index_catalog_definition,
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

	/* Clean up
	 */
	result = libesedb_catalog_definition_free(
	          &index_catalog_definition,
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

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table_definition",
	 table_definition );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( index_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &index_catalog_definition,
		 NULL );
	}
	if( table_definition != NULL )
	{
		libesedb_table_definition_free(
		 &table_definition,
		 NULL );
	}
	if( table_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &table_catalog_definition,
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
	 "libesedb_table_definition_initialize",
	 esedb_test_table_definition_initialize );

	ESEDB_TEST_RUN(
	 "libesedb_table_definition_free",
	 esedb_test_table_definition_free );

	ESEDB_TEST_RUN(
	 "libesedb_table_definition_set_long_value_catalog_definition",
	 esedb_test_table_definition_set_long_value_catalog_definition );

	ESEDB_TEST_RUN(
	 "libesedb_table_definition_set_callback_catalog_definition",
	 esedb_test_table_definition_set_callback_catalog_definition );

	ESEDB_TEST_RUN(
	 "libesedb_table_definition_column_catalog_definitions",
	 esedb_test_table_definition_column_catalog_definitions );

	ESEDB_TEST_RUN(
	 "libesedb_table_definition_index_catalog_definitions",
	 esedb_test_table_definition_index_catalog_definitions );

#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
