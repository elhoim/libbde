/*
 * Tools mount_handle type test program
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
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_FCNTL_H )
#include <fcntl.h>
#endif

#if defined( HAVE_TERMIOS_H )
#include <termios.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "bde_test_libbde.h"
#include "bde_test_libcerror.h"
#include "bde_test_macros.h"
#include "bde_test_memory.h"
#include "bde_test_rwlock.h"
#include "bde_test_tools_synthetic_volume.h"
#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )
#include "../libbde/libbde_volume.h"
#endif
#include "bde_test_unused.h"

#include "../bdetools/mount_file_entry.h"
#include "../bdetools/mount_handle.h"

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H )
extern int posix_openpt( int flags );
extern int grantpt( int fd );
extern int unlockpt( int fd );
extern char *ptsname( int fd );
#endif

/* Tests the mount_handle_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_handle_copy_from_64_bit_in_decimal(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12345" ),
	          6,
	          &value_64bit,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 12345 );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "+512" ),
	          5,
	          &value_64bit,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_EQUAL_UINT64(
	 "value_64bit",
	 value_64bit,
	 (uint64_t) 512 );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "-42" ),
	          4,
	          &value_64bit,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          NULL,
	          6,
	          &value_64bit,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          (size_t) SSIZE_MAX + 1,
	          &value_64bit,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "123" ),
	          4,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12a" ),
	          4,
	          &value_64bit,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "1234567890123456789012" ),
	          23,
	          &value_64bit,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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

/* Tests the mount_handle_initialize and mount_handle_free functions
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	mount_handle_t *mount_handle    = NULL;
	int result                      = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 3;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "mount_handle",
	 mount_handle );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "mount_handle",
	 mount_handle );

	/* Test error cases
	 */
	result = mount_handle_initialize(
	          NULL,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	mount_handle = (mount_handle_t *) 0x12345678UL;

	result = mount_handle_initialize(
	          &mount_handle,
	          1,
	          &error );

	mount_handle = NULL;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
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

		result = mount_handle_initialize(
		          &mount_handle,
		          1,
		          &error );

		if( bde_test_malloc_attempts_before_fail != -1 )
		{
			bde_test_malloc_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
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
			 "mount_handle",
			 mount_handle );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		bde_test_memset_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          1,
		          &error );

		if( bde_test_memset_attempts_before_fail != -1 )
		{
			bde_test_memset_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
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
			 "mount_handle",
			 mount_handle );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_BDE_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests mount_handle setters, open, close, signal_abort, is_locked, get_file_entry_by_path
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_handle_functions(
     void )
{
	libcerror_error_t *error        = NULL;
	mount_file_entry_t *file_entry  = NULL;
	mount_handle_t *mount_handle    = NULL;
	int result                      = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 5;
	int test_number                 = 0;
#endif

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_mount_h.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_NONE,
	          0,
	          512 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_mount_h_locked.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC,
	          0,
	          0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bde_test_tools_create_synthetic_bek_file(
	          _SYSTEM_STRING( "bde_test_tools_mount_h.bek" ) );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test signal_abort and is_locked
	 */
	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_signal_abort(
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_is_locked(
	          mount_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_is_locked(
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_keys: 16-byte, 32-byte, 64-byte, 16:16, 32:32 and error cases
	 */
	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff:00112233445566778899aabbccddeeff" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff:00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_keys(
	          NULL,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_keys(
	          mount_handle,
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

		result = mount_handle_set_keys(
		          mount_handle,
		          _SYSTEM_STRING( "00112233445566778899aabbccddeeff:00112233445566778899aabbccddeeff" ),
		          &error );

		if( bde_test_malloc_attempts_before_fail != -1 )
		{
			bde_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
	bde_test_memset_attempts_before_fail = 0;

	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff" ),
	          &error );

	if( bde_test_memset_attempts_before_fail != -1 )
	{
		bde_test_memset_attempts_before_fail = -1;
	}
	else
	{
		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_BDE_TEST_MEMORY ) */

	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "a:b:c" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "0011" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff:0011" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "zzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff:0011" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff:zzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Re-set valid 32:32 keys for mount_handle_open
	 */
	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_offset, set_password, set_recovery_password, set_startup_key, set_path_prefix
	 */
	result = mount_handle_set_offset(
	          NULL,
	          _SYSTEM_STRING( "512" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_offset(
	          mount_handle,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_offset(
	          mount_handle,
	          _SYSTEM_STRING( "invalid" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_offset(
	          mount_handle,
	          _SYSTEM_STRING( "512" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_password(
	          NULL,
	          _SYSTEM_STRING( "password" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_password(
	          mount_handle,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_password(
	          mount_handle,
	          _SYSTEM_STRING( "password" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_recovery_password(
	          NULL,
	          _SYSTEM_STRING( "000000-000000-000000-000000-000000-000000-000000-000000" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_recovery_password(
	          mount_handle,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_recovery_password(
	          mount_handle,
	          _SYSTEM_STRING( "000000-000000-000000-000000-000000-000000-000000-000000" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_startup_key(
	          NULL,
	          _SYSTEM_STRING( "bde_test_tools_mount_h.bek" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_startup_key(
	          mount_handle,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_startup_key(
	          mount_handle,
	          _SYSTEM_STRING( "bde_test_tools_mount_h.bek" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_path_prefix(
	          NULL,
	          _SYSTEM_STRING( "/bde" ),
	          5,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          NULL,
	          5,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          _SYSTEM_STRING( "/bde" ),
	          5,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test mount_handle_open error cases
	 */
	result = mount_handle_open(
	          NULL,
	          _SYSTEM_STRING( "bde_test_tools_mount_h.raw" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "nonexistent_bde_volume.raw" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test mount_handle_open regular case (with offset=512, keys, password, recovery, startup key)
	 */
	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "bde_test_tools_mount_h.raw" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_file_entry_by_path: root, volume, trailing slash, missing, error cases
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/" ),
	          &file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/bde1" ),
	          &file_entry,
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

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/bde1/" ),
	          &file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/foo1" ),
	          &file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_get_file_entry_by_path(
	          NULL,
	          _SYSTEM_STRING( "/" ),
	          &file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          NULL,
	          &file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "" ),
	          &file_entry,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_close(
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Free while still open to exercise mount_handle_free auto-close
	 */
	result = mount_handle_free(
	          &mount_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test opening a locked volume in unattended mode -> must fail
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "bde_test_tools_mount_h_locked.raw" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open with invalid startup key path
	 */
	result = mount_handle_set_startup_key(
	          mount_handle,
	          _SYSTEM_STRING( "nonexistent.bek" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "bde_test_tools_mount_h_locked.raw" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	mount_handle->startup_key_path = NULL;

#if defined( HAVE_BDE_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		bde_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_open(
		          mount_handle,
		          _SYSTEM_STRING( "bde_test_tools_mount_h_locked.raw" ),
		          &error );

		if( bde_test_malloc_attempts_before_fail != -1 )
		{
			bde_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_BDE_TEST_MEMORY ) */

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "bde_test_tools_mount_h.raw" );
	remove(
	 "bde_test_tools_mount_h_locked.raw" );
	remove(
	 "bde_test_tools_mount_h.bek" );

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
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	remove(
	 "bde_test_tools_mount_h.raw" );
	remove(
	 "bde_test_tools_mount_h_locked.raw" );
	remove(
	 "bde_test_tools_mount_h.bek" );

	return( 0 );
}

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

/* Tests the mount_handle_open function with memory and read/write lock functions that fail
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_handle_open_failures(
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

	mount_handle_t    *mount_handle       = NULL;
	libcerror_error_t *error              = NULL;
	int               counter_index       = 0;
	int               result              = 0;
	int               test_number         = 0;

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_mount_f.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_NONE,
	          1,
	          0 );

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
			result = mount_handle_initialize(
			          &mount_handle,
			          1,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = mount_handle_set_path_prefix(
			          mount_handle,
			          _SYSTEM_STRING( "/bde" ),
			          5,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			*( fail_counters[ counter_index ] ) = test_number;

			result = mount_handle_open(
			          mount_handle,
			          _SYSTEM_STRING( "bde_test_tools_mount_f.raw" ),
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

				result = mount_handle_free(
				          &mount_handle,
				          &error );

				BDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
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

			result = mount_handle_free(
			          &mount_handle,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	remove(
	 "bde_test_tools_mount_f.raw" );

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
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	remove(
	 "bde_test_tools_mount_f.raw" );
	return( 0 );
}

/* Tests the mount_handle_get_file_entry_by_path function with memory and read/write lock functions that fail
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_handle_get_file_entry_by_path_failures(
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

	mount_handle_t     *mount_handle       = NULL;
	mount_file_entry_t *file_entry         = NULL;
	libcerror_error_t  *error              = NULL;
	int                counter_index       = 0;
	int                result              = 0;
	int                test_number         = 0;

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_mount_f.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_NONE,
	          1,
	          0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          _SYSTEM_STRING( "/bde" ),
	          5,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "bde_test_tools_mount_f.raw" ),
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

			result = mount_handle_get_file_entry_by_path(
			          mount_handle,
			          _SYSTEM_STRING( "/bde1" ),
			          &file_entry,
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

				if( file_entry != NULL )
				{
					result = mount_file_entry_free(
					          &file_entry,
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

			if( file_entry != NULL )
			{
				result = mount_file_entry_free(
				          &file_entry,
				          &error );

				BDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
		}
	}
	result = mount_handle_free(
	          &mount_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "bde_test_tools_mount_f.raw" );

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
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	remove(
	 "bde_test_tools_mount_f.raw" );
	return( 0 );
}

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H )

/* Opens a mount_handle with stdout and stderr redirected to /dev/null, since the tool prints to them
 * Returns the result of mount_handle_open or -2 if the output cannot be redirected
 */
int bde_test_tools_mount_handle_open_quietly(
     mount_handle_t *mount_handle,
     const system_character_t *filename,
     libcerror_error_t **error )
{
	int null_fd      = -1;
	int result       = -2;
	int saved_stderr = -1;
	int saved_stdout = -1;

	fflush(
	 stdout );
	fflush(
	 stderr );

	null_fd = open(
	           "/dev/null",
	           O_WRONLY );

	saved_stdout = dup(
	                STDOUT_FILENO );

	saved_stderr = dup(
	                STDERR_FILENO );

	if( ( null_fd != -1 )
	 && ( saved_stdout != -1 )
	 && ( saved_stderr != -1 )
	 && ( dup2(
	       null_fd,
	       STDOUT_FILENO ) != -1 )
	 && ( dup2(
	       null_fd,
	       STDERR_FILENO ) != -1 ) )
	{
		result = mount_handle_open(
		          mount_handle,
		          filename,
		          error );

		fflush(
		 stdout );
		fflush(
		 stderr );
	}
	if( saved_stdout != -1 )
	{
		dup2(
		 saved_stdout,
		 STDOUT_FILENO );
		close(
		 saved_stdout );
	}
	if( saved_stderr != -1 )
	{
		dup2(
		 saved_stderr,
		 STDERR_FILENO );
		close(
		 saved_stderr );
	}
	if( null_fd != -1 )
	{
		close(
		 null_fd );
	}
	return( result );
}

/* Tests the mount_handle_open function of a locked volume, which prompts for a password
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_handle_open_password_prompt(
     void )
{
	struct termios slave_termios;

	mount_handle_t    *mount_handle = NULL;
	libcerror_error_t *error        = NULL;
	char              *slave_name   = NULL;
	ssize_t           write_count   = 0;
	int               master_fd     = -1;
	int               null_fd       = -1;
	int               result        = 0;
	int               saved_stdin   = -1;
	int               slave_fd      = -1;

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	int not_triggered              = 0;
	int test_number                = 0;
#endif

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_mount_p.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC,
	          0,
	          0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	saved_stdin = dup(
	               STDIN_FILENO );

	BDE_TEST_ASSERT_NOT_EQUAL_INT(
	 "saved_stdin",
	 saved_stdin,
	 -1 );

	/* The password cannot be retrieved if stdin is not a terminal
	 */
	null_fd = open(
	           "/dev/null",
	           O_RDONLY );

	BDE_TEST_ASSERT_NOT_EQUAL_INT(
	 "null_fd",
	 null_fd,
	 -1 );

	result = dup2(
	          null_fd,
	          STDIN_FILENO );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 STDIN_FILENO );

	result = mount_handle_initialize(
	          &mount_handle,
	          0,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bde_test_tools_mount_handle_open_quietly(
	          mount_handle,
	          _SYSTEM_STRING( "bde_test_tools_mount_p.raw" ),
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

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Provide the password via a pseudo-terminal
	 */
	master_fd = posix_openpt(
	             O_RDWR | O_NOCTTY );

	if( ( master_fd != -1 )
	 && ( grantpt( master_fd ) == 0 )
	 && ( unlockpt( master_fd ) == 0 ) )
	{
		slave_name = ptsname(
		              master_fd );

		if( slave_name != NULL )
		{
			slave_fd = open(
			            slave_name,
			            O_RDWR | O_NOCTTY );
		}
	}
	if( slave_fd != -1 )
	{
		result = tcgetattr(
		          slave_fd,
		          &slave_termios );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		slave_termios.c_lflag      &= ~( ECHO | ICANON );
		slave_termios.c_cc[ VMIN ]  = 1;
		slave_termios.c_cc[ VTIME ] = 0;

		result = tcsetattr(
		          slave_fd,
		          TCSANOW,
		          &slave_termios );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = dup2(
		          slave_fd,
		          STDIN_FILENO );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 STDIN_FILENO );

		/* An empty password is ignored, the volume remains locked
		 */
		clearerr(
		 stdin );

		write_count = write(
		               master_fd,
		               "\n",
		               1 );

		BDE_TEST_ASSERT_EQUAL_SSIZE(
		 "write_count",
		 write_count,
		 (ssize_t) 1 );

		result = mount_handle_initialize(
		          &mount_handle,
		          0,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = bde_test_tools_mount_handle_open_quietly(
		          mount_handle,
		          _SYSTEM_STRING( "bde_test_tools_mount_p.raw" ),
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

		result = mount_handle_free(
		          &mount_handle,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Unlocking fails since the volume has no password protector
		 */
		clearerr(
		 stdin );

		write_count = write(
		               master_fd,
		               "password\n",
		               9 );

		BDE_TEST_ASSERT_EQUAL_SSIZE(
		 "write_count",
		 write_count,
		 (ssize_t) 9 );

		result = mount_handle_initialize(
		          &mount_handle,
		          0,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = bde_test_tools_mount_handle_open_quietly(
		          mount_handle,
		          _SYSTEM_STRING( "bde_test_tools_mount_p.raw" ),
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

		result = mount_handle_free(
		          &mount_handle,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )

		/* The second write lock is that of setting the password
		 */
		write_count = write(
		               master_fd,
		               "password\n",
		               9 );

		BDE_TEST_ASSERT_EQUAL_SSIZE(
		 "write_count",
		 write_count,
		 (ssize_t) 9 );

		clearerr(
		 stdin );

		result = mount_handle_initialize(
		          &mount_handle,
		          0,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = mount_handle_set_path_prefix(
		          mount_handle,
		          _SYSTEM_STRING( "/bde" ),
		          5,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		bde_test_pthread_rwlock_wrlock_attempts_before_fail = 1;

		result = bde_test_tools_mount_handle_open_quietly(
		          mount_handle,
		          _SYSTEM_STRING( "bde_test_tools_mount_p.raw" ),
		          &error );

		bde_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = mount_handle_free(
		          &mount_handle,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

#endif /* defined( HAVE_BDE_TEST_RWLOCK_HOOKS ) */

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

		/* Every memset fails once, up to the last one. The volume cannot be unlocked either way
		 */
		for( test_number = 0;
		     test_number < 256;
		     test_number++ )
		{
			write_count = write(
			               master_fd,
			               "password\n",
			               9 );

			BDE_TEST_ASSERT_EQUAL_SSIZE(
			 "write_count",
			 write_count,
			 (ssize_t) 9 );

			clearerr(
			 stdin );

			result = mount_handle_initialize(
			          &mount_handle,
			          0,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = mount_handle_set_path_prefix(
			          mount_handle,
			          _SYSTEM_STRING( "/bde" ),
			          5,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			bde_test_memset_attempts_before_fail = test_number;

			result = bde_test_tools_mount_handle_open_quietly(
			          mount_handle,
			          _SYSTEM_STRING( "bde_test_tools_mount_p.raw" ),
			          &error );

			not_triggered = ( bde_test_memset_attempts_before_fail != -1 );

			bde_test_memset_attempts_before_fail = -1;

			/* The password can remain in the input if the prompt was not reached
			 */
			tcflush(
			 slave_fd,
			 TCIFLUSH );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			BDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );

			result = mount_handle_free(
			          &mount_handle,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			if( not_triggered != 0 )
			{
				break;
			}
		}
		BDE_TEST_ASSERT_LESS_THAN_INT(
		 "test_number",
		 test_number,
		 256 );

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

		close(
		 slave_fd );

		slave_fd = -1;
	}
	if( master_fd != -1 )
	{
		close(
		 master_fd );

		master_fd = -1;
	}
	result = dup2(
	          saved_stdin,
	          STDIN_FILENO );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 STDIN_FILENO );

	close(
	 saved_stdin );
	close(
	 null_fd );

	remove(
	 "bde_test_tools_mount_p.raw" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	if( saved_stdin != -1 )
	{
		dup2(
		 saved_stdin,
		 STDIN_FILENO );
		close(
		 saved_stdin );
	}
	if( slave_fd != -1 )
	{
		close(
		 slave_fd );
	}
	if( master_fd != -1 )
	{
		close(
		 master_fd );
	}
	if( null_fd != -1 )
	{
		close(
		 null_fd );
	}
	remove(
	 "bde_test_tools_mount_p.raw" );

	return( 0 );
}

#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H ) */

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

/* Tests the mount_handle_set_keys function with memory functions that fail
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_handle_set_keys_memory_errors(
     void )
{
	int               *fail_counters[ 4 ] = {
		&bde_test_malloc_attempts_before_fail,
		&bde_test_memcpy_attempts_before_fail,
		&bde_test_memset_attempts_before_fail,
		&bde_test_realloc_attempts_before_fail };
	mount_handle_t    *mount_handle       = NULL;
	libcerror_error_t *error              = NULL;
	int               counter_index       = 0;
	int               result              = 0;
	int               test_number         = 0;

	for( counter_index = 0;
	     counter_index < 4;
	     counter_index++ )
	{
		for( test_number = 0;
		     test_number < 256;
		     test_number++ )
		{
			result = mount_handle_initialize(
			          &mount_handle,
			          1,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = mount_handle_set_path_prefix(
			          mount_handle,
			          _SYSTEM_STRING( "/bde" ),
			          5,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			*( fail_counters[ counter_index ] ) = test_number;

			result = mount_handle_set_keys(
			          mount_handle,
			          _SYSTEM_STRING( "00112233445566778899aabbccddeeff:ffeeddccbbaa99887766554433221100" ),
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

				result = mount_handle_free(
				          &mount_handle,
				          &error );

				BDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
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

			result = mount_handle_free(
			          &mount_handle,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	return( 1 );

on_error:
	bde_test_malloc_attempts_before_fail  = -1;
	bde_test_memcpy_attempts_before_fail  = -1;
	bde_test_memset_attempts_before_fail  = -1;
	bde_test_realloc_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )

/* Tests the mount_handle_open function with credentials with read/write lock functions that fail
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_handle_open_with_credentials_lock_errors(
     void )
{
	int               *fail_counters[ 3 ] = {
		&bde_test_pthread_rwlock_rdlock_attempts_before_fail,
		&bde_test_pthread_rwlock_wrlock_attempts_before_fail,
		&bde_test_pthread_rwlock_unlock_attempts_before_fail };
	mount_handle_t    *mount_handle       = NULL;
	libcerror_error_t *error              = NULL;
	int               counter_index       = 0;
	int               result              = 0;
	int               test_number         = 0;

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_mount_c.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_NONE,
	          1,
	          0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( counter_index = 0;
	     counter_index < 3;
	     counter_index++ )
	{
		for( test_number = 0;
		     test_number < 256;
		     test_number++ )
		{
			result = mount_handle_initialize(
			          &mount_handle,
			          1,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = mount_handle_set_path_prefix(
			          mount_handle,
			          _SYSTEM_STRING( "/bde" ),
			          5,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = mount_handle_set_keys(
			          mount_handle,
			          _SYSTEM_STRING( "00112233445566778899aabbccddeeff:ffeeddccbbaa99887766554433221100" ),
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = mount_handle_set_password(
			          mount_handle,
			          _SYSTEM_STRING( "password" ),
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = mount_handle_set_recovery_password(
			          mount_handle,
			          _SYSTEM_STRING( "000011-000022-000033-000044-000055-000066-000077-000088" ),
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			*( fail_counters[ counter_index ] ) = test_number;

			result = mount_handle_open(
			          mount_handle,
			          _SYSTEM_STRING( "bde_test_tools_mount_c.raw" ),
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

				result = mount_handle_free(
				          &mount_handle,
				          &error );

				BDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
				break;
			}
			/* Not every failure is fatal, some are ignored by the function or a library it uses
			 */
			if( result != 1 )
			{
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
			result = mount_handle_free(
			          &mount_handle,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	remove(
	 "bde_test_tools_mount_c.raw" );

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
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	remove(
	 "bde_test_tools_mount_c.raw" );
	return( 0 );
}

#endif /* defined( HAVE_BDE_TEST_RWLOCK_HOOKS ) */

/* Tests the mount_handle_open function with invalid keys and volume offset
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_handle_open_invalid_values(
     void )
{
	mount_handle_t    *mount_handle = NULL;
	libcerror_error_t *error        = NULL;
	int               result        = 0;

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_mount_c.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_NONE,
	          1,
	          0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The full volume encryption key and tweak key differ in size
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          _SYSTEM_STRING( "/bde" ),
	          5,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff:00112233445566778899aabbccddeeff" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "bde_test_tools_mount_c.raw" ),
	          &error );BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The volume offset is negative
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          _SYSTEM_STRING( "/bde" ),
	          5,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	mount_handle->volume_offset = -1;

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "bde_test_tools_mount_c.raw" ),
	          &error );BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "bde_test_tools_mount_c.raw" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	remove(
	 "bde_test_tools_mount_c.raw" );
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

/* Tests the mount_handle functions with invalid internal values
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_handle_internal_errors(
     void )
{
	libbde_io_handle_t *io_handle    = NULL;
	libbde_volume_t *bde_volume      = NULL;
	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	mount_handle_t *mount_handle     = NULL;
	int result                       = 0;

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_mount_i.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_NONE,
	          0,
	          0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          _SYSTEM_STRING( "/bde" ),
	          5,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Keys that are not base16 encoded, as a single 512-bit value
	 */
	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "zz00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff00112233445566778899aabbccddee" ),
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

	/* Keys that are not base16 encoded, as one or two 128-bit values
	 */
	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "zz112233445566778899aabbccddeeff" ),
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

	result = mount_handle_set_keys(
	          mount_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff:zz112233445566778899aabbccddeeff" ),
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

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "bde_test_tools_mount_i.raw" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_system_get_volume_by_index(
	          mount_handle->file_system,
	          0,
	          &bde_volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The volume cannot be signaled to abort without its IO handle
	 */
	io_handle                                              = ( (libbde_internal_volume_t *) bde_volume )->io_handle;
	( (libbde_internal_volume_t *) bde_volume )->io_handle = NULL;

	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	( (libbde_internal_volume_t *) bde_volume )->io_handle = io_handle;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	result = mount_handle_initialize(
	          &mount_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          _SYSTEM_STRING( "/bde" ),
	          5,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The file system is missing
	 */
	file_system               = mount_handle->file_system;
	mount_handle->file_system = NULL;

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "bde_test_tools_mount_i.raw" ),
	          &error );

	mount_handle->file_system = file_system;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	mount_handle->file_system = NULL;

	result = mount_handle_close(
	          mount_handle,
	          &error );

	mount_handle->file_system = file_system;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "bde_test_tools_mount_i.raw" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	remove(
	 "bde_test_tools_mount_i.raw" );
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
	 "mount_handle_system_string_copy_from_64_bit_in_decimal",
	 bde_test_tools_mount_handle_copy_from_64_bit_in_decimal );

	BDE_TEST_RUN(
	 "mount_handle_initialize",
	 bde_test_tools_mount_handle_initialize );

	BDE_TEST_RUN(
	 "mount_handle_functions",
	 bde_test_tools_mount_handle_functions );

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	BDE_TEST_RUN(
	 "mount_handle_open_failures",
	 bde_test_tools_mount_handle_open_failures );

	BDE_TEST_RUN(
	 "mount_handle_get_file_entry_by_path_failures",
	 bde_test_tools_mount_handle_get_file_entry_by_path_failures );

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H )

	BDE_TEST_RUN(
	 "mount_handle_open with password prompt",
	 bde_test_tools_mount_handle_open_password_prompt );

#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H ) */

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	BDE_TEST_RUN(
	 "mount_handle_set_keys_memory_errors",
	 bde_test_tools_mount_handle_set_keys_memory_errors );

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )

	BDE_TEST_RUN(
	 "mount_handle_open_with_credentials_lock_errors",
	 bde_test_tools_mount_handle_open_with_credentials_lock_errors );

#endif /* defined( HAVE_BDE_TEST_RWLOCK_HOOKS ) */

	BDE_TEST_RUN(
	 "mount_handle_open with invalid values",
	 bde_test_tools_mount_handle_open_invalid_values );

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

	BDE_TEST_RUN(
	 "mount_handle internal errors",
	 bde_test_tools_mount_handle_internal_errors );

#endif /* defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
