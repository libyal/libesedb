/*
 * Tools getopt functions test program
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
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "esedb_test_libcerror.h"
#include "esedb_test_macros.h"
#include "esedb_test_memory.h"
#include "esedb_test_unused.h"

#include "../esedbtools/esedbtools_getopt.h"

/* Tests the esedbtools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_getopt_get_options_string(
     void )
{
	esedbtools_option_t options[ ] = {
		{ 'h', NULL, "shows this help" },
		{ 'v', NULL, "verbose output to stderr" },
		{ 0, "source", "the source file" },
	};

	system_character_t options_string[ 32 ]  = { 0 };
	size_t options_string_index              = 0;
	int result                               = 0;

	/* Test regular cases
	 */
	result = esedbtools_getopt_get_options_string(
	          options,
	          3,
	          options_string,
	          32 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_index = system_string_length(
	                         options_string );

	ESEDB_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_index",
	 options_string_index,
	 (size_t) 2 );

	result = system_string_compare(
	          options_string,
	          _SYSTEM_STRING( "hv" ),
	          2 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = esedbtools_getopt_get_options_string(
	          NULL,
	          3,
	          options_string,
	          32 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = esedbtools_getopt_get_options_string(
	          options,
	          3,
	          NULL,
	          32 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = esedbtools_getopt_get_options_string(
	          options,
	          3,
	          options_string,
	          1 );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the esedbtools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_getopt_wrapped_fprint(
     void )
{
	const char *text = \
		"The quick brown fox jumps over the lazy dog.";

	FILE *stream                    = NULL;
	size_t text_length               = 0;

	text_length = narrow_string_length(
	               text );

	/* Test invocation of function only
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	stream = file_stream_open_wide(
	          _SYSTEM_STRING( "esedb_test_tools_getopt.log" ),
	          _SYSTEM_STRING( FILE_STREAM_OPEN_WRITE ) );
#else
	stream = file_stream_open(
	          "esedb_test_tools_getopt.log",
	          FILE_STREAM_OPEN_WRITE );
#endif

	if( stream == NULL )
	{
		return( 0 );
	}
	esedbtools_getopt_wrapped_fprint(
	 stream,
	 40,
	 0,
	 "",
	 text,
	 text_length );

	esedbtools_getopt_wrapped_fprint(
	 stream,
	 40,
	 3,
	 "\t",
	 text,
	 text_length );

	/* Test invocation with NULL arguments
	 */
	esedbtools_getopt_wrapped_fprint(
	 NULL,
	 40,
	 0,
	 "",
	 text,
	 text_length );

	esedbtools_getopt_wrapped_fprint(
	 stream,
	 40,
	 0,
	 "",
	 NULL,
	 0 );

	esedbtools_getopt_wrapped_fprint(
	 stream,
	 40,
	 0,
	 NULL,
	 text,
	 text_length );

	if( file_stream_close(
	     stream ) != 0 )
	{
		return( 0 );
	}
	return( 1 );
}

/* Tests the esedbtools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_getopt_usage_fprint(
     void )
{
	esedbtools_option_t options[ ] = {
		{ 'h', NULL, "shows this help" },
		{ 'v', NULL, "verbose output to stderr" },
		{ 0, "source", "the source file" },
	};

	const char *description = \
		"Use esedbinfo to determine information about an Extensible Storage Engine (ESE) Database (EDB) file.";

	FILE *stream = NULL;

	/* Test invocation of function only
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	stream = file_stream_open_wide(
	          _SYSTEM_STRING( "esedb_test_tools_getopt.log" ),
	          _SYSTEM_STRING( FILE_STREAM_OPEN_WRITE ) );
#else
	stream = file_stream_open(
	          "esedb_test_tools_getopt.log",
	          FILE_STREAM_OPEN_WRITE );
#endif

	if( stream == NULL )
	{
		return( 0 );
	}
	esedbtools_getopt_usage_fprint(
	 stream,
	 "esedbinfo",
	 description,
	 options,
	 3 );

	esedbtools_getopt_usage_fprint(
	 stream,
	 "esedbinfo",
	 NULL,
	 options,
	 3 );

	/* Test invocation with NULL arguments
	 */
	esedbtools_getopt_usage_fprint(
	 NULL,
	 "esedbinfo",
	 description,
	 options,
	 3 );

	esedbtools_getopt_usage_fprint(
	 stream,
	 NULL,
	 description,
	 options,
	 3 );

	esedbtools_getopt_usage_fprint(
	 stream,
	 "esedbinfo",
	 description,
	 NULL,
	 3 );

	if( file_stream_close(
	     stream ) != 0 )
	{
		return( 0 );
	}
	return( 1 );
}

#if !defined( HAVE_GETOPT )

/* Tests the esedbtools_getopt function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_tools_getopt(
     void )
{
	system_character_t options_string[] = _SYSTEM_STRING( "hvc:" );
	system_character_t *argument_values[ ] = {
		_SYSTEM_STRING( "esedb_test_tools_getopt" ),
		_SYSTEM_STRING( "-h" ),
		_SYSTEM_STRING( "-v" ),
		_SYSTEM_STRING( "-c" ),
		_SYSTEM_STRING( "value" ),
		_SYSTEM_STRING( "-x" ),
		_SYSTEM_STRING( "non_option" ),
	};

	system_character_t *result_string = NULL;
	system_integer_t option           = 0;

	/* Test regular cases
	 */
	optind = 1;

	option = esedbtools_getopt(
	          7,
	          argument_values,
	          options_string );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "option",
	 option,
	 (system_integer_t) 'h' );

	option = esedbtools_getopt(
	          7,
	          argument_values,
	          options_string );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "option",
	 option,
	 (system_integer_t) 'v' );

	option = esedbtools_getopt(
	          7,
	          argument_values,
	          options_string );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "option",
	 option,
	 (system_integer_t) 'c' );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "optarg",
	 optarg );

	if( optarg != NULL )
	{
		result_string = system_string_search_string(
		              optarg,
		              _SYSTEM_STRING( "value" ),
		              system_string_length(
		                      optarg ) );

		ESEDB_TEST_ASSERT_IS_NOT_NULL(
		 "result_string",
		 result_string );
	}
	/* Test the unknown option and the non option argument
	 */
	option = esedbtools_getopt(
	          7,
	          argument_values,
	          options_string );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "option",
	 option,
	 (system_integer_t) '?' );

	option = esedbtools_getopt(
	          7,
	          argument_values,
	          options_string );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "option",
	 option,
	 (system_integer_t) -1 );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* !defined( HAVE_GETOPT ) */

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
	 "esedbtools_getopt_get_options_string",
	 esedb_test_tools_getopt_get_options_string );

	ESEDB_TEST_RUN(
	 "esedbtools_getopt_wrapped_fprint",
	 esedb_test_tools_getopt_wrapped_fprint );

	ESEDB_TEST_RUN(
	 "esedbtools_getopt_usage_fprint",
	 esedb_test_tools_getopt_usage_fprint );

#if !defined( HAVE_GETOPT )

	ESEDB_TEST_RUN(
	 "esedbtools_getopt",
	 esedb_test_tools_getopt );

#endif /* !defined( HAVE_GETOPT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
