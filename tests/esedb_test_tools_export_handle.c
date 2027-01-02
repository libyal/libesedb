/*
 * Tools export_handle type test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "esedb_test_functions.h"
#include "esedb_test_libbfio.h"
#include "esedb_test_libcerror.h"
#include "esedb_test_libclocale.h"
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
#include "../libesedb/libesedb_table.h"
#include "../libesedb/libesedb_table_definition.h"

#include "../esedbtools/database_types.h"
#include "../esedbtools/esedbtools_libcfile.h"
#include "../esedbtools/esedbtools_libcpath.h"
#include "../esedbtools/export.h"
#include "../esedbtools/export_handle.h"

/* Tests the export_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_initialize(
     void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = export_handle_initialize(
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

	export_handle = (export_handle_t *) 0x12345678UL;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	export_handle = NULL;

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
		/* Test export_handle_initialize with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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
			 "export_handle",
			 export_handle );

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
		/* Test export_handle_initialize with memset failing
		 */
		esedb_test_memset_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( esedb_test_memset_attempts_before_fail != -1 )
		{
			esedb_test_memset_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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
			 "export_handle",
			 export_handle );

			ESEDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_free function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = export_handle_free(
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

/* Tests the export_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_signal_abort(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_signal_abort(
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case
	 */
	result = export_handle_signal_abort(
	          export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "abort",
	 export_handle->abort,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_export_mode function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_set_export_mode(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_set_export_mode(
	          NULL,
	          _SYSTEM_STRING( "all" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_mode(
	          export_handle,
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

	/* Test regular cases
	 */
	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "all" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "export_mode",
	 (int) export_handle->export_mode,
	 EXPORT_MODE_ALL );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "tables" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "export_mode",
	 (int) export_handle->export_mode,
	 EXPORT_MODE_TABLES );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test case with an unsupporteded export mode
	 */
	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "unsupporteded" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_set_ascii_codepage(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "ascii" ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case
	 */
	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "ascii" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 export_handle->ascii_codepage,
	 LIBCLOCALE_CODEPAGE_ASCII );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test case with an unsupporteded codepage string
	 */
	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "unsupporteded" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "ascii_codepage",
	 export_handle->ascii_codepage,
	 LIBESEDB_CODEPAGE_WINDOWS_1252 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_target_path function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_set_target_path(
     void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test error cases
	 */
	result = export_handle_set_target_path(
	          NULL,
	          _SYSTEM_STRING( "." ),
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_target_path(
	          export_handle,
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

	/* Test regular case
	 */
	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "target_path",
	 export_handle->target_path );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test overwriting existing target path
	 */
	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "test_target" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "target_path",
	 export_handle->target_path );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_ESEDB_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_set_target_path(
		          export_handle,
		          _SYSTEM_STRING( "test_target2" ),
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_export_path function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_set_export_path(
     void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	system_character_t *export_path = NULL;
	size_t export_path_size         = 0;
	int result                      = 0;

	/* Test error cases
	 */
	result = export_handle_set_export_path(
	          NULL,
	          _SYSTEM_STRING( "." ),
	          1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_path(
	          export_handle,
	          NULL,
	          1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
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

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          NULL,
	          7,
	          &export_path,
	          &export_path_size,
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

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          NULL,
	          &export_path_size,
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

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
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

	/* Test regular case
	 */
	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_path",
	 export_path );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test overwriting an existing export path
	 */
	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "test" ),
	          4,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_path",
	 export_path );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 export_path );

	export_path      = NULL;
	export_path_size = 0;

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_path != NULL )
	{
		memory_free(
		 export_path );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_create_items_export_path function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_create_items_export_path(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_create_items_export_path(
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: no target path set
	 */
	result = export_handle_create_items_export_path(
	          export_handle,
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_open and export_handle_close functions
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_open_close(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_open(
	          NULL,
	          _SYSTEM_STRING( "nonexistent" ),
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

	result = export_handle_close(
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: open a file that does not exist
	 */
	result = export_handle_open(
	          export_handle,
	          _SYSTEM_STRING( "nonexistent" ),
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

	/* Test error case: close a file that was not opened
	 */
	result = export_handle_close(
	          export_handle,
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
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_create_item_filename function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_create_item_filename(
     void )
{
	export_handle_t *export_handle    = NULL;
	libcerror_error_t *error          = NULL;
	system_character_t *item_filename = NULL;
	size_t item_filename_size         = 0;
	int result                        = 0;

	/* Test error cases
	 */
	result = export_handle_create_item_filename(
	          NULL,
	          0,
	          _SYSTEM_STRING( "item" ),
	          4,
	          &item_filename,
	          &item_filename_size,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_create_item_filename(
	          export_handle,
	          0,
	          NULL,
	          4,
	          &item_filename,
	          &item_filename_size,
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

	result = export_handle_create_item_filename(
	          export_handle,
	          0,
	          _SYSTEM_STRING( "item" ),
	          4,
	          NULL,
	          &item_filename_size,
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

	result = export_handle_create_item_filename(
	          export_handle,
	          0,
	          _SYSTEM_STRING( "item" ),
	          4,
	          &item_filename,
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

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( item_filename != NULL )
	{
		memory_free(
		 item_filename );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_create_text_item_file function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_create_text_item_file(
     void )
{
	FILE *item_file_stream         = NULL;
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_create_text_item_file(
	          NULL,
	          _SYSTEM_STRING( "item.txt" ),
	          8,
	          _SYSTEM_STRING( "." ),
	          1,
	          &item_file_stream,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_create_text_item_file(
	          export_handle,
	          _SYSTEM_STRING( "item.txt" ),
	          8,
	          _SYSTEM_STRING( "." ),
	          1,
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

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( item_file_stream != NULL )
	{
		fclose(
		 item_file_stream );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_export_table function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_export_table(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_export_table(
	          NULL,
	          0,
	          NULL,
	          0,
	          _SYSTEM_STRING( "table" ),
	          5,
	          _SYSTEM_STRING( "." ),
	          1,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_table(
	          export_handle,
	          0,
	          NULL,
	          0,
	          _SYSTEM_STRING( "table" ),
	          5,
	          _SYSTEM_STRING( "." ),
	          1,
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

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_export_indexes function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_export_indexes(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_export_indexes(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "table" ),
	          5,
	          _SYSTEM_STRING( "." ),
	          1,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_indexes(
	          export_handle,
	          NULL,
	          _SYSTEM_STRING( "table" ),
	          5,
	          _SYSTEM_STRING( "." ),
	          1,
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

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_export_index function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_export_index(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_export_index(
	          NULL,
	          NULL,
	          0,
	          _SYSTEM_STRING( "index" ),
	          5,
	          _SYSTEM_STRING( "." ),
	          1,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_index(
	          export_handle,
	          NULL,
	          0,
	          _SYSTEM_STRING( "index" ),
	          5,
	          _SYSTEM_STRING( "." ),
	          1,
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

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_export_record functions
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_export_record(
     void )
{
#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )
	uint8_t image_data[ 16384 ];
#endif

	libcerror_error_t *error                      = NULL;
	int result                                    = 0;

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )
	FILE *record_file_stream                      = NULL;
	libbfio_handle_t *file_io_handle              = NULL;
	libesedb_catalog_definition_t *col17_def      = NULL;
	libesedb_catalog_definition_t *col18_def      = NULL;
	libesedb_data_definition_t *data_definition   = NULL;
	libesedb_io_handle_t *io_handle               = NULL;
	libesedb_long_value_t *long_value             = NULL;
	libesedb_page_tree_t *long_values_page_tree   = NULL;
	libesedb_page_tree_t *table_page_tree         = NULL;
	libesedb_record_t *record                     = NULL;
	libesedb_table_definition_t *table_definition = NULL;
	libfcache_cache_t *pages_cache                = NULL;
	libfdata_vector_t *pages_vector               = NULL;
	uint8_t *long_value_data                      = NULL;
	size_t long_value_data_size                   = 0;
	int segment_index                             = 0;
	int value_entry                               = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests               = 2;
	int test_number                               = 0;
#endif
#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

	/* Test error cases
	 */
	result = export_handle_export_record(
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

	result = export_handle_export_record_value(
	          NULL,
	          0,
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

	result = export_handle_export_basic_record_value(
	          NULL,
	          0,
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

	result = export_handle_export_long_record_value(
	          NULL,
	          0,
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

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

	/* Build synthetic record and test regular and error paths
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

	/* Test export_handle_export_record (all 20 columns including long & multi values)
	 */
	result = export_handle_export_record(
	          record,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_record(
	          record,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test export_handle_export_record_value and basic_record_value error cases
	 */
	result = export_handle_export_record_value(
	          record,
	          0,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_record_value(
	          record,
	          -1,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_basic_record_value(
	          record,
	          0,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_basic_record_value(
	          record,
	          -1,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	for( value_entry = 0;
	     value_entry < 17;
	     value_entry++ )
	{
		result = export_handle_export_basic_record_value(
		          record,
		          value_entry,
		          record_file_stream,
		          NULL,
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test export_handle_export_long_record_value (binary, text, non-long-value error, NULL stream)
	 */
	result = export_handle_export_long_record_value(
	          record,
	          17,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_definition_get_column_catalog_definition_by_index(
	          table_definition,
	          17,
	          &col17_def,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	col17_def->column_type = LIBESEDB_COLUMN_TYPE_LARGE_TEXT;
	col17_def->codepage    = LIBESEDB_CODEPAGE_WINDOWS_1252;

	result = export_handle_export_long_record_value(
	          record,
	          17,
	          record_file_stream,
	          NULL,
	          &error );

	col17_def->column_type = LIBESEDB_COLUMN_TYPE_LARGE_BINARY_DATA;
	col17_def->codepage    = 0;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_long_record_value(
	          record,
	          14,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_long_record_value(
	          record,
	          17,
	          NULL,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_long_record_value(
	          record,
	          -1,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test export_handle_export_record_value with unknown column type (col 14 as 99)
	 */
	result = libesedb_table_definition_get_column_catalog_definition_by_index(
	          table_definition,
	          14,
	          &col18_def,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	col18_def->column_type = 99;

	result = export_handle_export_record_value(
	          record,
	          14,
	          record_file_stream,
	          NULL,
	          &error );

	col18_def->column_type = LIBESEDB_COLUMN_TYPE_BINARY_DATA;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test export_handle_export_record_value with binary multi-value (col 18 as BINARY_DATA)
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

	result = export_handle_export_record_value(
	          record,
	          18,
	          record_file_stream,
	          NULL,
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

		result = export_handle_export_record_value(
		          record,
		          18,
		          record_file_stream,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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

	col18_def->column_type = LIBESEDB_COLUMN_TYPE_TEXT;

	/* Test export_handle_export_basic_record_value with non-basic flags (col 17 LONG_VALUE)
	 */
	result = export_handle_export_basic_record_value(
	          record,
	          17,
	          record_file_stream,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test export_filetime, export_floatingtime, and export_get_compressed_long_value_data
	 */
	result = export_filetime(
	          NULL,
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

	result = export_filetime(
	          record,
	          6,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_filetime(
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

	result = export_filetime(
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

	result = export_filetime(
	          record,
	          6,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_floatingtime(
	          NULL,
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

	result = export_floatingtime(
	          record,
	          8,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_floatingtime(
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

	result = export_floatingtime(
	          record,
	          8,
	          _BYTE_STREAM_ENDIAN_LITTLE,
	          record_file_stream,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_get_compressed_long_value_data(
	          NULL,
	          &long_value_data,
	          &long_value_data_size,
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
	          &long_value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_get_compressed_long_value_data(
	          long_value,
	          NULL,
	          &long_value_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_get_compressed_long_value_data(
	          long_value,
	          &long_value_data,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_get_compressed_long_value_data(
	          long_value,
	          &long_value_data,
	          &long_value_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_get_compressed_long_value_data(
	          long_value,
	          &long_value_data,
	          &long_value_data_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	memory_free(
	 long_value_data );

	long_value_data = NULL;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_get_compressed_long_value_data(
		          long_value,
		          &long_value_data,
		          &long_value_data_size,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( long_value_data != NULL )
			{
				memory_free(
				 long_value_data );

				long_value_data = NULL;
			}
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
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_filetime(
		          record,
		          6,
		          _BYTE_STREAM_ENDIAN_LITTLE,
		          record_file_stream,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_floatingtime(
		          record,
		          8,
		          _BYTE_STREAM_ENDIAN_LITTLE,
		          record_file_stream,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_basic_record_value(
		          record,
		          12,
		          record_file_stream,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_basic_record_value(
		          record,
		          8,
		          record_file_stream,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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
	     test_number < 6;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_long_record_value(
		          record,
		          17,
		          record_file_stream,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
		else if( result == -1 )
		{
			ESEDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		else
		{
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
	}
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_record_value(
		          record,
		          12,
		          record_file_stream,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_record_value(
		          record,
		          14,
		          record_file_stream,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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

	result = libesedb_long_value_free(
	          &long_value,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )
	if( long_value_data != NULL )
	{
		memory_free(
		 long_value_data );
	}
	if( long_value != NULL )
	{
		libesedb_long_value_free(
		 &long_value,
		 NULL );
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
#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

	return( 0 );
}

/* Tests the export_handle_export_file function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_export_file(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Test error cases
	 */
	result = export_handle_export_file(
	          NULL,
	          _SYSTEM_STRING( "table" ),
	          5,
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

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_file(
	          export_handle,
	          _SYSTEM_STRING( "table" ),
	          (size_t) SSIZE_MAX + 1,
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

	/* Test empty file (0 tables)
	 */
	result = export_handle_export_file(
	          export_handle,
	          NULL,
	          0,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_free_table_name function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_free_table_name(
     void )
{
	char *table_name         = NULL;
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = export_handle_free_table_name(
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

	/* Test regular cases
	 */
	result = export_handle_free_table_name(
	          &table_name,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table_name",
	 table_name );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	table_name = (char *) memory_allocate( 6 );

	if( table_name == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     table_name,
	     "table",
	     6 ) == NULL )
	{
		goto on_error;
	}
	result = export_handle_free_table_name(
	          &table_name,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table_name",
	 table_name );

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
	if( table_name != NULL )
	{
		memory_free(
		 table_name );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

static const char * const esedb_test_tools_export_handle_export_directories[] = {
	"_esedb_test_export/indexes",
	"_esedb_test_export/indexes_fail",
	"_esedb_test_export/table_fail",
	"_esedb_test_export"
};

static const char * const esedb_test_tools_export_handle_export_files[] = {
	"_esedb_test_export/table.0",
	"_esedb_test_export/Msg.0",
	"_esedb_test_export/Global.0",
	"_esedb_test_export/Folders.0",
	"_esedb_test_export/Mailbox.0",
	"_esedb_test_export/PerUserRead.0",
	"_esedb_test_export/{01234567-89ab-cdef-0123-456789abcdef}.0",
	"_esedb_test_export/Containers.0",
	"_esedb_test_export/Container_1.0",
	"_esedb_test_export/SystemIndex_0A.0",
	"_esedb_test_export/SystemIndex_Gthr.0",
	"_esedb_test_export/SmTblSection.0",
	"_esedb_test_export/SmTblVersion.0",
	"_esedb_test_export/indexes.0",
	"_esedb_test_export/index.0",
	"_esedb_test_export/index_fail.0",
	"_esedb_test_export/table_fail.0",
	"_esedb_test_export/aborted.0"
};

/* Cleans up the test export directory and files
 */
void esedb_test_tools_export_handle_cleanup_export_directory(
      void )
{
	size_t entry_index           = 0;
	size_t number_of_directories = 0;
	size_t number_of_files       = 0;

	/* Remove exported files and directories
	 */
	number_of_files = sizeof( esedb_test_tools_export_handle_export_files ) / sizeof( const char * );

	for( entry_index = 0;
	     entry_index < number_of_files;
	     entry_index++ )
	{
		remove(
		 esedb_test_tools_export_handle_export_files[ entry_index ] );
	}
	number_of_directories = sizeof( esedb_test_tools_export_handle_export_directories ) / sizeof( const char * );

	for( entry_index = 0;
	     entry_index < number_of_directories;
	     entry_index++ )
	{
#if defined( WINAPI )
		RemoveDirectoryA(
		 (LPCSTR) esedb_test_tools_export_handle_export_directories[ entry_index ] );
#elif defined( HAVE_UNISTD_H )
		rmdir(
		 esedb_test_tools_export_handle_export_directories[ entry_index ] );
#endif
	}
}

/* Tests the export_handle_export_table function with a synthetic table
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_export_table_functional(
     void )
{
	uint8_t image_data[ 16384 ];

	export_handle_t *export_handle                          = NULL;
	libesedb_catalog_definition_t *index_catalog_definition = NULL;
	libesedb_index_t *index                                 = NULL;
	libesedb_io_handle_t *io_handle                         = NULL;
	libcerror_error_t *error                                = NULL;
	libesedb_table_t *table                                 = NULL;
	libesedb_table_definition_t *table_definition           = NULL;
	libbfio_handle_t *file_io_handle                        = NULL;
	uint8_t *index_name_data                                = NULL;
	void *memory_copy_result                                = NULL;
	int result                                              = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests                         = 5;
	int test_number                                         = 0;
#endif

	/* Build the synthetic table image and test the regular cases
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

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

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

	result = esedb_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          16384,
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

	/* Create an index catalog definition with a name so that the index
	 * export paths are exercised
	 */
	result = libesedb_catalog_definition_initialize(
	          &index_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "index_catalog_definition",
	 index_catalog_definition );

	index_catalog_definition->type                    = LIBESEDB_CATALOG_DEFINITION_TYPE_INDEX;
	index_catalog_definition->identifier              = 3;
	index_catalog_definition->father_data_page_number = 1;

	index_name_data = (uint8_t *) memory_allocate(
	                               sizeof( uint8_t ) * 5 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "index_name_data",
	 index_name_data );

	memory_copy_result = memory_copy(
	                      index_name_data,
	                      "index",
	                      5 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "memory_copy_result",
	 memory_copy_result );

	index_catalog_definition->name      = index_name_data;
	index_catalog_definition->name_size = 5;

	index_name_data = NULL;

	result = libesedb_table_definition_append_index_catalog_definition(
	          table_definition,
	          index_catalog_definition,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	index_catalog_definition = NULL;

	result = libesedb_table_initialize(
	          &table,
	          file_io_handle,
	          io_handle,
	          table_definition,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "table",
	 table );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	esedb_test_tools_export_handle_cleanup_export_directory();

	result = libcfile_file_exists(
	          "_esedb_test_export",
	          &error );

	ESEDB_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( result == 0 )
	{
		result = libcpath_path_make_directory(
		          "_esedb_test_export",
		          &error );

		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ESEDB_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}

	/* Test the generic record export (unknown database type)
	 */
	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_UNKNOWN,
	          table,
	          0,
	          _SYSTEM_STRING( "table" ),
	          5,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the Exchange database type table names
	 */
	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_EXCHANGE,
	          table,
	          0,
	          _SYSTEM_STRING( "Msg" ),
	          3,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_EXCHANGE,
	          table,
	          0,
	          _SYSTEM_STRING( "Global" ),
	          6,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_EXCHANGE,
	          table,
	          0,
	          _SYSTEM_STRING( "Folders" ),
	          7,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_EXCHANGE,
	          table,
	          0,
	          _SYSTEM_STRING( "Mailbox" ),
	          7,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_EXCHANGE,
	          table,
	          0,
	          _SYSTEM_STRING( "PerUserRead" ),
	          11,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the SRUM database type table name (GUID format)
	 */
	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_SRUM,
	          table,
	          0,
	          _SYSTEM_STRING( "{01234567-89ab-cdef-0123-456789abcdef}" ),
	          38,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the WebCache database type table names
	 */
	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_WEBCACHE,
	          table,
	          0,
	          _SYSTEM_STRING( "Containers" ),
	          10,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_WEBCACHE,
	          table,
	          0,
	          _SYSTEM_STRING( "Container_1" ),
	          11,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the Windows Search database type table names
	 */
	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_WINDOWS_SEARCH,
	          table,
	          0,
	          _SYSTEM_STRING( "SystemIndex_0A" ),
	          14,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_WINDOWS_SEARCH,
	          table,
	          0,
	          _SYSTEM_STRING( "SystemIndex_Gthr" ),
	          16,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the Windows Security database type table names
	 */
	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_WINDOWS_SECURITY,
	          table,
	          0,
	          _SYSTEM_STRING( "SmTblSection" ),
	          12,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_WINDOWS_SECURITY,
	          table,
	          0,
	          _SYSTEM_STRING( "SmTblVersion" ),
	          12,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the export of the table indexes (export mode all)
	 */
	result = export_handle_set_export_mode(
	          export_handle,
	          _SYSTEM_STRING( "all" ),
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_UNKNOWN,
	          table,
	          0,
	          _SYSTEM_STRING( "indexes" ),
	          7,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test the export of a table that already exists (skip case)
	 */
	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_UNKNOWN,
	          table,
	          0,
	          _SYSTEM_STRING( "indexes" ),
	          7,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test skipping existing indexes directory and index file, plus abort and malloc fail paths
	 */
	result = export_handle_export_indexes(
	          export_handle,
	          table,
	          _SYSTEM_STRING( "indexes" ),
	          7,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libesedb_table_get_index(
	          table,
	          0,
	          &index,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_index(
	          export_handle,
	          index,
	          0,
	          _SYSTEM_STRING( "index" ),
	          5,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	if( result == -1 )
	{
		ESEDB_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	else if( result != 0 )
	{
		ESEDB_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
	result = export_handle_export_index(
	          export_handle,
	          index,
	          0,
	          _SYSTEM_STRING( "index" ),
	          5,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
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

		result = export_handle_export_indexes(
		          export_handle,
		          table,
		          _SYSTEM_STRING( "indexes_fail" ),
		          12,
		          _SYSTEM_STRING( "_esedb_test_export" ),
		          18,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_index(
		          export_handle,
		          index,
		          0,
		          _SYSTEM_STRING( "index_fail" ),
		          10,
		          _SYSTEM_STRING( "_esedb_test_export" ),
		          18,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
		else if( result == -1 )
		{
			ESEDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		else
		{
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			ESEDB_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_table(
		          export_handle,
		          DATABASE_TYPE_UNKNOWN,
		          table,
		          0,
		          _SYSTEM_STRING( "table_fail" ),
		          10,
		          _SYSTEM_STRING( "_esedb_test_export" ),
		          18,
		          NULL,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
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

	result = libesedb_index_free(
	          &index,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->abort = 1;

	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_UNKNOWN,
	          table,
	          0,
	          _SYSTEM_STRING( "aborted" ),
	          7,
	          _SYSTEM_STRING( "_esedb_test_export" ),
	          18,
	          NULL,
	          &error );

	export_handle->abort = 0;

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = export_handle_export_table(
	          export_handle,
	          DATABASE_TYPE_UNKNOWN,
	          table,
	          0,
	          _SYSTEM_STRING( "missing" ),
	          7,
	          _SYSTEM_STRING( "_esedb_test_export_missing" ),
	          26,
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

	/* Clean up
	 */
	esedb_test_tools_export_handle_cleanup_export_directory();

	result = libcfile_file_exists(
	          "_esedb_test_export",
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_table_free(
	          &table,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "table",
	 table );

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

	result = libesedb_io_handle_free(
	          &io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( index != NULL )
	{
		libesedb_index_free(
		 &index,
		 NULL );
	}
	if( table != NULL )
	{
		libesedb_table_free(
		 &table,
		 NULL );
	}
	if( table_definition != NULL )
	{
		libesedb_table_definition_free(
		 &table_definition,
		 NULL );
	}
	if( index_name_data != NULL )
	{
		memory_free(
		 index_name_data );
	}
	if( index_catalog_definition != NULL )
	{
		libesedb_catalog_definition_free(
		 &index_catalog_definition,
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
	esedb_test_tools_export_handle_cleanup_export_directory();

	return( 0 );
}
#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

/* Tests the export_handle_set_export_path function with boundary values
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_set_export_path_limits(
      void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	system_character_t *export_path = NULL;
	size_t export_path_size         = 0;
	int result                      = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test error cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          (size_t) SSIZE_MAX + 1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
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

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          _SYSTEM_STRING( ".export" ),
	          (size_t) SSIZE_MAX + 1,
	          &export_path,
	          &export_path_size,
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
		/* Test export_handle_set_export_path with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_set_export_path(
		          export_handle,
		          _SYSTEM_STRING( "." ),
		          1,
		          _SYSTEM_STRING( ".export" ),
		          7,
		          &export_path,
		          &export_path_size,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( export_path != NULL )
			{
				memory_free(
				 export_path );

				export_path      = NULL;
				export_path_size = 0;
			}
		}
		else
		{
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			ESEDB_TEST_ASSERT_IS_NULL(
			 "export_path",
			 export_path );

			ESEDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) */

	/* Test regular case
	 */
	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "." ),
	          1,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_path",
	 export_path );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test overwriting an existing export path
	 */
	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "test" ),
	          4,
	          _SYSTEM_STRING( ".export" ),
	          7,
	          &export_path,
	          &export_path_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_path",
	 export_path );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 export_path );

	export_path      = NULL;
	export_path_size = 0;

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( export_path != NULL )
	{
		memory_free(
		 export_path );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_create_item_filename function with boundary values
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_export_handle_create_item_filename_limits(
      void )
{
	export_handle_t *export_handle    = NULL;
	libcerror_error_t *error          = NULL;
	system_character_t *item_filename = NULL;
	size_t item_filename_size         = 0;
	int result                        = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests   = 1;
	int test_number                   = 0;
#endif

	/* Test error cases
	 */
	result = export_handle_initialize(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_create_item_filename(
	          export_handle,
	          -1,
	          _SYSTEM_STRING( "item" ),
	          4,
	          &item_filename,
	          &item_filename_size,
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
		/* Test export_handle_create_item_filename with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = export_handle_create_item_filename(
		          export_handle,
		          0,
		          _SYSTEM_STRING( "item" ),
		          4,
		          &item_filename,
		          &item_filename_size,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( item_filename != NULL )
			{
				memory_free(
				 item_filename );

				item_filename     = NULL;
				item_filename_size = 0;
			}
		}
		else
		{
			ESEDB_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			ESEDB_TEST_ASSERT_IS_NULL(
			 "item_filename",
			 item_filename );

			ESEDB_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_ESEDB_TEST_MEMORY ) */

	/* Test regular case
	 */
	result = export_handle_create_item_filename(
	          export_handle,
	          0,
	          _SYSTEM_STRING( "item" ),
	          4,
	          &item_filename,
	          &item_filename_size,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "item_filename",
	 item_filename );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	memory_free(
	 item_filename );

	item_filename     = NULL;
	item_filename_size = 0;

	/* Clean up
	 */
	result = export_handle_free(
	          &export_handle,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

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
	if( item_filename != NULL )
	{
		memory_free(
		 item_filename );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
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
	 "export_handle_initialize",
	 esedb_test_tools_export_handle_initialize );

	ESEDB_TEST_RUN(
	 "export_handle_free",
	 esedb_test_tools_export_handle_free );

	ESEDB_TEST_RUN(
	 "export_handle_signal_abort",
	 esedb_test_tools_export_handle_signal_abort );

	ESEDB_TEST_RUN(
	 "export_handle_set_export_mode",
	 esedb_test_tools_export_handle_set_export_mode );

	ESEDB_TEST_RUN(
	 "export_handle_set_ascii_codepage",
	 esedb_test_tools_export_handle_set_ascii_codepage );

	ESEDB_TEST_RUN(
	 "export_handle_set_target_path",
	 esedb_test_tools_export_handle_set_target_path );

	ESEDB_TEST_RUN(
	 "export_handle_set_export_path",
	 esedb_test_tools_export_handle_set_export_path );

	ESEDB_TEST_RUN(
	 "export_handle_set_export_path_limits",
	 esedb_test_tools_export_handle_set_export_path_limits );

	ESEDB_TEST_RUN(
	 "export_handle_create_items_export_path",
	 esedb_test_tools_export_handle_create_items_export_path );

	ESEDB_TEST_RUN(
	 "export_handle_open_close",
	 esedb_test_tools_export_handle_open_close );

	ESEDB_TEST_RUN(
	 "export_handle_create_item_filename",
	 esedb_test_tools_export_handle_create_item_filename );

	ESEDB_TEST_RUN(
	 "export_handle_create_item_filename_limits",
	 esedb_test_tools_export_handle_create_item_filename_limits );

	ESEDB_TEST_RUN(
	 "export_handle_create_text_item_file",
	 esedb_test_tools_export_handle_create_text_item_file );

	ESEDB_TEST_RUN(
	 "export_handle_export_table",
	 esedb_test_tools_export_handle_export_table );

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )
	ESEDB_TEST_RUN(
	 "export_handle_export_table_functional",
	 esedb_test_tools_export_handle_export_table_functional );
#endif

	ESEDB_TEST_RUN(
	 "export_handle_export_indexes",
	 esedb_test_tools_export_handle_export_indexes );

	ESEDB_TEST_RUN(
	 "export_handle_export_index",
	 esedb_test_tools_export_handle_export_index );

	ESEDB_TEST_RUN(
	 "export_handle_export_record",
	 esedb_test_tools_export_handle_export_record );

	ESEDB_TEST_RUN(
	 "export_handle_export_file",
	 esedb_test_tools_export_handle_export_file );

	ESEDB_TEST_RUN(
	 "export_handle_free_table_name",
	 esedb_test_tools_export_handle_free_table_name );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
