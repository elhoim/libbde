/*
 * Tools mount_file_entry type test program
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

#include <common.h>
#include <file_stream.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "bde_test_libbde.h"
#include "bde_test_libcerror.h"
#include "bde_test_macros.h"
#include "bde_test_memory.h"
#include "bde_test_rwlock.h"
#include "bde_test_tools_synthetic_volume.h"
#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )
#include "../libbde/libbde_libcdata.h"
#endif
#include "bde_test_unused.h"

#include "../bdetools/mount_file_entry.h"
#include "../bdetools/mount_file_system.h"

/* Tests the mount_file_entry_initialize and mount_file_entry_free functions
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_file_entry_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	mount_file_entry_t *file_entry   = NULL;
	mount_file_system_t *file_system = NULL;
	int result                       = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 2;
	int number_of_memset_fail_tests  = 1;
	int test_number                  = 0;
#endif

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases (with name and with NULL name)
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "bde1" ),
	          4,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          NULL,
	          0,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = mount_file_entry_initialize(
	          NULL,
	          file_system,
	          _SYSTEM_STRING( "bde1" ),
	          4,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	file_entry = (mount_file_entry_t *) 0x12345678UL;

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "bde1" ),
	          4,
	          NULL,
	          &error );

	file_entry = NULL;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_initialize(
	          &file_entry,
	          NULL,
	          _SYSTEM_STRING( "bde1" ),
	          4,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "bde1" ),
	          (size_t) SSIZE_MAX,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_free(
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_BDE_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		bde_test_malloc_attempts_before_fail = test_number;

		result = mount_file_entry_initialize(
		          &file_entry,
		          file_system,
		          _SYSTEM_STRING( "bde1" ),
		          4,
		          NULL,
		          &error );

		if( bde_test_malloc_attempts_before_fail != -1 )
		{
			bde_test_malloc_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				mount_file_entry_free(
				 &file_entry,
				 NULL );
			}
		}
		else
		{
			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			BDE_TEST_ASSERT_IS_NULL(
			 "file_entry",
			 file_entry );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		bde_test_memset_attempts_before_fail = test_number;

		result = mount_file_entry_initialize(
		          &file_entry,
		          file_system,
		          _SYSTEM_STRING( "bde1" ),
		          4,
		          NULL,
		          &error );

		if( bde_test_memset_attempts_before_fail != -1 )
		{
			bde_test_memset_attempts_before_fail = -1;

			if( file_entry != NULL )
			{
				mount_file_entry_free(
				 &file_entry,
				 NULL );
			}
		}
		else
		{
			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			BDE_TEST_ASSERT_IS_NULL(
			 "file_entry",
			 file_entry );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_BDE_TEST_MEMORY ) */

	result = mount_file_system_free(
	          &file_system,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

/* Tests mount_file_entry getters and read functions for root and volume entries
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_file_entry_functions(
     void )
{
	system_character_t name[ 32 ];
	uint8_t buffer[ 512 ];

	libbde_volume_t *bde_volume             = NULL;
	libcerror_error_t *error                = NULL;
	mount_file_entry_t *unnamed_entry       = NULL;
	mount_file_entry_t *parent_file_entry   = NULL;
	mount_file_entry_t *root_file_entry     = NULL;
	mount_file_entry_t *sub_file_entry      = NULL;
	mount_file_system_t *file_system        = NULL;
	size64_t size                           = 0;
	size_t name_size                        = 0;
	ssize_t read_count                      = 0;
	uint64_t timestamp                      = 0;
	uint16_t file_mode                      = 0;
	int number_of_sub_file_entries          = 0;
	int result                              = 0;

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_mount_fe.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_NONE,
	          0,
	          0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_initialize(
	          &bde_volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbde_volume_open_wide(
	          bde_volume,
	          L"bde_test_tools_mount_fe.raw",
	          LIBBDE_OPEN_READ,
	          &error );
#else
	result = libbde_volume_open(
	          bde_volume,
	          "bde_test_tools_mount_fe.raw",
	          LIBBDE_OPEN_READ,
	          &error );
#endif
	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/bde" ),
	          5,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_append_volume(
	          file_system,
	          bde_volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_initialize(
	          &root_file_entry,
	          file_system,
	          _SYSTEM_STRING( "" ),
	          0,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test root entry (bde_volume == NULL)
	 */
	result = mount_file_entry_get_parent_file_entry(
	          root_file_entry,
	          &parent_file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_entry_get_creation_time(
	          root_file_entry,
	          &timestamp,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_access_time(
	          root_file_entry,
	          &timestamp,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_modification_time(
	          root_file_entry,
	          &timestamp,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_inode_change_time(
	          root_file_entry,
	          &timestamp,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_file_mode(
	          root_file_entry,
	          &file_mode,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_size(
	          root_file_entry,
	          &size,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (size64_t) 0 );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          root_file_entry,
	          &number_of_sub_file_entries,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_file_entries",
	 number_of_sub_file_entries,
	 1 );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_file_entry,
	          0,
	          &sub_file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "sub_file_entry",
	 sub_file_entry );

	/* Test volume sub_file_entry (bde_volume != NULL)
	 */
	result = mount_file_entry_get_parent_file_entry(
	          sub_file_entry,
	          &parent_file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "parent_file_entry",
	 parent_file_entry );

	result = mount_file_entry_free(
	          &parent_file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_creation_time(
	          sub_file_entry,
	          &timestamp,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_file_mode(
	          sub_file_entry,
	          &file_mode,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_name_size(
	          sub_file_entry,
	          &name_size,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_EQUAL_SIZE(
	 "name_size",
	 name_size,
	 (size_t) 5 );

	result = mount_file_entry_get_name(
	          sub_file_entry,
	          name,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = system_string_compare(
	          name,
	          _SYSTEM_STRING( "bde1" ),
	          5 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          sub_file_entry,
	          &number_of_sub_file_entries,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_file_entries",
	 number_of_sub_file_entries,
	 0 );

	result = mount_file_entry_get_size(
	          sub_file_entry,
	          &size,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_NOT_EQUAL_UINT64(
	 "size",
	 size,
	 (size64_t) 0 );

	read_count = mount_file_entry_read_buffer_at_offset(
	              sub_file_entry,
	              buffer,
	              512,
	              0,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 512 );

	/* Test error cases across all getters
	 */
	result = mount_file_entry_get_parent_file_entry(
	          NULL,
	          &parent_file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_parent_file_entry(
	          sub_file_entry,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	parent_file_entry = (mount_file_entry_t *) 0x12345678UL;

	result = mount_file_entry_get_parent_file_entry(
	          sub_file_entry,
	          &parent_file_entry,
	          &error );

	parent_file_entry = NULL;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_creation_time(
	          NULL,
	          &timestamp,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_creation_time(
	          root_file_entry,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_creation_time(
	          sub_file_entry,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_access_time(
	          NULL,
	          &timestamp,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_access_time(
	          root_file_entry,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_modification_time(
	          NULL,
	          &timestamp,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_modification_time(
	          root_file_entry,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_inode_change_time(
	          NULL,
	          &timestamp,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_inode_change_time(
	          root_file_entry,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_file_mode(
	          NULL,
	          &file_mode,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_file_mode(
	          root_file_entry,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name_size(
	          NULL,
	          &name_size,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name_size(
	          sub_file_entry,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_initialize(
	          &unnamed_entry,
	          file_system,
	          NULL,
	          0,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_name(
	          NULL,
	          name,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          unnamed_entry,
	          name,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          sub_file_entry,
	          NULL,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          sub_file_entry,
	          name,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          sub_file_entry,
	          name,
	          2,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          NULL,
	          &number_of_sub_file_entries,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          root_file_entry,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          0,
	          &parent_file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_file_entry,
	          0,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	parent_file_entry = (mount_file_entry_t *) 0x12345678UL;

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_file_entry,
	          0,
	          &parent_file_entry,
	          &error );

	parent_file_entry = NULL;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_file_entry,
	          -1,
	          &parent_file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_file_entry,
	          99,
	          &parent_file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	read_count = mount_file_entry_read_buffer_at_offset(
	              NULL,
	              buffer,
	              512,
	              0,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	read_count = mount_file_entry_read_buffer_at_offset(
	              root_file_entry,
	              buffer,
	              512,
	              0,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_size(
	          NULL,
	          &size,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_size(
	          root_file_entry,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_size(
	          sub_file_entry,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = mount_file_entry_free(
	          &unnamed_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &sub_file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &root_file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_close(
	          bde_volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbde_volume_free(
	          &bde_volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "bde_test_tools_mount_fe.raw" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( unnamed_entry != NULL )
	{
		mount_file_entry_free(
		 &unnamed_entry,
		 NULL );
	}
	if( parent_file_entry != NULL )
	{
		mount_file_entry_free(
		 &parent_file_entry,
		 NULL );
	}
	if( sub_file_entry != NULL )
	{
		mount_file_entry_free(
		 &sub_file_entry,
		 NULL );
	}
	if( root_file_entry != NULL )
	{
		mount_file_entry_free(
		 &root_file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( bde_volume != NULL )
	{
		libbde_volume_free(
		 &bde_volume,
		 NULL );
	}
	remove(
	 "bde_test_tools_mount_fe.raw" );

	return( 0 );
}

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

/* Tests the mount_file_entry_get_sub_file_entry_by_index function with memory and read/write lock functions that fail
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_file_entry_get_sub_file_entry_by_index_failures(
     void )
{
	int *fail_counters[] = {
		&bde_test_malloc_attempts_before_fail,
		&bde_test_memcpy_attempts_before_fail,
		&bde_test_memset_attempts_before_fail,
		&bde_test_realloc_attempts_before_fail,
#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )
		&bde_test_pthread_rwlock_rdlock_attempts_before_fail,
		&bde_test_pthread_rwlock_wrlock_attempts_before_fail,
		&bde_test_pthread_rwlock_unlock_attempts_before_fail,
#endif
	};
	int number_of_fail_counters = (int) ( sizeof( fail_counters ) / sizeof( int * ) );

	libbde_volume_t     *bde_volume         = NULL;
	mount_file_entry_t  *root_file_entry    = NULL;
	mount_file_entry_t  *sub_file_entry     = NULL;
	mount_file_system_t *file_system        = NULL;
	libcerror_error_t   *error              = NULL;
	int                 counter_index       = 0;
	int                 result              = 0;
	int                 test_number         = 0;

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_mount_fe_f.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_NONE,
	          1,
	          0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_initialize(
	          &bde_volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbde_volume_open_wide(
	          bde_volume,
	          L"bde_test_tools_mount_fe_f.raw",
	          LIBBDE_OPEN_READ,
	          &error );
#else
	result = libbde_volume_open(
	          bde_volume,
	          "bde_test_tools_mount_fe_f.raw",
	          LIBBDE_OPEN_READ,
	          &error );
#endif
	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/bde" ),
	          5,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_append_volume(
	          file_system,
	          bde_volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_initialize(
	          &root_file_entry,
	          file_system,
	          _SYSTEM_STRING( "" ),
	          0,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( counter_index = 0;
	     counter_index < number_of_fail_counters;
	     counter_index++ )
	{
		for( test_number = 0;
		     test_number < 256;
		     test_number++ )
		{
			*( fail_counters[ counter_index ] ) = test_number;

			result = mount_file_entry_get_sub_file_entry_by_index(
			          root_file_entry,
			          0,
			          &sub_file_entry,
			          &error );

			if( *( fail_counters[ counter_index ] ) != -1 )
			{
				*( fail_counters[ counter_index ] ) = -1;

				/* The function succeeds without a failure
				 */
				BDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				BDE_TEST_ASSERT_IS_NULL(
				 "error",
				 error );

				if( sub_file_entry != NULL )
				{
					result = mount_file_entry_free(
					          &sub_file_entry,
					          &error );

					BDE_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				break;
			}
			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			BDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );

			if( sub_file_entry != NULL )
			{
				result = mount_file_entry_free(
				          &sub_file_entry,
				          &error );

				BDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
		}
	}
	result = mount_file_entry_free(
	          &root_file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_free(
	          &bde_volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "bde_test_tools_mount_fe_f.raw" );

	return( 1 );

on_error:
	bde_test_malloc_attempts_before_fail  = -1;
	bde_test_memcpy_attempts_before_fail  = -1;
	bde_test_memset_attempts_before_fail  = -1;
	bde_test_realloc_attempts_before_fail = -1;

#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )
	bde_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	bde_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	bde_test_pthread_rwlock_unlock_attempts_before_fail = -1;
#endif

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( sub_file_entry != NULL )
	{
		mount_file_entry_free(
		 &sub_file_entry,
		 NULL );
	}
	if( root_file_entry != NULL )
	{
		mount_file_entry_free(
		 &root_file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( bde_volume != NULL )
	{
		libbde_volume_free(
		 &bde_volume,
		 NULL );
	}
	remove(
	 "bde_test_tools_mount_fe_f.raw" );
	return( 0 );
}

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )

/* Tests the mount_file_entry_get_size and mount_file_entry_get_creation_time functions with read/write lock functions that fail
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_file_entry_get_values_lock_errors(
     void )
{
	int                 *fail_counters[ 3 ] = {
		&bde_test_pthread_rwlock_rdlock_attempts_before_fail,
		&bde_test_pthread_rwlock_wrlock_attempts_before_fail,
		&bde_test_pthread_rwlock_unlock_attempts_before_fail };
	libbde_volume_t     *bde_volume         = NULL;
	mount_file_entry_t  *root_file_entry    = NULL;
	mount_file_entry_t  *sub_file_entry     = NULL;
	mount_file_system_t *file_system        = NULL;
	size64_t            size                = 0;
	uint64_t            timestamp           = 0;
	libcerror_error_t   *error              = NULL;
	int                 counter_index       = 0;
	int                 result              = 0;
	int                 test_number         = 0;
	int                 value_index         = 0;

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_mount_fe_f.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_NONE,
	          1,
	          0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_initialize(
	          &bde_volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbde_volume_open_wide(
	          bde_volume,
	          L"bde_test_tools_mount_fe_f.raw",
	          LIBBDE_OPEN_READ,
	          &error );
#else
	result = libbde_volume_open(
	          bde_volume,
	          "bde_test_tools_mount_fe_f.raw",
	          LIBBDE_OPEN_READ,
	          &error );
#endif
	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_set_path_prefix(
	          file_system,
	          _SYSTEM_STRING( "/bde" ),
	          5,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_append_volume(
	          file_system,
	          bde_volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_initialize(
	          &root_file_entry,
	          file_system,
	          _SYSTEM_STRING( "" ),
	          0,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          root_file_entry,
	          0,
	          &sub_file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 0: size, 1: creation time
	 */
	for( value_index = 0;
	     value_index < 2;
	     value_index++ )
	{
		for( counter_index = 0;
		     counter_index < 3;
		     counter_index++ )
		{
			for( test_number = 0;
			     test_number < 256;
			     test_number++ )
			{
				*( fail_counters[ counter_index ] ) = test_number;

				if( value_index == 0 )
				{
					result = mount_file_entry_get_size(
					          sub_file_entry,
					          &size,
					          &error );
				}
				else
				{
					result = mount_file_entry_get_creation_time(
					          sub_file_entry,
					          &timestamp,
					          &error );
				}
				if( *( fail_counters[ counter_index ] ) != -1 )
				{
					*( fail_counters[ counter_index ] ) = -1;

					/* The function succeeds without a failure
					 */
					BDE_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					BDE_TEST_ASSERT_IS_NULL(
					 "error",
					 error );

					break;
				}
				BDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 -1 );

				BDE_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
		}	}

	result = mount_file_entry_free(
	          &sub_file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_free(
	          &root_file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_free(
	          &bde_volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "bde_test_tools_mount_fe_f.raw" );

	return( 1 );

on_error:
	bde_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	bde_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	bde_test_pthread_rwlock_unlock_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( sub_file_entry != NULL )
	{
		mount_file_entry_free(
		 &sub_file_entry,
		 NULL );
	}
	if( root_file_entry != NULL )
	{
		mount_file_entry_free(
		 &root_file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	if( bde_volume != NULL )
	{
		libbde_volume_free(
		 &bde_volume,
		 NULL );
	}
	remove(
	 "bde_test_tools_mount_fe_f.raw" );
	return( 0 );
}

#endif /* defined( HAVE_BDE_TEST_RWLOCK_HOOKS ) */

/* Tests the mount_file_entry functions with too many volumes and failing memory functions
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_file_entry_internal_errors(
     void )
{
	mount_file_entry_t  *file_entry                = NULL;
	mount_file_entry_t  *sub_file_entry            = NULL;
	mount_file_system_t *file_system               = NULL;
	libcerror_error_t   *error                     = NULL;
	int                 number_of_sub_file_entries = 0;
	int                 result                     = 0;
	int                 volume_index               = 0;
	int                 volume_value               = 0;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The volumes are only counted, hence the same value can be appended multiple times
	 */
	for( volume_index = 0;
	     volume_index < 1000;
	     volume_index++ )
	{
		result = mount_file_system_append_volume(
		          file_system,
		          (libbde_volume_t *) &volume_value,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "" ),
	          0,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &number_of_sub_file_entries,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "sub_file_entry",
	 sub_file_entry );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_BDE_TEST_MEMORY )

	/* The parent of a volume entry cannot be created when malloc fails
	 */
	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "bde1" ),
	          4,
	          (libbde_volume_t *) &volume_value,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	bde_test_malloc_attempts_before_fail = 0;

	result = mount_file_entry_get_parent_file_entry(
	          file_entry,
	          &sub_file_entry,
	          &error );

	bde_test_malloc_attempts_before_fail = -1;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "sub_file_entry",
	 sub_file_entry );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_BDE_TEST_MEMORY ) */

	result = mount_file_system_free(
	          &file_system,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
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
	if( sub_file_entry != NULL )
	{
		mount_file_entry_free(
		 &sub_file_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

/* Tests the mount_file_entry functions with missing volumes
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_file_entry_missing_values(
     void )
{
	libcdata_array_t *volumes_array    = NULL;
	libcerror_error_t *error           = NULL;
	mount_file_entry_t *file_entry     = NULL;
	mount_file_entry_t *sub_file_entry = NULL;
	mount_file_system_t *file_system   = NULL;
	int number_of_sub_file_entries     = 0;
	int result                         = 0;
	int volume_value                   = 0;

	result = mount_file_system_initialize(
	          &file_system,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_append_volume(
	          file_system,
	          (libbde_volume_t *) &volume_value,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_initialize(
	          &file_entry,
	          file_system,
	          _SYSTEM_STRING( "" ),
	          0,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The volume is missing
	 */
	result = libcdata_array_set_entry_by_index(
	          file_system->volumes_array,
	          0,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          0,
	          &sub_file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* The volumes array is missing
	 */
	volumes_array              = file_system->volumes_array;
	file_system->volumes_array = NULL;

	result = mount_file_entry_get_number_of_sub_file_entries(
	          file_entry,
	          &number_of_sub_file_entries,
	          &error );

	file_system->volumes_array = volumes_array;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_free(
	          &file_system,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( file_system != NULL )
	{
		mount_file_system_free(
		 &file_system,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc BDE_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] BDE_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc BDE_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] BDE_TEST_ATTRIBUTE_UNUSED )
#endif
{
	BDE_TEST_UNREFERENCED_PARAMETER( argc )
	BDE_TEST_UNREFERENCED_PARAMETER( argv )

	BDE_TEST_RUN(
	 "mount_file_entry_initialize",
	 bde_test_tools_mount_file_entry_initialize );

	BDE_TEST_RUN(
	 "mount_file_entry_functions",
	 bde_test_tools_mount_file_entry_functions );

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	BDE_TEST_RUN(
	 "mount_file_entry_get_sub_file_entry_by_index_failures",
	 bde_test_tools_mount_file_entry_get_sub_file_entry_by_index_failures );

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )

	BDE_TEST_RUN(
	 "mount_file_entry_get_values_lock_errors",
	 bde_test_tools_mount_file_entry_get_values_lock_errors );

#endif /* defined( HAVE_BDE_TEST_RWLOCK_HOOKS ) */

	BDE_TEST_RUN(
	 "mount_file_entry internal errors",
	 bde_test_tools_mount_file_entry_internal_errors );

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

	BDE_TEST_RUN(
	 "mount_file_entry with missing volumes",
	 bde_test_tools_mount_file_entry_missing_values );

#endif /* defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
