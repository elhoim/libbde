/*
 * Tools info_handle type test program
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

#include "../bdetools/info_handle.h"

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H )
extern int posix_openpt( int flags );
extern int grantpt( int fd );
extern int unlockpt( int fd );
extern char *ptsname( int fd );
#endif

/* Tests the bdetools_system_string_copy_from_64_bit_in_decimal function
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_info_handle_copy_from_64_bit_in_decimal(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = bdetools_system_string_copy_from_64_bit_in_decimal(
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

	result = bdetools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "+512" ),
	          5,
	          &value_64bit,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bdetools_system_string_copy_from_64_bit_in_decimal(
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
	result = bdetools_system_string_copy_from_64_bit_in_decimal(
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

	result = bdetools_system_string_copy_from_64_bit_in_decimal(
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

	result = bdetools_system_string_copy_from_64_bit_in_decimal(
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

	result = bdetools_system_string_copy_from_64_bit_in_decimal(
	          _SYSTEM_STRING( "12x" ),
	          4,
	          &value_64bit,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = bdetools_system_string_copy_from_64_bit_in_decimal(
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

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
	          NULL,
	          1,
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	info_handle = NULL;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_BDE_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		bde_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          1,
		          &error );

		if( bde_test_malloc_attempts_before_fail != -1 )
		{
			bde_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

			BDE_TEST_ASSERT_IS_NOT_NULL(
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
		bde_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          1,
		          &error );

		if( bde_test_memset_attempts_before_fail != -1 )
		{
			bde_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

			BDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests info_handle setters, open, close, and fprint functions
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_info_handle_functions(
     void )
{
	uint8_t guid_data[ 16 ] = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10
	};
	uint16_t encryption_methods[ 7 ] = {
		LIBBDE_ENCRYPTION_METHOD_NONE,
		LIBBDE_ENCRYPTION_METHOD_AES_128_CBC_DIFFUSER,
		LIBBDE_ENCRYPTION_METHOD_AES_256_CBC_DIFFUSER,
		LIBBDE_ENCRYPTION_METHOD_AES_128_CBC,
		LIBBDE_ENCRYPTION_METHOD_AES_256_CBC,
		LIBBDE_ENCRYPTION_METHOD_AES_128_XTS,
		LIBBDE_ENCRYPTION_METHOD_AES_256_XTS
	};

	FILE *output_stream             = NULL;
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	size_t method_index             = 0;
	int result                      = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 5;
	int test_number                 = 0;
#endif

	result = bde_test_tools_create_synthetic_bek_file(
	          _SYSTEM_STRING( "bde_test_tools_info_h.bek" ) );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	output_stream = file_stream_open(
	                 _SYSTEM_STRING( "bde_test_tools_info_h.log" ),
	                 FILE_STREAM_OPEN_WRITE );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = output_stream;

	/* Test signal_abort error and regular cases
	 */
	result = info_handle_signal_abort(
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test set_keys regular and error cases
	 */
	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff:00112233445566778899aabbccddeeff" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff:00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_keys(
	          NULL,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_keys(
	          info_handle,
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

		result = info_handle_set_keys(
		          info_handle,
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

	result = info_handle_set_keys(
	          info_handle,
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

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "a:b:c" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "0011" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff:0011" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "zzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff:0011" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff:zzzzzzzzzzzzzzzzzzzzzzzzzzzzzzzz" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_password, set_recovery_password, set_startup_key, set_volume_offset
	 */
	result = info_handle_set_password(
	          NULL,
	          _SYSTEM_STRING( "password" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_password(
	          info_handle,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_password(
	          info_handle,
	          _SYSTEM_STRING( "password" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_recovery_password(
	          NULL,
	          _SYSTEM_STRING( "000000-000000-000000-000000-000000-000000-000000-000000" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_recovery_password(
	          info_handle,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_recovery_password(
	          info_handle,
	          _SYSTEM_STRING( "000000-000000-000000-000000-000000-000000-000000-000000" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_startup_key(
	          NULL,
	          _SYSTEM_STRING( "bde_test_tools_info_h.bek" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_startup_key(
	          info_handle,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_startup_key(
	          info_handle,
	          _SYSTEM_STRING( "bde_test_tools_info_h.bek" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_volume_offset(
	          NULL,
	          _SYSTEM_STRING( "512" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_volume_offset(
	          info_handle,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "invalid" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_volume_offset(
	          info_handle,
	          _SYSTEM_STRING( "512" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test filetime_value_fprint and guid_value_fprint
	 */
	result = info_handle_filetime_value_fprint(
	          NULL,
	          "Time",
	          0,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_filetime_value_fprint(
	          info_handle,
	          "Time",
	          0,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_filetime_value_fprint(
	          info_handle,
	          "Time",
	          132000000000000000ULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_guid_value_fprint(
	          NULL,
	          "GUID",
	          guid_data,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_guid_value_fprint(
	          info_handle,
	          "GUID",
	          guid_data,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_BDE_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		bde_test_malloc_attempts_before_fail = test_number;

		result = info_handle_filetime_value_fprint(
		          info_handle,
		          "Time",
		          132000000000000000ULL,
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
	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		bde_test_malloc_attempts_before_fail = test_number;

		result = info_handle_guid_value_fprint(
		          info_handle,
		          "GUID",
		          guid_data,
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

	/* Test open/close/volume_fprint error cases
	 */
	result = info_handle_open(
	          NULL,
	          _SYSTEM_STRING( "bde_test_tools_info_h.raw" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open(
	          info_handle,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open(
	          info_handle,
	          _SYSTEM_STRING( "nonexistent_bde_volume.raw" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close(
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_volume_fprint(
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open, signal_abort, volume_fprint, and close across all encryption methods and key protectors
	 */
	for( method_index = 0;
	     method_index < 7;
	     method_index++ )
	{
		result = bde_test_tools_create_synthetic_volume_file(
		          _SYSTEM_STRING( "bde_test_tools_info_h.raw" ),
		          encryption_methods[ method_index ],
		          ( method_index == 0 ) ? 1 : 0,
		          512 );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( method_index == 0 )
		{
			result = info_handle_set_keys(
			          info_handle,
			          _SYSTEM_STRING( "00112233445566778899aabbccddeeff" ),
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		else
		{
			info_handle->full_volume_encryption_key_size = 0;
			info_handle->tweak_key_size                  = 0;
			info_handle->user_password                   = NULL;
			info_handle->user_password_length            = 0;
			info_handle->recovery_password               = NULL;
			info_handle->recovery_password_length        = 0;
			info_handle->startup_key_path                = NULL;
		}
		result = info_handle_open(
		          info_handle,
		          _SYSTEM_STRING( "bde_test_tools_info_h.raw" ),
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		if( method_index == 0 )
		{
			result = info_handle_open(
			          info_handle,
			          _SYSTEM_STRING( "bde_test_tools_info_h.raw" ),
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );

			result = info_handle_signal_abort(
			          info_handle,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

#if defined( HAVE_BDE_TEST_MEMORY )
			for( test_number = 0;
			     test_number < number_of_malloc_fail_tests;
			     test_number++ )
			{
				bde_test_malloc_attempts_before_fail = test_number;

				result = info_handle_volume_fprint(
				          info_handle,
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
		}
		result = info_handle_volume_fprint(
		          info_handle,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_close(
		          info_handle,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
#if defined( HAVE_BDE_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		bde_test_malloc_attempts_before_fail = test_number;

		result = info_handle_open(
		          info_handle,
		          _SYSTEM_STRING( "bde_test_tools_info_h.raw" ),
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
		if( result == 1 )
		{
			result = info_handle_close(
			          info_handle,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
	}
#endif /* defined( HAVE_BDE_TEST_MEMORY ) */

	/* Test open with invalid startup key path
	 */
	result = info_handle_set_startup_key(
	          info_handle,
	          _SYSTEM_STRING( "nonexistent.bek" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_open(
	          info_handle,
	          _SYSTEM_STRING( "bde_test_tools_info_h.raw" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	info_handle->startup_key_path = NULL;

	/* Test open on valid volume and free while still open
	 */
	result = info_handle_open(
	          info_handle,
	          _SYSTEM_STRING( "bde_test_tools_info_h.raw" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = file_stream_close(
	          output_stream );

	output_stream = NULL;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "bde_test_tools_info_h.raw" );
	remove(
	 "bde_test_tools_info_h.bek" );
	remove(
	 "bde_test_tools_info_h.log" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	remove(
	 "bde_test_tools_info_h.raw" );
	remove(
	 "bde_test_tools_info_h.bek" );
	remove(
	 "bde_test_tools_info_h.log" );

	return( 0 );
}

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

/* Tests the info_handle_open function with memory and read/write lock functions that fail
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_info_handle_open_failures(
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

	info_handle_t     *info_handle        = NULL;
	FILE              *output_stream      = NULL;
	libcerror_error_t *error              = NULL;
	int               counter_index       = 0;
	int               result              = 0;
	int               test_number         = 0;

	output_stream = file_stream_open(
	                 "bde_test_tools_info_f.log",
	                 FILE_STREAM_OPEN_WRITE );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_info_f.raw" ),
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
			result = info_handle_initialize(
			          &info_handle,
			          1,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			info_handle->notify_stream = output_stream;

			*( fail_counters[ counter_index ] ) = test_number;

			result = info_handle_open(
			          info_handle,
			          _SYSTEM_STRING( "bde_test_tools_info_f.raw" ),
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

				result = info_handle_free(
				          &info_handle,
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

			result = info_handle_free(
			          &info_handle,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	file_stream_close(
	 output_stream );

	remove(
	 "bde_test_tools_info_f.raw" );
	remove(
	 "bde_test_tools_info_f.log" );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	remove(
	 "bde_test_tools_info_f.raw" );
	remove(
	 "bde_test_tools_info_f.log" );
	return( 0 );
}

/* Tests the info_handle_volume_fprint function with memory and read/write lock functions that fail
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_info_handle_volume_fprint_failures(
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

	info_handle_t     *info_handle        = NULL;
	FILE              *output_stream      = NULL;
	libcerror_error_t *error              = NULL;
	int               counter_index       = 0;
	int               result              = 0;
	int               test_number         = 0;

	output_stream = file_stream_open(
	                 "bde_test_tools_info_f.log",
	                 FILE_STREAM_OPEN_WRITE );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_info_f.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_NONE,
	          1,
	          0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = output_stream;

	result = info_handle_open(
	          info_handle,
	          _SYSTEM_STRING( "bde_test_tools_info_f.raw" ),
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

			result = info_handle_volume_fprint(
			          info_handle,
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
		}
	}
	result = info_handle_free(
	          &info_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream_close(
	 output_stream );

	remove(
	 "bde_test_tools_info_f.raw" );
	remove(
	 "bde_test_tools_info_f.log" );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	remove(
	 "bde_test_tools_info_f.raw" );
	remove(
	 "bde_test_tools_info_f.log" );
	return( 0 );
}

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H )

/* Opens a info_handle with stdout and stderr redirected to /dev/null, since the tool prints to them
 * Returns the result of info_handle_open or -2 if the output cannot be redirected
 */
int bde_test_tools_info_handle_open_quietly(
     info_handle_t *info_handle,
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
		result = info_handle_open(
		          info_handle,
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

/* Tests the info_handle_open function of a locked volume, which prompts for a password
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_info_handle_open_password_prompt(
     void )
{
	struct termios slave_termios;

	info_handle_t     *info_handle = NULL;
	libcerror_error_t *error       = NULL;
	char              *slave_name  = NULL;
	ssize_t           write_count  = 0;
	int               master_fd    = -1;
	int               null_fd      = -1;
	int               result       = 0;
	int               saved_stdin  = -1;
	int               slave_fd     = -1;

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	int not_triggered              = 0;
	int test_number                = 0;
#endif

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_info_p.raw" ),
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

	result = info_handle_initialize(
	          &info_handle,
	          0,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bde_test_tools_info_handle_open_quietly(
	          info_handle,
	          _SYSTEM_STRING( "bde_test_tools_info_p.raw" ),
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

	result = info_handle_free(
	          &info_handle,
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

		/* An empty password is ignored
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

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = bde_test_tools_info_handle_open_quietly(
		          info_handle,
		          _SYSTEM_STRING( "bde_test_tools_info_p.raw" ),
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_free(
		          &info_handle,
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

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = bde_test_tools_info_handle_open_quietly(
		          info_handle,
		          _SYSTEM_STRING( "bde_test_tools_info_p.raw" ),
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

		result = info_handle_free(
		          &info_handle,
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

		result = info_handle_initialize(
		          &info_handle,
		          0,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		bde_test_pthread_rwlock_wrlock_attempts_before_fail = 1;

		result = bde_test_tools_info_handle_open_quietly(
		          info_handle,
		          _SYSTEM_STRING( "bde_test_tools_info_p.raw" ),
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

		result = info_handle_free(
		          &info_handle,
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

			result = info_handle_initialize(
			          &info_handle,
			          0,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			bde_test_memset_attempts_before_fail = test_number;

			result = bde_test_tools_info_handle_open_quietly(
			          info_handle,
			          _SYSTEM_STRING( "bde_test_tools_info_p.raw" ),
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

			result = info_handle_free(
			          &info_handle,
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
	 "bde_test_tools_info_p.raw" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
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
	 "bde_test_tools_info_p.raw" );

	return( 0 );
}

#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H ) */

/* Prints the volume information of a synthetic volume into a buffer
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_info_handle_print_synthetic_volume(
     const system_character_t *filename,
     char *output,
     size_t output_size )
{
	FILE              *output_stream = NULL;
	info_handle_t     *info_handle   = NULL;
	libcerror_error_t *error         = NULL;
	size_t            read_count     = 0;
	int               result         = 0;

	output_stream = file_stream_open(
	                 "bde_test_tools_info_v.log",
	                 FILE_STREAM_OPEN_WRITE );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = output_stream;

	result = info_handle_open(
	          info_handle,
	          filename,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_volume_fprint(
	          info_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = file_stream_close(
	          output_stream );

	output_stream = NULL;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	output_stream = file_stream_open(
	                 "bde_test_tools_info_v.log",
	                 FILE_STREAM_OPEN_READ );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	read_count = file_stream_read(
	              output_stream,
	              output,
	              output_size - 1 );

	output[ read_count ] = 0;

	file_stream_close(
	 output_stream );

	remove(
	 "bde_test_tools_info_v.log" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	remove(
	 "bde_test_tools_info_v.log" );

	return( 0 );
}

/* Tests the info_handle_volume_fprint function with an unknown encryption method and a small volume
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_info_handle_volume_fprint_variants(
     void )
{
	char output[ 2048 ];
	uint8_t number_of_sectors[ 8 ] = { 0 };

	FILE   *file_stream = NULL;
	size_t write_count  = 0;
	int    result       = 0;

	/* The volume remains locked since the encryption method is not supported
	 */
	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_info_v.raw" ),
	          0x9999,
	          0,
	          0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bde_test_tools_info_handle_print_synthetic_volume(
	          _SYSTEM_STRING( "bde_test_tools_info_v.raw" ),
	          output,
	          2048 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "unknown encryption method",
	 narrow_string_search_string(
	  output,
	  "Unknown",
	  2048 ) );

	/* A volume size smaller than 1024 bytes is printed in bytes
	 */
	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_info_v.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_NONE,
	          0,
	          0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream = file_stream_open(
	               "bde_test_tools_info_v.raw",
	               "r+b" );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	/* The number of sectors in the NTFS boot sector
	 */
	result = file_stream_seek_offset(
	          file_stream,
	          8192 + 40,
	          SEEK_SET );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	number_of_sectors[ 0 ] = 0;

	write_count = file_stream_write(
	               file_stream,
	               number_of_sectors,
	               8 );

	BDE_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 (size_t) 8 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = bde_test_tools_info_handle_print_synthetic_volume(
	          _SYSTEM_STRING( "bde_test_tools_info_v.raw" ),
	          output,
	          2048 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume size",
	 narrow_string_search_string(
	  output,
	  ": 512 B (512 bytes)",
	  2048 ) );

	remove(
	 "bde_test_tools_info_v.raw" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "bde_test_tools_info_v.raw" );

	return( 0 );
}

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

/* Tests the info_handle_set_keys function with memory functions that fail
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_info_handle_set_keys_memory_errors(
     void )
{
	int               *fail_counters[ 4 ] = {
		&bde_test_malloc_attempts_before_fail,
		&bde_test_memcpy_attempts_before_fail,
		&bde_test_memset_attempts_before_fail,
		&bde_test_realloc_attempts_before_fail };
	info_handle_t     *info_handle        = NULL;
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
			result = info_handle_initialize(
			          &info_handle,
			          1,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			*( fail_counters[ counter_index ] ) = test_number;

			result = info_handle_set_keys(
			          info_handle,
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

				result = info_handle_free(
				          &info_handle,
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

			result = info_handle_free(
			          &info_handle,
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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )

/* Tests the info_handle_open function with credentials with read/write lock functions that fail
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_info_handle_open_with_credentials_lock_errors(
     void )
{
	int               *fail_counters[ 3 ] = {
		&bde_test_pthread_rwlock_rdlock_attempts_before_fail,
		&bde_test_pthread_rwlock_wrlock_attempts_before_fail,
		&bde_test_pthread_rwlock_unlock_attempts_before_fail };
	info_handle_t     *info_handle        = NULL;
	libcerror_error_t *error              = NULL;
	int               counter_index       = 0;
	int               result              = 0;
	int               test_number         = 0;

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_info_c.raw" ),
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
			result = info_handle_initialize(
			          &info_handle,
			          1,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = info_handle_set_keys(
			          info_handle,
			          _SYSTEM_STRING( "00112233445566778899aabbccddeeff:ffeeddccbbaa99887766554433221100" ),
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = info_handle_set_password(
			          info_handle,
			          _SYSTEM_STRING( "password" ),
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = info_handle_set_recovery_password(
			          info_handle,
			          _SYSTEM_STRING( "000011-000022-000033-000044-000055-000066-000077-000088" ),
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			*( fail_counters[ counter_index ] ) = test_number;

			result = info_handle_open(
			          info_handle,
			          _SYSTEM_STRING( "bde_test_tools_info_c.raw" ),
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

				result = info_handle_free(
				          &info_handle,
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
			result = info_handle_free(
			          &info_handle,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	remove(
	 "bde_test_tools_info_c.raw" );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	remove(
	 "bde_test_tools_info_c.raw" );
	return( 0 );
}

/* Tests the info_handle_close function with read/write lock functions that fail
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_info_handle_close_lock_errors(
     void )
{
	int               *fail_counters[ 3 ] = {
		&bde_test_pthread_rwlock_rdlock_attempts_before_fail,
		&bde_test_pthread_rwlock_wrlock_attempts_before_fail,
		&bde_test_pthread_rwlock_unlock_attempts_before_fail };
	info_handle_t     *info_handle        = NULL;
	libcerror_error_t *error              = NULL;
	int               counter_index       = 0;
	int               result              = 0;
	int               test_number         = 0;

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_info_c.raw" ),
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
			result = info_handle_initialize(
			          &info_handle,
			          1,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = info_handle_open(
			          info_handle,
			          _SYSTEM_STRING( "bde_test_tools_info_c.raw" ),
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			*( fail_counters[ counter_index ] ) = test_number;

			result = info_handle_close(
			          info_handle,
			          &error );

			if( *( fail_counters[ counter_index ] ) != -1 )
			{
				*( fail_counters[ counter_index ] ) = -1;

				/* The function succeeds without a failure
				 */
				BDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 0 );

				BDE_TEST_ASSERT_IS_NULL(
				 "error",
				 error );

				result = info_handle_free(
				          &info_handle,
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

			result = info_handle_free(
			          &info_handle,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	remove(
	 "bde_test_tools_info_c.raw" );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	remove(
	 "bde_test_tools_info_c.raw" );
	return( 0 );
}

#endif /* defined( HAVE_BDE_TEST_RWLOCK_HOOKS ) */

/* Tests the info_handle_open function with invalid keys and volume offset
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_info_handle_open_invalid_values(
     void )
{
	info_handle_t     *info_handle = NULL;
	libcerror_error_t *error       = NULL;
	int               result       = 0;

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_info_c.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_NONE,
	          1,
	          0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The full volume encryption key and tweak key differ in size
	 */
	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_keys(
	          info_handle,
	          _SYSTEM_STRING( "00112233445566778899aabbccddeeff00112233445566778899aabbccddeeff:00112233445566778899aabbccddeeff" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_open(
	          info_handle,
	          _SYSTEM_STRING( "bde_test_tools_info_c.raw" ),
	          &error );BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The volume offset is negative
	 */
	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->volume_offset = -1;

	result = info_handle_open(
	          info_handle,
	          _SYSTEM_STRING( "bde_test_tools_info_c.raw" ),
	          &error );BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "bde_test_tools_info_c.raw" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	remove(
	 "bde_test_tools_info_c.raw" );
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

/* Tests the info_handle functions with invalid internal values
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_info_handle_internal_errors(
     void )
{
	info_handle_t *info_handle    = NULL;
	libbde_io_handle_t *io_handle = NULL;
	libbde_volume_t *bde_volume   = NULL;
	libcerror_error_t *error      = NULL;
	int result                    = 0;
	int volume_value              = 0;

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_info_i.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_NONE,
	          0,
	          0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Keys that are not base16 encoded, as a single 512-bit value
	 */
	result = info_handle_set_keys(
	          info_handle,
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
	result = info_handle_set_keys(
	          info_handle,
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

	result = info_handle_set_keys(
	          info_handle,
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

	result = info_handle_open(
	          info_handle,
	          _SYSTEM_STRING( "bde_test_tools_info_i.raw" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	bde_volume = info_handle->volume;

	/* The volume cannot be signaled to abort without its IO handle
	 */
	io_handle                                              = ( (libbde_internal_volume_t *) bde_volume )->io_handle;
	( (libbde_internal_volume_t *) bde_volume )->io_handle = NULL;

	result = info_handle_signal_abort(
	          info_handle,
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

#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )

	/* The volume cannot be closed when the info handle is freed
	 */
	bde_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = info_handle_free(
	          &info_handle,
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

#else
	result = info_handle_free(
	          &info_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_BDE_TEST_RWLOCK_HOOKS ) */

	result = info_handle_initialize(
	          &info_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The volume is already set
	 */
	info_handle->volume = (libbde_volume_t *) &volume_value;

	result = info_handle_open(
	          info_handle,
	          _SYSTEM_STRING( "bde_test_tools_info_i.raw" ),
	          &error );

	info_handle->volume = NULL;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "bde_test_tools_info_i.raw" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	remove(
	 "bde_test_tools_info_i.raw" );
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
	 "bdetools_system_string_copy_from_64_bit_in_decimal",
	 bde_test_tools_info_handle_copy_from_64_bit_in_decimal );

	BDE_TEST_RUN(
	 "info_handle_initialize",
	 bde_test_tools_info_handle_initialize );

	BDE_TEST_RUN(
	 "info_handle_free",
	 bde_test_tools_info_handle_free );

	BDE_TEST_RUN(
	 "info_handle_functions",
	 bde_test_tools_info_handle_functions );

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	BDE_TEST_RUN(
	 "info_handle_open_failures",
	 bde_test_tools_info_handle_open_failures );

	BDE_TEST_RUN(
	 "info_handle_volume_fprint_failures",
	 bde_test_tools_info_handle_volume_fprint_failures );

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H )

	BDE_TEST_RUN(
	 "info_handle_open with password prompt",
	 bde_test_tools_info_handle_open_password_prompt );

#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_FCNTL_H ) && defined( HAVE_TERMIOS_H ) && defined( HAVE_UNISTD_H ) */

	BDE_TEST_RUN(
	 "info_handle_volume_fprint variants",
	 bde_test_tools_info_handle_volume_fprint_variants );

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	BDE_TEST_RUN(
	 "info_handle_set_keys_memory_errors",
	 bde_test_tools_info_handle_set_keys_memory_errors );

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )

	BDE_TEST_RUN(
	 "info_handle_open_with_credentials_lock_errors",
	 bde_test_tools_info_handle_open_with_credentials_lock_errors );

	BDE_TEST_RUN(
	 "info_handle_close_lock_errors",
	 bde_test_tools_info_handle_close_lock_errors );

#endif /* defined( HAVE_BDE_TEST_RWLOCK_HOOKS ) */

	BDE_TEST_RUN(
	 "info_handle_open with invalid values",
	 bde_test_tools_info_handle_open_invalid_values );

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

	BDE_TEST_RUN(
	 "info_handle internal errors",
	 bde_test_tools_info_handle_internal_errors );

#endif /* defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
