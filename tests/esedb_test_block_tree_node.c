/*
 * Library block_tree_node type test program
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

#include "../libesedb/libesedb_block_tree_node.h"

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

/* Tests the libesedb_block_tree_node_initialize function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_block_tree_node_initialize(
     void )
{
	libcerror_error_t *error                    = NULL;
	libesedb_block_tree_node_t *block_tree_node = NULL;
	int result                                  = 0;

#if defined( HAVE_ESEDB_TEST_MEMORY )
	int number_of_malloc_fail_tests             = 1;
	int number_of_memset_fail_tests             = 1;
	int test_number                             = 0;
#endif

	/* Test block_tree_node initialization
	 */
	result = libesedb_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          1024,
	          256,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "block_tree_node",
	 block_tree_node );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_block_tree_node_free(
	          &block_tree_node,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "block_tree_node",
	 block_tree_node );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_block_tree_node_initialize(
	          NULL,
	          0,
	          1024,
	          256,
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

	block_tree_node = (libesedb_block_tree_node_t *) 0x12345678UL;

	result = libesedb_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          1024,
	          256,
	          &error );

	block_tree_node = NULL;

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
		/* Test libesedb_block_tree_node_initialize with malloc failing
		 */
		esedb_test_malloc_attempts_before_fail = test_number;

		result = libesedb_block_tree_node_initialize(
		          &block_tree_node,
		          0,
		          1024,
		          256,
		          &error );

		if( esedb_test_malloc_attempts_before_fail != -1 )
		{
			esedb_test_malloc_attempts_before_fail = -1;

			if( block_tree_node != NULL )
			{
				libesedb_block_tree_node_free(
				 &block_tree_node,
				 NULL,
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
			 "block_tree_node",
			 block_tree_node );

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
		/* Test libesedb_block_tree_node_initialize with memset failing
		 */
		esedb_test_memset_attempts_before_fail = test_number;

		result = libesedb_block_tree_node_initialize(
		          &block_tree_node,
		          0,
		          1024,
		          256,
		          &error );

		if( esedb_test_memset_attempts_before_fail != -1 )
		{
			esedb_test_memset_attempts_before_fail = -1;

			if( block_tree_node != NULL )
			{
				libesedb_block_tree_node_free(
				 &block_tree_node,
				 NULL,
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
			 "block_tree_node",
			 block_tree_node );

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
	if( block_tree_node != NULL )
	{
		libesedb_block_tree_node_free(
		 &block_tree_node,
		 NULL,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_block_tree_node_free function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_block_tree_node_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libesedb_block_tree_node_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libesedb_block_tree_node_get_leaf_value_at_offset function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_block_tree_node_get_leaf_value_at_offset(
     void )
{
	libcerror_error_t *error                      = NULL;
	libesedb_block_descriptor_t *block_descriptor = NULL;
	libesedb_block_tree_node_t *block_tree_node   = NULL;
	off64_t block_offset                          = 0;
	int result                                    = 0;

	/* Test error cases
	 */
	result = libesedb_block_tree_node_get_leaf_value_at_offset(
	          NULL,
	          0,
	          &block_descriptor,
	          &block_offset,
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

	/* Initialize a leaf block tree node
	 */
	result = libesedb_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          1024,
	          256,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "block_tree_node",
	 block_tree_node );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_block_tree_node_get_leaf_value_at_offset(
	          block_tree_node,
	          -1,
	          &block_descriptor,
	          &block_offset,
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

	result = libesedb_block_tree_node_get_leaf_value_at_offset(
	          block_tree_node,
	          1024,
	          &block_descriptor,
	          &block_offset,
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

	result = libesedb_block_tree_node_get_leaf_value_at_offset(
	          block_tree_node,
	          0,
	          &block_descriptor,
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
	result = libesedb_block_tree_node_get_leaf_value_at_offset(
	          block_tree_node,
	          0,
	          &block_descriptor,
	          &block_offset,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "block_descriptor",
	 block_descriptor );

	ESEDB_TEST_ASSERT_EQUAL_INT64(
	 "block_offset",
	 block_offset,
	 (int64_t) 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_block_tree_node_get_leaf_value_at_offset(
	          block_tree_node,
	          256,
	          &block_descriptor,
	          &block_offset,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "block_descriptor",
	 block_descriptor );

	ESEDB_TEST_ASSERT_EQUAL_INT64(
	 "block_offset",
	 block_offset,
	 (int64_t) 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_block_tree_node_get_leaf_value_at_offset(
	          block_tree_node,
	          512,
	          &block_descriptor,
	          &block_offset,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "block_descriptor",
	 block_descriptor );

	ESEDB_TEST_ASSERT_EQUAL_INT64(
	 "block_offset",
	 block_offset,
	 (int64_t) 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_block_tree_node_get_leaf_value_at_offset(
	          block_tree_node,
	          768,
	          &block_descriptor,
	          &block_offset,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "block_descriptor",
	 block_descriptor );

	ESEDB_TEST_ASSERT_EQUAL_INT64(
	 "block_offset",
	 block_offset,
	 (int64_t) 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case after setting a leaf value
	 */
	result = libesedb_block_descriptor_initialize(
	          &block_descriptor,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "block_descriptor",
	 block_descriptor );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_block_tree_node_set_leaf_value_at_offset(
	          block_tree_node,
	          512,
	          block_descriptor,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_block_tree_node_get_leaf_value_at_offset(
	          block_tree_node,
	          512,
	          &block_descriptor,
	          &block_offset,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INTPTR(
	 "block_descriptor",
	 (intptr_t) block_descriptor,
	 (intptr_t) block_descriptor );

	ESEDB_TEST_ASSERT_EQUAL_INT64(
	 "block_offset",
	 block_offset,
	 (int64_t) 0 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_block_descriptor_free(
	          &block_descriptor,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "block_descriptor",
	 block_descriptor );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libesedb_block_tree_node_free(
	          &block_tree_node,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "block_tree_node",
	 block_tree_node );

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
	if( block_descriptor != NULL )
	{
		libesedb_block_descriptor_free(
		 &block_descriptor,
		 NULL );
	}
	if( block_tree_node != NULL )
	{
		libesedb_block_tree_node_free(
		 &block_tree_node,
		 NULL,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_block_tree_node_set_leaf_value_at_offset function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_block_tree_node_set_leaf_value_at_offset(
     void )
{
	libcerror_error_t *error                           = NULL;
	libesedb_block_descriptor_t *block_descriptor      = NULL;
	libesedb_block_tree_node_t *block_tree_node        = NULL;
	libesedb_block_tree_node_t *branch_block_tree_node = NULL;
	int result                                         = 0;

	/* Test error cases
	 */
	result = libesedb_block_tree_node_set_leaf_value_at_offset(
	          NULL,
	          0,
	          block_descriptor,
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

	/* Initialize a branch block tree node
	 */
	result = libesedb_block_tree_node_initialize(
	          &branch_block_tree_node,
	          0,
	          16777216,
	          256,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "branch_block_tree_node",
	 branch_block_tree_node );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases on a branch node
	 */
	result = libesedb_block_tree_node_set_leaf_value_at_offset(
	          branch_block_tree_node,
	          0,
	          block_descriptor,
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

	result = libesedb_block_tree_node_free(
	          &branch_block_tree_node,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "branch_block_tree_node",
	 branch_block_tree_node );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize a leaf block tree node
	 */
	result = libesedb_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          1024,
	          256,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "block_tree_node",
	 block_tree_node );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_block_tree_node_set_leaf_value_at_offset(
	          block_tree_node,
	          -1,
	          block_descriptor,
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

	result = libesedb_block_tree_node_set_leaf_value_at_offset(
	          block_tree_node,
	          1024,
	          block_descriptor,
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
	result = libesedb_block_descriptor_initialize(
	          &block_descriptor,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "block_descriptor",
	 block_descriptor );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_block_tree_node_set_leaf_value_at_offset(
	          block_tree_node,
	          0,
	          block_descriptor,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libesedb_block_tree_node_free(
	          &block_tree_node,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "block_tree_node",
	 block_tree_node );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_block_descriptor_free(
	          &block_descriptor,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "block_descriptor",
	 block_descriptor );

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
	if( block_descriptor != NULL )
	{
		libesedb_block_descriptor_free(
		 &block_descriptor,
		 NULL );
	}
	if( block_tree_node != NULL )
	{
		libesedb_block_tree_node_free(
		 &block_tree_node,
		 NULL,
		 NULL );
	}
	if( branch_block_tree_node != NULL )
	{
		libesedb_block_tree_node_free(
		 &branch_block_tree_node,
		 NULL,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_block_tree_node_get_sub_node_at_offset function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_block_tree_node_get_sub_node_at_offset(
     void )
{
	libcerror_error_t *error                         = NULL;
	libesedb_block_tree_node_t *block_tree_node      = NULL;
	libesedb_block_tree_node_t *leaf_block_tree_node = NULL;
	libesedb_block_tree_node_t *sub_block_tree_node  = NULL;
	int result                                       = 0;

	/* Test error cases
	 */
	result = libesedb_block_tree_node_get_sub_node_at_offset(
	          NULL,
	          0,
	          &sub_block_tree_node,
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

	/* Initialize a leaf block tree node
	 */
	result = libesedb_block_tree_node_initialize(
	          &leaf_block_tree_node,
	          0,
	          1024,
	          256,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "leaf_block_tree_node",
	 leaf_block_tree_node );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases on a leaf node
	 */
	result = libesedb_block_tree_node_get_sub_node_at_offset(
	          leaf_block_tree_node,
	          0,
	          &sub_block_tree_node,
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

	result = libesedb_block_tree_node_free(
	          &leaf_block_tree_node,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "leaf_block_tree_node",
	 leaf_block_tree_node );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize a branch block tree node
	 */
	result = libesedb_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          16777216,
	          256,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "block_tree_node",
	 block_tree_node );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_block_tree_node_get_sub_node_at_offset(
	          block_tree_node,
	          -1,
	          &sub_block_tree_node,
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

	result = libesedb_block_tree_node_get_sub_node_at_offset(
	          block_tree_node,
	          16777216,
	          &sub_block_tree_node,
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
	result = libesedb_block_tree_node_get_sub_node_at_offset(
	          block_tree_node,
	          0,
	          &sub_block_tree_node,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "sub_block_tree_node",
	 sub_block_tree_node );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_block_tree_node_get_sub_node_at_offset(
	          block_tree_node,
	          65536,
	          &sub_block_tree_node,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "sub_block_tree_node",
	 sub_block_tree_node );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_block_tree_node_get_sub_node_at_offset(
	          block_tree_node,
	          16777215,
	          &sub_block_tree_node,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "sub_block_tree_node",
	 sub_block_tree_node );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case after setting a sub node
	 */
	result = libesedb_block_tree_node_initialize(
	          &sub_block_tree_node,
	          0,
	          256,
	          256,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "sub_block_tree_node",
	 sub_block_tree_node );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_block_tree_node_set_sub_node_at_offset(
	          block_tree_node,
	          65536,
	          sub_block_tree_node,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_block_tree_node_get_sub_node_at_offset(
	          block_tree_node,
	          65536,
	          &sub_block_tree_node,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_EQUAL_INTPTR(
	 "sub_block_tree_node",
	 (intptr_t) sub_block_tree_node,
	 (intptr_t) sub_block_tree_node );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libesedb_block_tree_node_free(
	          &block_tree_node,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "block_tree_node",
	 block_tree_node );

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
	if( block_tree_node != NULL )
	{
		libesedb_block_tree_node_free(
		 &block_tree_node,
		 NULL,
		 NULL );
	}
	if( leaf_block_tree_node != NULL )
	{
		libesedb_block_tree_node_free(
		 &leaf_block_tree_node,
		 NULL,
		 NULL );
	}
	if( sub_block_tree_node != NULL )
	{
		libesedb_block_tree_node_free(
		 &sub_block_tree_node,
		 NULL,
		 NULL );
	}
	return( 0 );
}

/* Tests the libesedb_block_tree_node_set_sub_node_at_offset function
 * Returns 1 if successful or 0 if not
 */
int esedb_test_block_tree_node_set_sub_node_at_offset(
     void )
{
	libcerror_error_t *error                         = NULL;
	libesedb_block_tree_node_t *block_tree_node      = NULL;
	libesedb_block_tree_node_t *leaf_block_tree_node = NULL;
	libesedb_block_tree_node_t *sub_block_tree_node  = NULL;
	int result                                       = 0;

	/* Test error cases
	 */
	result = libesedb_block_tree_node_set_sub_node_at_offset(
	          NULL,
	          0,
	          sub_block_tree_node,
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

	/* Initialize a leaf block tree node
	 */
	result = libesedb_block_tree_node_initialize(
	          &leaf_block_tree_node,
	          0,
	          1024,
	          256,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "leaf_block_tree_node",
	 leaf_block_tree_node );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases on a leaf node
	 */
	result = libesedb_block_tree_node_set_sub_node_at_offset(
	          leaf_block_tree_node,
	          0,
	          sub_block_tree_node,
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

	result = libesedb_block_tree_node_free(
	          &leaf_block_tree_node,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "leaf_block_tree_node",
	 leaf_block_tree_node );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Initialize a branch block tree node
	 */
	result = libesedb_block_tree_node_initialize(
	          &block_tree_node,
	          0,
	          16777216,
	          256,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "block_tree_node",
	 block_tree_node );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libesedb_block_tree_node_set_sub_node_at_offset(
	          block_tree_node,
	          -1,
	          sub_block_tree_node,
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

	result = libesedb_block_tree_node_set_sub_node_at_offset(
	          block_tree_node,
	          16777216,
	          sub_block_tree_node,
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
	result = libesedb_block_tree_node_initialize(
	          &sub_block_tree_node,
	          0,
	          256,
	          256,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NOT_NULL(
	 "sub_block_tree_node",
	 sub_block_tree_node );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libesedb_block_tree_node_set_sub_node_at_offset(
	          block_tree_node,
	          0,
	          sub_block_tree_node,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libesedb_block_tree_node_free(
	          &block_tree_node,
	          NULL,
	          &error );

	ESEDB_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	ESEDB_TEST_ASSERT_IS_NULL(
	 "block_tree_node",
	 block_tree_node );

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
	if( block_tree_node != NULL )
	{
		libesedb_block_tree_node_free(
		 &block_tree_node,
		 NULL,
		 NULL );
	}
	if( leaf_block_tree_node != NULL )
	{
		libesedb_block_tree_node_free(
		 &leaf_block_tree_node,
		 NULL,
		 NULL );
	}
	if( sub_block_tree_node != NULL )
	{
		libesedb_block_tree_node_free(
		 &sub_block_tree_node,
		 NULL,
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
	 "libesedb_block_tree_node_initialize",
	 esedb_test_block_tree_node_initialize );

	ESEDB_TEST_RUN(
	 "libesedb_block_tree_node_free",
	 esedb_test_block_tree_node_free );

	ESEDB_TEST_RUN(
	 "libesedb_block_tree_node_get_leaf_value_at_offset",
	 esedb_test_block_tree_node_get_leaf_value_at_offset );

	ESEDB_TEST_RUN(
	 "libesedb_block_tree_node_set_leaf_value_at_offset",
	 esedb_test_block_tree_node_set_leaf_value_at_offset );

	ESEDB_TEST_RUN(
	 "libesedb_block_tree_node_get_sub_node_at_offset",
	 esedb_test_block_tree_node_get_sub_node_at_offset );

	ESEDB_TEST_RUN(
	 "libesedb_block_tree_node_set_sub_node_at_offset",
	 esedb_test_block_tree_node_set_sub_node_at_offset );

#endif /* defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBESEDB_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}

