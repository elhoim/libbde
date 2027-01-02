/*
 * Library volume type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_SYS_TIME_H )
#include <sys/time.h>
#endif

#include <time.h>

#include "bde_test_functions.h"
#include "bde_test_getopt.h"
#include "bde_test_libbde.h"
#include "bde_test_libbfio.h"
#include "bde_test_libcerror.h"
#include "bde_test_macros.h"
#include "bde_test_memory.h"
#include "bde_test_rwlock.h"
#include "bde_test_unused.h"

#include "../libbde/bde_eow.h"
#include "../libbde/bde_metadata.h"
#include "../libbde/bde_volume.h"
#include "../libbde/libbde_definitions.h"
#include "../libbde/libbde_encryption_context.h"
#include "../libbde/libbde_libcaes.h"
#include "../libbde/libbde_volume.h"

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make bde_test_volume generate verbose output
#define BDE_TEST_VOLUME_VERBOSE
 */

#define BDE_TEST_VOLUME_READ_BUFFER_SIZE	4096

#if !defined( LIBBDE_HAVE_BFIO )

LIBBDE_EXTERN \
int libbde_check_volume_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBBDE_EXTERN \
int libbde_volume_open_file_io_handle(
     libbde_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libbde_error_t **error );

LIBBDE_EXTERN \
int libbde_volume_read_startup_key_file_io_handle(
     libbde_volume_t *volume,
     libbfio_handle_t *file_io_handle,
     libbde_error_t **error );

#endif /* !defined( LIBBDE_HAVE_BFIO ) */

/* Creates and opens a source volume
 * Returns 1 if successful or -1 on error
 */
int bde_test_volume_open_source(
     libbde_volume_t **volume,
     libbfio_handle_t *file_io_handle,
     const system_character_t *password,
     const system_character_t *recovery_password,
     const system_character_t *startup_key,
     libcerror_error_t **error )
{
	static char *function = "bde_test_volume_open_source";
	size_t string_length  = 0;
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libbde_volume_initialize(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize volume.",
		 function );

		goto on_error;
	}
	if( password != NULL )
	{
		string_length = system_string_length(
		                 password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbde_volume_set_utf16_password(
		          *volume,
		          (uint16_t *) password,
		          string_length,
		          error );
#else
		result = libbde_volume_set_utf8_password(
		          *volume,
		          (uint8_t *) password,
		          string_length,
		          error );
#endif
		if( result != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
			 "%s: unable to set password.",
			 function );

			goto on_error;
		}
	}
	if( recovery_password != NULL )
	{
		string_length = system_string_length(
		                 recovery_password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbde_volume_set_utf16_recovery_password(
		          *volume,
		          (uint16_t *) recovery_password,
		          string_length,
		          error );
#else
		result = libbde_volume_set_utf8_recovery_password(
		          *volume,
		          (uint8_t *) recovery_password,
		          string_length,
		          error );
#endif
		if( result != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
			 "%s: unable to set recovery password.",
			 function );

			goto on_error;
		}
	}
	if( startup_key != NULL )
	{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbde_volume_read_startup_key_wide(
		          *volume,
		          startup_key,
		          error );
#else
		result = libbde_volume_read_startup_key(
		          *volume,
		          startup_key,
		          error );
#endif
		if( result != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_IO,
			 LIBCERROR_IO_ERROR_READ_FAILED,
			 "%s: unable to read startup key.",
			 function );

			goto on_error;
		}
	}
	result = libbde_volume_open_file_io_handle(
	          *volume,
	          file_io_handle,
	          LIBBDE_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open volume.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *volume != NULL )
	{
		libbde_volume_free(
		 volume,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source volume
 * Returns 1 if successful or -1 on error
 */
int bde_test_volume_close_source(
     libbde_volume_t **volume,
     libcerror_error_t **error )
{
	static char *function = "bde_test_volume_close_source";
	int result            = 0;

	if( volume == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid volume.",
		 function );

		return( -1 );
	}
	if( libbde_volume_close(
	     *volume,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close volume.",
		 function );

		result = -1;
	}
	if( libbde_volume_free(
	     volume,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free volume.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libbde_volume_initialize function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_initialize(
     void )
{
	libbde_volume_t *volume         = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int number_of_malloc_fail_tests = 5;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libbde_volume_initialize(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_volume_free(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_volume_initialize(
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

	volume = (libbde_volume_t *) 0x12345678UL;

	result = libbde_volume_initialize(
	          &volume,
	          &error );

	volume = NULL;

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
		/* Test libbde_volume_initialize with malloc failing
		 */
		bde_test_malloc_attempts_before_fail = test_number;

		result = libbde_volume_initialize(
		          &volume,
		          &error );

		if( bde_test_malloc_attempts_before_fail != -1 )
		{
			bde_test_malloc_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libbde_volume_free(
				 &volume,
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
			 "volume",
			 volume );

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
		/* Test libbde_volume_initialize with memset failing
		 */
		bde_test_memset_attempts_before_fail = test_number;

		result = libbde_volume_initialize(
		          &volume,
		          &error );

		if( bde_test_memset_attempts_before_fail != -1 )
		{
			bde_test_memset_attempts_before_fail = -1;

			if( volume != NULL )
			{
				libbde_volume_free(
				 &volume,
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
			 "volume",
			 volume );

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
	if( volume != NULL )
	{
		libbde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_volume_free function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libbde_volume_free(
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

/* Tests the libbde_volume_open function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_open(
     const system_character_t *source,
     const system_character_t *password,
     const system_character_t *recovery_password,
     const system_character_t *startup_key )
{
	char narrow_source[ 256 ];

	libbde_volume_t *volume  = NULL;
	libcerror_error_t *error = NULL;
	size_t string_length     = 0;
	int result               = 0;

	/* Initialize test
	 */
	result = bde_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_volume_initialize(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( password != NULL )
	{
		string_length = system_string_length(
		                 password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbde_volume_set_utf16_password(
		          volume,
		          (uint16_t *) password,
		          string_length,
		          &error );
#else
		result = libbde_volume_set_utf8_password(
		          volume,
		          (uint8_t *) password,
		          string_length,
		          &error );
#endif
		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        BDE_TEST_ASSERT_IS_NULL(
	         "error",
		 error );
	}
	if( recovery_password != NULL )
	{
		string_length = system_string_length(
		                 recovery_password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbde_volume_set_utf16_recovery_password(
		          volume,
		          (uint16_t *) recovery_password,
		          string_length,
		          &error );
#else
		result = libbde_volume_set_utf8_recovery_password(
		          volume,
		          (uint8_t *) recovery_password,
		          string_length,
		          &error );
#endif
		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        BDE_TEST_ASSERT_IS_NULL(
	         "error",
		 error );
	}
	if( startup_key != NULL )
	{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbde_volume_read_startup_key_wide(
		          volume,
		          startup_key,
		          &error );
#else
		result = libbde_volume_read_startup_key(
		          volume,
		          startup_key,
		          &error );
#endif
		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        BDE_TEST_ASSERT_IS_NULL(
	         "error",
		 error );
	}
	/* Test open
	 */
	result = libbde_volume_open(
	          volume,
	          narrow_source,
	          LIBBDE_OPEN_READ,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_volume_open(
	          NULL,
	          narrow_source,
	          LIBBDE_OPEN_READ,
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

	result = libbde_volume_open(
	          volume,
	          NULL,
	          LIBBDE_OPEN_READ,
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

	result = libbde_volume_open(
	          volume,
	          narrow_source,
	          -1,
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

	/* Test open when already opened
	 */
	result = libbde_volume_open(
	          volume,
	          narrow_source,
	          LIBBDE_OPEN_READ,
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

	/* Clean up
	 */
	result = libbde_volume_free(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libbde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libbde_volume_open_wide function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_open_wide(
     const system_character_t *source,
     const system_character_t *password,
     const system_character_t *recovery_password,
     const system_character_t *startup_key )
{
	wchar_t wide_source[ 256 ];

	libbde_volume_t *volume  = NULL;
	libcerror_error_t *error = NULL;
	size_t string_length     = 0;
	int result               = 0;

	/* Initialize test
	 */
	result = bde_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_volume_initialize(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( password != NULL )
	{
		string_length = system_string_length(
		                 password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbde_volume_set_utf16_password(
		          volume,
		          (uint16_t *) password,
		          string_length,
		          &error );
#else
		result = libbde_volume_set_utf8_password(
		          volume,
		          (uint8_t *) password,
		          string_length,
		          &error );
#endif
		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        BDE_TEST_ASSERT_IS_NULL(
	         "error",
		 error );
	}
	if( recovery_password != NULL )
	{
		string_length = system_string_length(
		                 recovery_password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbde_volume_set_utf16_recovery_password(
		          volume,
		          (uint16_t *) recovery_password,
		          string_length,
		          &error );
#else
		result = libbde_volume_set_utf8_recovery_password(
		          volume,
		          (uint8_t *) recovery_password,
		          string_length,
		          &error );
#endif
		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        BDE_TEST_ASSERT_IS_NULL(
	         "error",
		 error );
	}
	if( startup_key != NULL )
	{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbde_volume_read_startup_key_wide(
		          volume,
		          startup_key,
		          &error );
#else
		result = libbde_volume_read_startup_key(
		          volume,
		          startup_key,
		          &error );
#endif
		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        BDE_TEST_ASSERT_IS_NULL(
	         "error",
		 error );
	}
	/* Test open
	 */
	result = libbde_volume_open_wide(
	          volume,
	          wide_source,
	          LIBBDE_OPEN_READ,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_volume_open_wide(
	          NULL,
	          wide_source,
	          LIBBDE_OPEN_READ,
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

	result = libbde_volume_open_wide(
	          volume,
	          NULL,
	          LIBBDE_OPEN_READ,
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

	result = libbde_volume_open_wide(
	          volume,
	          wide_source,
	          -1,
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

	/* Test open when already opened
	 */
	result = libbde_volume_open_wide(
	          volume,
	          wide_source,
	          LIBBDE_OPEN_READ,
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

	/* Clean up
	 */
	result = libbde_volume_free(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libbde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libbde_volume_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_open_file_io_handle(
     const system_character_t *source,
     const system_character_t *password,
     const system_character_t *recovery_password,
     const system_character_t *startup_key )
{
	libbde_volume_t *volume          = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "source",
	 source );

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_volume_initialize(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( password != NULL )
	{
		string_length = system_string_length(
		                 password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbde_volume_set_utf16_password(
		          volume,
		          (uint16_t *) password,
		          string_length,
		          &error );
#else
		result = libbde_volume_set_utf8_password(
		          volume,
		          (uint8_t *) password,
		          string_length,
		          &error );
#endif
		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        BDE_TEST_ASSERT_IS_NULL(
	         "error",
		 error );
	}
	if( recovery_password != NULL )
	{
		string_length = system_string_length(
		                 recovery_password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbde_volume_set_utf16_recovery_password(
		          volume,
		          (uint16_t *) recovery_password,
		          string_length,
		          &error );
#else
		result = libbde_volume_set_utf8_recovery_password(
		          volume,
		          (uint8_t *) recovery_password,
		          string_length,
		          &error );
#endif
		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        BDE_TEST_ASSERT_IS_NULL(
	         "error",
		 error );
	}
	if( startup_key != NULL )
	{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbde_volume_read_startup_key_wide(
		          volume,
		          startup_key,
		          &error );
#else
		result = libbde_volume_read_startup_key(
		          volume,
		          startup_key,
		          &error );
#endif
		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        BDE_TEST_ASSERT_IS_NULL(
	         "error",
		 error );
	}
	/* Test open
	 */
	result = libbde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBBDE_OPEN_READ,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_volume_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBBDE_OPEN_READ,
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

	result = libbde_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBBDE_OPEN_READ,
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

	result = libbde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          -1,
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

	/* Test open when already opened
	 */
	result = libbde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBBDE_OPEN_READ,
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

	/* Clean up
	 */
	result = libbde_volume_free(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libbde_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_volume_close function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libbde_volume_close(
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

/* Tests the libbde_volume_open and libbde_volume_close functions
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_open_close(
     const system_character_t *source,
     const system_character_t *password,
     const system_character_t *recovery_password,
     const system_character_t *startup_key )
{
	libbde_volume_t *volume  = NULL;
	libcerror_error_t *error = NULL;
	size_t string_length     = 0;
	int result               = 0;

	/* Initialize test
	 */
	result = libbde_volume_initialize(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume",
	 volume );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( password != NULL )
	{
		string_length = system_string_length(
		                 password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbde_volume_set_utf16_password(
		          volume,
		          (uint16_t *) password,
		          string_length,
		          &error );
#else
		result = libbde_volume_set_utf8_password(
		          volume,
		          (uint8_t *) password,
		          string_length,
		          &error );
#endif
		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        BDE_TEST_ASSERT_IS_NULL(
	         "error",
		 error );
	}
	if( recovery_password != NULL )
	{
		string_length = system_string_length(
		                 recovery_password );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbde_volume_set_utf16_recovery_password(
		          volume,
		          (uint16_t *) recovery_password,
		          string_length,
		          &error );
#else
		result = libbde_volume_set_utf8_recovery_password(
		          volume,
		          (uint8_t *) recovery_password,
		          string_length,
		          &error );
#endif
		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        BDE_TEST_ASSERT_IS_NULL(
	         "error",
		 error );
	}
	if( startup_key != NULL )
	{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbde_volume_read_startup_key_wide(
		          volume,
		          startup_key,
		          &error );
#else
		result = libbde_volume_read_startup_key(
		          volume,
		          startup_key,
		          &error );
#endif
		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        BDE_TEST_ASSERT_IS_NULL(
	         "error",
		 error );
	}
	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbde_volume_open_wide(
	          volume,
	          source,
	          LIBBDE_OPEN_READ,
	          &error );
#else
	result = libbde_volume_open(
	          volume,
	          source,
	          LIBBDE_OPEN_READ,
	          &error );
#endif

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_volume_close(
	          volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbde_volume_open_wide(
	          volume,
	          source,
	          LIBBDE_OPEN_READ,
	          &error );
#else
	result = libbde_volume_open(
	          volume,
	          source,
	          LIBBDE_OPEN_READ,
	          &error );
#endif

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_volume_close(
	          volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libbde_volume_free(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "volume",
	 volume );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libbde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_volume_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_signal_abort(
     libbde_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libbde_volume_signal_abort(
	          volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_volume_signal_abort(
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

/* Tests the libbde_volume_is_locked function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_is_locked(
     libbde_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libbde_volume_is_locked(
	          volume,
	          &error );

	BDE_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_volume_is_locked(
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

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

/* Tests the libbde_internal_volume_read_buffer_from_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int bde_test_internal_volume_read_buffer_from_file_io_handle(
     libbde_volume_t *volume )
{
	uint8_t buffer[ BDE_TEST_VOLUME_READ_BUFFER_SIZE ];

	libcerror_error_t *error = NULL;
	time_t timestamp         = 0;
	size64_t remaining_size  = 0;
	size64_t size            = 0;
	size_t read_size         = 0;
	ssize_t read_count       = 0;
	off64_t offset           = 0;
	off64_t read_offset      = 0;
	int number_of_tests      = 1024;
	int random_number        = 0;
	int result               = 0;
	int test_number          = 0;

	/* Determine size
	 */
	result = libbde_volume_get_size(
	          volume,
	          &size,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libbde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_size = BDE_TEST_VOLUME_READ_BUFFER_SIZE;

	if( size < BDE_TEST_VOLUME_READ_BUFFER_SIZE )
	{
		read_size = (size_t) size;
	}
	read_count = libbde_internal_volume_read_buffer_from_file_io_handle(
	              (libbde_internal_volume_t *) volume,
	              ( (libbde_internal_volume_t *) volume )->file_io_handle,
	              buffer,
	              BDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( size > 8 )
	{
		/* Set offset to size - 8
		 */
		offset = libbde_volume_seek_offset(
		          volume,
		          -8,
		          SEEK_END,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 (int64_t) size - 8 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer on size boundary
		 */
		read_count = libbde_internal_volume_read_buffer_from_file_io_handle(
		              (libbde_internal_volume_t *) volume,
		              ( (libbde_internal_volume_t *) volume )->file_io_handle,
		              buffer,
		              BDE_TEST_VOLUME_READ_BUFFER_SIZE,
		              &error );

		BDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond size boundary
		 */
		read_count = libbde_internal_volume_read_buffer_from_file_io_handle(
		              (libbde_internal_volume_t *) volume,
		              ( (libbde_internal_volume_t *) volume )->file_io_handle,
		              buffer,
		              BDE_TEST_VOLUME_READ_BUFFER_SIZE,
		              &error );

		BDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Stress test read buffer
	 */
	timestamp = time(
	             NULL );

	srand(
	 (unsigned int) timestamp );

	offset = libbde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remaining_size = size;

	for( test_number = 0;
	     test_number < number_of_tests;
	     test_number++ )
	{
		random_number = rand();

		BDE_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		read_size = (size_t) random_number % BDE_TEST_VOLUME_READ_BUFFER_SIZE;

#if defined( BDE_TEST_VOLUME_VERBOSE )
		fprintf(
		 stdout,
		 "libbde_volume_read_buffer: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 read_offset,
		 read_offset,
		 read_size );
#endif
		read_count = libbde_internal_volume_read_buffer_from_file_io_handle(
		              (libbde_internal_volume_t *) volume,
		              ( (libbde_internal_volume_t *) volume )->file_io_handle,
		              buffer,
		              read_size,
		              &error );

		if( read_size > remaining_size )
		{
			read_size = (size_t) remaining_size;
		}
		BDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_offset += read_count;

		result = libbde_volume_get_offset(
		          volume,
		          &offset,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 read_offset );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		remaining_size -= read_count;

		if( remaining_size == 0 )
		{
			offset = libbde_volume_seek_offset(
			          volume,
			          0,
			          SEEK_SET,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT64(
			 "offset",
			 offset,
			 (int64_t) 0 );

			BDE_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			read_offset = 0;

			remaining_size = size;
		}
	}
	/* Reset offset to 0
	 */
	offset = libbde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libbde_internal_volume_read_buffer_from_file_io_handle(
	              NULL,
	              ( (libbde_internal_volume_t *) volume )->file_io_handle,
	              buffer,
	              BDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libbde_internal_volume_read_buffer_from_file_io_handle(
	              (libbde_internal_volume_t *) volume,
	              ( (libbde_internal_volume_t *) volume )->file_io_handle,
	              NULL,
	              BDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libbde_internal_volume_read_buffer_from_file_io_handle(
	              (libbde_internal_volume_t *) volume,
	              ( (libbde_internal_volume_t *) volume )->file_io_handle,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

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

#endif /* defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

/* Tests the libbde_volume_read_buffer function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_read_buffer(
     libbde_volume_t *volume )
{
	uint8_t buffer[ BDE_TEST_VOLUME_READ_BUFFER_SIZE ];

	libcerror_error_t *error = NULL;
	time_t timestamp         = 0;
	size64_t remaining_size  = 0;
	size64_t size            = 0;
	size_t read_size         = 0;
	ssize_t read_count       = 0;
	off64_t offset           = 0;
	off64_t read_offset      = 0;
	int number_of_tests      = 1024;
	int random_number        = 0;
	int result               = 0;
	int test_number          = 0;

	/* Determine size
	 */
	result = libbde_volume_get_size(
	          volume,
	          &size,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libbde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_size = BDE_TEST_VOLUME_READ_BUFFER_SIZE;

	if( size < BDE_TEST_VOLUME_READ_BUFFER_SIZE )
	{
		read_size = (size_t) size;
	}
	read_count = libbde_volume_read_buffer(
	              volume,
	              buffer,
	              BDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( size > 8 )
	{
		/* Set offset to size - 8
		 */
		offset = libbde_volume_seek_offset(
		          volume,
		          -8,
		          SEEK_END,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 (int64_t) size - 8 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer on size boundary
		 */
		read_count = libbde_volume_read_buffer(
		              volume,
		              buffer,
		              BDE_TEST_VOLUME_READ_BUFFER_SIZE,
		              &error );

		BDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond size boundary
		 */
		read_count = libbde_volume_read_buffer(
		              volume,
		              buffer,
		              BDE_TEST_VOLUME_READ_BUFFER_SIZE,
		              &error );

		BDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Stress test read buffer
	 */
	timestamp = time(
	             NULL );

	srand(
	 (unsigned int) timestamp );

	offset = libbde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remaining_size = size;

	for( test_number = 0;
	     test_number < number_of_tests;
	     test_number++ )
	{
		random_number = rand();

		BDE_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		read_size = (size_t) random_number % BDE_TEST_VOLUME_READ_BUFFER_SIZE;

#if defined( BDE_TEST_VOLUME_VERBOSE )
		fprintf(
		 stdout,
		 "libbde_volume_read_buffer: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 read_offset,
		 read_offset,
		 read_size );
#endif
		read_count = libbde_volume_read_buffer(
		              volume,
		              buffer,
		              read_size,
		              &error );

		if( read_size > remaining_size )
		{
			read_size = (size_t) remaining_size;
		}
		BDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_offset += read_count;

		result = libbde_volume_get_offset(
		          volume,
		          &offset,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 read_offset );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		remaining_size -= read_count;

		if( remaining_size == 0 )
		{
			offset = libbde_volume_seek_offset(
			          volume,
			          0,
			          SEEK_SET,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT64(
			 "offset",
			 offset,
			 (int64_t) 0 );

			BDE_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			read_offset = 0;

			remaining_size = size;
		}
	}
	/* Reset offset to 0
	 */
	offset = libbde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libbde_volume_read_buffer(
	              NULL,
	              buffer,
	              BDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libbde_volume_read_buffer(
	              volume,
	              NULL,
	              BDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libbde_volume_read_buffer(
	              volume,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_BDE_TEST_RWLOCK )

	/* Test libbde_volume_read_buffer with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	bde_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	read_count = libbde_volume_read_buffer(
	              volume,
	              buffer,
	              BDE_TEST_PARTITION_READ_BUFFER_SIZE,
	              &error );

	if( bde_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		bde_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		BDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libbde_volume_read_buffer with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	bde_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	read_count = libbde_volume_read_buffer(
	              volume,
	              buffer,
	              BDE_TEST_PARTITION_READ_BUFFER_SIZE,
	              &error );

	if( bde_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		bde_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		BDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_BDE_TEST_RWLOCK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libbde_volume_read_buffer_at_offset function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_read_buffer_at_offset(
     libbde_volume_t *volume )
{
	uint8_t buffer[ BDE_TEST_VOLUME_READ_BUFFER_SIZE ];
	uint8_t unaligned_buffer[ 2040 ];

	libcerror_error_t *error = NULL;
	time_t timestamp         = 0;
	size64_t remaining_size  = 0;
	size64_t size            = 0;
	size_t read_size         = 0;
	ssize_t read_count       = 0;
	off64_t offset           = 0;
	off64_t read_offset      = 0;
	int number_of_tests      = 1024;
	int random_number        = 0;
	int result               = 0;
	int test_number          = 0;

	/* Determine size
	 */
	result = libbde_volume_get_size(
	          volume,
	          &size,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_size = BDE_TEST_VOLUME_READ_BUFFER_SIZE;

	if( size < BDE_TEST_VOLUME_READ_BUFFER_SIZE )
	{
		read_size = (size_t) size;
	}
	read_count = libbde_volume_read_buffer_at_offset(
	              volume,
	              buffer,
	              BDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              0,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( size >= BDE_TEST_VOLUME_READ_BUFFER_SIZE )
	{
		/* Read across sector boundaries starting at an unaligned offset
		 */
		read_count = libbde_volume_read_buffer_at_offset(
		              volume,
		              unaligned_buffer,
		              2040,
		              8,
		              &error );

		BDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 2040 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = memory_compare(
		          unaligned_buffer,
		          &( buffer[ 8 ] ),
		          2040 );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}

	if( size > 8 )
	{
		/* Read buffer on size boundary
		 */
		read_count = libbde_volume_read_buffer_at_offset(
		              volume,
		              buffer,
		              BDE_TEST_VOLUME_READ_BUFFER_SIZE,
		              size - 8,
		              &error );

		BDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond size boundary
		 */
		read_count = libbde_volume_read_buffer_at_offset(
		              volume,
		              buffer,
		              BDE_TEST_VOLUME_READ_BUFFER_SIZE,
		              size + 8,
		              &error );

		BDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Stress test read buffer
	 */
	timestamp = time(
	             NULL );

	srand(
	 (unsigned int) timestamp );

	for( test_number = 0;
	     test_number < number_of_tests;
	     test_number++ )
	{
		random_number = rand();

		BDE_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		if( size > 0 )
		{
			read_offset = (off64_t) random_number % size;
		}
		read_size = (size_t) random_number % BDE_TEST_VOLUME_READ_BUFFER_SIZE;

#if defined( BDE_TEST_VOLUME_VERBOSE )
		fprintf(
		 stdout,
		 "libbde_volume_read_buffer_at_offset: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 read_offset,
		 read_offset,
		 read_size );
#endif
		read_count = libbde_volume_read_buffer_at_offset(
		              volume,
		              buffer,
		              read_size,
		              read_offset,
		              &error );

		remaining_size = size - read_offset;

		if( read_size > remaining_size )
		{
			read_size = (size_t) remaining_size;
		}
		BDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_offset += read_count;

		result = libbde_volume_get_offset(
		          volume,
		          &offset,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 read_offset );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	read_count = libbde_volume_read_buffer_at_offset(
	              NULL,
	              buffer,
	              BDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              0,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libbde_volume_read_buffer_at_offset(
	              volume,
	              NULL,
	              BDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              0,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libbde_volume_read_buffer_at_offset(
	              volume,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              0,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libbde_volume_read_buffer_at_offset(
	              volume,
	              buffer,
	              BDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              -1,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_BDE_TEST_RWLOCK )

	/* Test libbde_volume_read_buffer_at_offset with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	bde_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	read_count = libbde_volume_read_buffer_at_offset(
	              volume,
	              buffer,
	              BDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              0,
	              &error );

	if( bde_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		bde_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		BDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libbde_volume_read_buffer_at_offset with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	bde_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	read_count = libbde_volume_read_buffer_at_offset(
	              volume,
	              buffer,
	              BDE_TEST_VOLUME_READ_BUFFER_SIZE,
	              0,
	              &error );

	if( bde_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		bde_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		BDE_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_BDE_TEST_RWLOCK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libbde_volume_seek_offset function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_seek_offset(
     libbde_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	off64_t offset           = 0;

	/* Test regular cases
	 */
	offset = libbde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_END,
	          &error );

	BDE_TEST_ASSERT_NOT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	size = (size64_t) offset;

	offset = libbde_volume_seek_offset(
	          volume,
	          1024,
	          SEEK_SET,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 1024 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libbde_volume_seek_offset(
	          volume,
	          -512,
	          SEEK_CUR,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 512 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libbde_volume_seek_offset(
	          volume,
	          (off64_t) ( size + 512 ),
	          SEEK_SET,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) ( size + 512 ) );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libbde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libbde_volume_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libbde_volume_seek_offset(
	          volume,
	          -1,
	          SEEK_SET,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libbde_volume_seek_offset(
	          volume,
	          -1,
	          SEEK_CUR,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	offset = libbde_volume_seek_offset(
	          volume,
	          (off64_t) ( -1 * ( size + 1 ) ),
	          SEEK_END,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_BDE_TEST_RWLOCK )

	/* Test libbde_volume_seek_offset with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	bde_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	offset = libbde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	if( bde_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		bde_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		BDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) -1 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libbde_volume_seek_offset with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	bde_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	offset = libbde_volume_seek_offset(
	          volume,
	          0,
	          SEEK_SET,
	          &error );

	if( bde_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		bde_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		BDE_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) -1 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_BDE_TEST_RWLOCK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libbde_volume_get_offset function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_get_offset(
     libbde_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	off64_t offset           = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libbde_volume_get_offset(
	          volume,
	          &offset,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_volume_get_offset(
	          NULL,
	          &offset,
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

	result = libbde_volume_get_offset(
	          volume,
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

/* Tests the libbde_volume_get_size function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_get_size(
     libbde_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libbde_volume_get_size(
	          volume,
	          &size,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_volume_get_size(
	          NULL,
	          &size,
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

	result = libbde_volume_get_size(
	          volume,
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

/* Tests the libbde_volume_get_encryption_method function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_get_encryption_method(
     libbde_volume_t *volume )
{
	libcerror_error_t *error   = NULL;
	uint16_t encryption_method = 0;
	int result                 = 0;

	/* Test regular cases
	 */
	result = libbde_volume_get_encryption_method(
	          volume,
	          &encryption_method,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_volume_get_encryption_method(
	          NULL,
	          &encryption_method,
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

	result = libbde_volume_get_encryption_method(
	          volume,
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

/* Tests the libbde_volume_get_creation_time function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_get_creation_time(
     libbde_volume_t *volume )
{
	libcerror_error_t *error = NULL;
	uint64_t creation_time   = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libbde_volume_get_creation_time(
	          volume,
	          &creation_time,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_volume_get_creation_time(
	          NULL,
	          &creation_time,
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

	result = libbde_volume_get_creation_time(
	          volume,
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

/* Tests the libbde_volume_get_utf8_description_size function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_get_utf8_description_size(
     libbde_volume_t *volume )
{
	libcerror_error_t *error         = NULL;
	size_t utf8_description_size     = 0;
	int result                       = 0;
	int utf8_description_size_is_set = 0;

	/* Test regular cases
	 */
	result = libbde_volume_get_utf8_description_size(
	          volume,
	          &utf8_description_size,
	          &error );

	BDE_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_description_size_is_set = result;

	/* Test error cases
	 */
	result = libbde_volume_get_utf8_description_size(
	          NULL,
	          &utf8_description_size,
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

	if( utf8_description_size_is_set != 0 )
	{
		result = libbde_volume_get_utf8_description_size(
		          volume,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libbde_volume_get_utf8_description function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_get_utf8_description(
     libbde_volume_t *volume )
{
	uint8_t utf8_description[ 512 ];

	libcerror_error_t *error    = NULL;
	int result                  = 0;
	int utf8_description_is_set = 0;

	/* Test regular cases
	 */
	result = libbde_volume_get_utf8_description(
	          volume,
	          utf8_description,
	          512,
	          &error );

	BDE_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf8_description_is_set = result;

	/* Test error cases
	 */
	result = libbde_volume_get_utf8_description(
	          NULL,
	          utf8_description,
	          512,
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

	if( utf8_description_is_set != 0 )
	{
		result = libbde_volume_get_utf8_description(
		          volume,
		          NULL,
		          512,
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

		result = libbde_volume_get_utf8_description(
		          volume,
		          utf8_description,
		          0,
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

		result = libbde_volume_get_utf8_description(
		          volume,
		          utf8_description,
		          (size_t) SSIZE_MAX + 1,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libbde_volume_get_utf16_description_size function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_get_utf16_description_size(
     libbde_volume_t *volume )
{
	libcerror_error_t *error          = NULL;
	size_t utf16_description_size     = 0;
	int result                        = 0;
	int utf16_description_size_is_set = 0;

	/* Test regular cases
	 */
	result = libbde_volume_get_utf16_description_size(
	          volume,
	          &utf16_description_size,
	          &error );

	BDE_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_description_size_is_set = result;

	/* Test error cases
	 */
	result = libbde_volume_get_utf16_description_size(
	          NULL,
	          &utf16_description_size,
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

	if( utf16_description_size_is_set != 0 )
	{
		result = libbde_volume_get_utf16_description_size(
		          volume,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libbde_volume_get_utf16_description function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_get_utf16_description(
     libbde_volume_t *volume )
{
	uint16_t utf16_description[ 512 ];

	libcerror_error_t *error     = NULL;
	int result                   = 0;
	int utf16_description_is_set = 0;

	/* Test regular cases
	 */
	result = libbde_volume_get_utf16_description(
	          volume,
	          utf16_description,
	          512,
	          &error );

	BDE_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	utf16_description_is_set = result;

	/* Test error cases
	 */
	result = libbde_volume_get_utf16_description(
	          NULL,
	          utf16_description,
	          512,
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

	if( utf16_description_is_set != 0 )
	{
		result = libbde_volume_get_utf16_description(
		          volume,
		          NULL,
		          512,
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

		result = libbde_volume_get_utf16_description(
		          volume,
		          utf16_description,
		          0,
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

		result = libbde_volume_get_utf16_description(
		          volume,
		          utf16_description,
		          (size_t) SSIZE_MAX + 1,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libbde_volume_get_number_of_key_protectors function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_get_number_of_key_protectors(
     libbde_volume_t *volume )
{
	libcerror_error_t *error     = NULL;
	int number_of_key_protectors = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = libbde_volume_get_number_of_key_protectors(
	          volume,
	          &number_of_key_protectors,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_volume_get_number_of_key_protectors(
	          NULL,
	          &number_of_key_protectors,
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

	result = libbde_volume_get_number_of_key_protectors(
	          volume,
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

/* Tests the libbde_volume_get_key_protector_by_index function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_get_key_protector_by_index(
     libbde_volume_t *volume )
{
	libbde_key_protector_t *key_protector = NULL;
	libcerror_error_t *error              = NULL;
	int result                            = 0;

	/* Test regular cases
	 */
	result = libbde_volume_get_key_protector_by_index(
	          volume,
	          0,
	          &key_protector,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "key_protector",
	 key_protector );

	result = libbde_key_protector_free(
	          &key_protector,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_volume_get_key_protector_by_index(
	          NULL,
	          0,
	          &key_protector,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "key_protector",
	 key_protector );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbde_volume_get_key_protector_by_index(
	          volume,
	          -1,
	          &key_protector,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "key_protector",
	 key_protector );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbde_volume_get_key_protector_by_index(
	          volume,
	          0,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "key_protector",
	 key_protector );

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
	if( key_protector != NULL )
	{
		libbde_key_protector_free(
		 &key_protector,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_volume_get_volume_identifier function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_get_volume_identifier(
     libbde_volume_t *volume )
{
	uint8_t guid_data[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libbde_volume_get_volume_identifier(
	          volume,
	          guid_data,
	          16,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_volume_get_volume_identifier(
	          NULL,
	          guid_data,
	          16,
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

	result = libbde_volume_get_volume_identifier(
	          volume,
	          NULL,
	          16,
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

	result = libbde_volume_get_volume_identifier(
	          volume,
	          guid_data,
	          8,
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

/* Tests the libbde_volume_set_keys function
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_set_keys(
     void )
{
	uint8_t fvek[ 64 ];
	uint8_t tweak[ 32 ];

	libbde_volume_t *volume         = NULL;
	libcerror_error_t *error        = NULL;
	void *memset_result             = NULL;
	int result                      = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int number_of_memcpy_fail_tests = 2;
	int test_number                 = 0;
#endif

	memset_result = memory_set(
	                 fvek,
	                 0x11,
	                 64 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 tweak,
	                 0x22,
	                 32 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libbde_volume_initialize(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases: 16/0, 16/16, 32/0, 32/32, 64/0
	 */
	result = libbde_volume_set_keys(
	          volume,
	          fvek,
	          16,
	          tweak,
	          0,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_volume_set_keys(
	          volume,
	          fvek,
	          16,
	          tweak,
	          16,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_volume_set_keys(
	          volume,
	          fvek,
	          32,
	          tweak,
	          32,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_volume_set_keys(
	          volume,
	          fvek,
	          64,
	          tweak,
	          0,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libbde_volume_set_keys(
	          NULL,
	          fvek,
	          32,
	          tweak,
	          0,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_volume_set_keys(
	          volume,
	          NULL,
	          32,
	          tweak,
	          0,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_volume_set_keys(
	          volume,
	          fvek,
	          24,
	          tweak,
	          0,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_volume_set_keys(
	          volume,
	          fvek,
	          32,
	          NULL,
	          0,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_volume_set_keys(
	          volume,
	          fvek,
	          32,
	          tweak,
	          24,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_volume_set_keys(
	          volume,
	          fvek,
	          32,
	          tweak,
	          16,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_BDE_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libbde_volume_set_keys with memcpy failing
		 */
		bde_test_memcpy_attempts_before_fail = test_number;

		result = libbde_volume_set_keys(
		          volume,
		          fvek,
		          32,
		          tweak,
		          32,
		          &error );

		if( bde_test_memcpy_attempts_before_fail != -1 )
		{
			bde_test_memcpy_attempts_before_fail = -1;
		}
		else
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
#endif /* defined( HAVE_BDE_TEST_MEMORY ) */

	result = libbde_volume_free(
	          &volume,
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
	if( volume != NULL )
	{
		libbde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_volume_set_utf8_password and libbde_volume_set_utf16_password functions
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_set_password(
     void )
{
	uint8_t utf8_password[ 9 ]   = "password";
	uint16_t utf16_password[ 9 ] = { 'p', 'a', 's', 's', 'w', 'o', 'r', 'd', 0 };

	libbde_volume_t *volume      = NULL;
	libcerror_error_t *error     = NULL;
	int result                   = 0;

	result = libbde_volume_initialize(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test UTF-8 password regular and error cases
	 */
	result = libbde_volume_set_utf8_password(
	          volume,
	          utf8_password,
	          8,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_volume_set_utf8_password(
	          NULL,
	          utf8_password,
	          8,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_volume_set_utf8_password(
	          volume,
	          NULL,
	          8,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test UTF-16 password regular and error cases
	 */
	result = libbde_volume_set_utf16_password(
	          volume,
	          utf16_password,
	          8,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_volume_set_utf16_password(
	          NULL,
	          utf16_password,
	          8,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_volume_set_utf16_password(
	          volume,
	          NULL,
	          8,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_volume_free(
	          &volume,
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
	if( volume != NULL )
	{
		libbde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Tests the libbde_volume_set_utf8_recovery_password and libbde_volume_set_utf16_recovery_password functions
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_set_recovery_password(
     void )
{
	uint8_t utf8_recovery[ 56 ]  = "000000-000000-000000-000000-000000-000000-000000-000000";
	uint16_t utf16_recovery[ 56 ];

	libbde_volume_t *volume      = NULL;
	libcerror_error_t *error     = NULL;
	size_t idx                   = 0;
	int result                   = 0;

	for( idx = 0;
	     idx < 56;
	     idx++ )
	{
		utf16_recovery[ idx ] = (uint16_t) utf8_recovery[ idx ];
	}
	result = libbde_volume_initialize(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test UTF-8 recovery password regular and error cases
	 */
	result = libbde_volume_set_utf8_recovery_password(
	          volume,
	          utf8_recovery,
	          55,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_volume_set_utf8_recovery_password(
	          NULL,
	          utf8_recovery,
	          55,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_volume_set_utf8_recovery_password(
	          volume,
	          (const uint8_t *) "invalid",
	          7,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test UTF-16 recovery password regular and error cases
	 */
	result = libbde_volume_set_utf16_recovery_password(
	          volume,
	          utf16_recovery,
	          55,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_volume_set_utf16_recovery_password(
	          NULL,
	          utf16_recovery,
	          55,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_volume_set_utf16_recovery_password(
	          volume,
	          NULL,
	          55,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_volume_free(
	          &volume,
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
	if( volume != NULL )
	{
		libbde_volume_free(
		 &volume,
		 NULL );
	}
	return( 0 );
}

/* Calls a volume function that grabs the read/write lock
 * Returns the result of the function
 */
int bde_test_volume_call_locked_function(
     libbde_volume_t *volume,
     int function_index,
     uint8_t *data,
     libbde_key_protector_t **key_protector,
     libcerror_error_t **error )
{
	uint8_t  key_data[ 32 ]    = { 0 };
	uint8_t  utf8_string[ 5 ]  = { 'p', 'a', 's', 's', 0 };
	uint16_t utf16_string[ 5 ] = { 'p', 'a', 's', 's', 0 };
	int      result            = -1;

	switch( function_index )
	{
		case 0:
			result = libbde_volume_is_locked(
			          volume,
			          error );
			break;

		case 1:
			result = (int) libbde_volume_get_offset(
			                volume,
			                (off64_t *) data,
			                error );
			break;

		case 2:
			result = libbde_volume_get_size(
			          volume,
			          (size64_t *) data,
			          error );
			break;

		case 3:
			result = libbde_volume_get_encryption_method(
			          volume,
			          (uint16_t *) data,
			          error );
			break;

		case 4:
			result = libbde_volume_get_volume_identifier(
			          volume,
			          data,
			          16,
			          error );
			break;

		case 5:
			result = libbde_volume_get_creation_time(
			          volume,
			          (uint64_t *) data,
			          error );
			break;

		case 6:
			result = libbde_volume_get_utf8_description_size(
			          volume,
			          (size_t *) data,
			          error );
			break;

		case 7:
			result = libbde_volume_get_utf8_description(
			          volume,
			          data,
			          64,
			          error );
			break;

		case 8:
			result = libbde_volume_get_utf16_description_size(
			          volume,
			          (size_t *) data,
			          error );
			break;

		case 9:
			result = libbde_volume_get_utf16_description(
			          volume,
			          (uint16_t *) data,
			          32,
			          error );
			break;

		case 10:
			result = libbde_volume_get_number_of_key_protectors(
			          volume,
			          (int *) data,
			          error );
			break;

		case 11:
			result = libbde_volume_get_key_protector_by_index(
			          volume,
			          0,
			          key_protector,
			          error );
			break;

		case 12:
			result = (int) libbde_volume_seek_offset(
			                volume,
			                0,
			                SEEK_SET,
			                error );
			break;

		case 13:
			result = libbde_volume_set_keys(
			          volume,
			          key_data,
			          16,
			          key_data,
			          16,
			          error );
			break;

		case 14:
			result = libbde_volume_set_utf8_password(
			          volume,
			          utf8_string,
			          4,
			          error );
			break;

		case 15:
			result = libbde_volume_set_utf16_password(
			          volume,
			          utf16_string,
			          4,
			          error );
			break;

		case 16:
			result = libbde_volume_set_utf8_recovery_password(
			          volume,
			          (uint8_t *) "000000-000000-000000-000000-000000-000000-000000-000000",
			          55,
			          error );
			break;

		case 17:
			result = libbde_volume_set_utf16_recovery_password(
			          volume,
			          utf16_string,
			          4,
			          error );
			break;

		case 18:
			result = libbde_volume_unlock(
			          volume,
			          error );
			break;

		case 19:
			result = (int) libbde_volume_read_buffer_at_offset(
			                volume,
			                data,
			                16,
			                0,
			                error );
			break;

		case 20:
			result = (int) libbde_volume_read_buffer(
			                volume,
			                data,
			                16,
			                error );
			break;
	}
	return( result );
}

/* Tests the volume functions when the read/write lock cannot be grabbed or released
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_lock_errors(
     libbde_volume_t *volume )
{
	uint8_t expected_data[ 128 ];

	/* The functions store values of up to 64-bit in the data
	 */
	uint64_t aligned_data[ 16 ];

	uint8_t                *data               = (uint8_t *) aligned_data;
	libbde_key_protector_t *key_protector      = NULL;
	libcerror_error_t      *error              = NULL;
	void                   *memset_result      = NULL;
	int                    function_index      = 0;
	int                    number_of_functions = 21;
	int                    result              = 0;

#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )
	int grab_for_write = 0;
	int last_result    = 0;
	int test_number    = 0;
#endif

	memset_result = memory_set(
	                 expected_data,
	                 0xa5,
	                 128 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* The utf16 recovery password is not valid and the function at index 17 is expected to fail
	 */
	for( function_index = 0;
	     function_index < number_of_functions;
	     function_index++ )
	{
		memset_result = memory_set(
		                 data,
		                 0,
		                 128 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );

		result = bde_test_volume_call_locked_function(
		          volume,
		          function_index,
		          data,
		          &key_protector,
		          &error );

		if( function_index == 17 )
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
		else
		{
			BDE_TEST_ASSERT_NOT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			BDE_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		if( key_protector != NULL )
		{
			result = libbde_key_protector_free(
			          &key_protector,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )
	for( function_index = 0;
	     function_index < number_of_functions;
	     function_index++ )
	{
		/* Functions 12 to 20 grab the lock for writing, the others for reading
		 */
		grab_for_write = (int) ( function_index >= 12 );

		memset_result = memory_set(
		                 data,
		                 0xa5,
		                 128 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );

		if( grab_for_write == 0 )
		{
			bde_test_pthread_rwlock_rdlock_attempts_before_fail = 0;
		}
		else
		{
			bde_test_pthread_rwlock_wrlock_attempts_before_fail = 0;
		}
		result = bde_test_volume_call_locked_function(
		          volume,
		          function_index,
		          data,
		          &key_protector,
		          &error );

		bde_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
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

		/* The output is untouched if the lock was not grabbed
		 */
		result = memory_compare(
		          data,
		          expected_data,
		          128 );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		BDE_TEST_ASSERT_IS_NULL(
		 "key_protector",
		 key_protector );

		/* The crypto library can also use read/write locks, hence fail every release one by one.
		 * The last release is that of the volume
		 */
		last_result = 0;

		for( test_number = 0;
		     test_number < 64;
		     test_number++ )
		{
			bde_test_pthread_rwlock_unlock_attempts_before_fail = test_number;

			result = bde_test_volume_call_locked_function(
			          volume,
			          function_index,
			          data,
			          &key_protector,
			          &error );

			if( key_protector != NULL )
			{
				libbde_key_protector_free(
				 &key_protector,
				 NULL );
			}
			libcerror_error_free(
			 &error );

			if( bde_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
			{
				bde_test_pthread_rwlock_unlock_attempts_before_fail = -1;

				break;
			}
			last_result = result;
		}
		BDE_TEST_ASSERT_LESS_THAN_INT(
		 "test_number",
		 test_number,
		 64 );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "last_result",
		 last_result,
		 -1 );
	}
#endif /* defined( HAVE_BDE_TEST_RWLOCK_HOOKS ) */

	return( 1 );

on_error:
#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )
	bde_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
	bde_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	bde_test_pthread_rwlock_unlock_attempts_before_fail = -1;
#endif
	if( key_protector != NULL )
	{
		libbde_key_protector_free(
		 &key_protector,
		 NULL );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

/* Helper to encrypt an AES-CCM payload for synthetic volume tests
 * Returns 1 if successful or -1 on error
 */
int bde_test_volume_encrypt_aes_ccm(
     const uint8_t *key,
     const uint8_t *nonce,
     const uint8_t *plaintext,
     size_t data_size,
     uint8_t *ciphertext,
     libcerror_error_t **error )
{
	libcaes_context_t *aes_context = NULL;

	if( libcaes_context_initialize(
	     &aes_context,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libcaes_context_set_key(
	     aes_context,
	     LIBCAES_CRYPT_MODE_ENCRYPT,
	     key,
	     256,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libcaes_crypt_ccm_ctr_only(
	     aes_context,
	     LIBCAES_CRYPT_MODE_ENCRYPT,
	     nonce,
	     12,
	     plaintext,
	     data_size,
	     ciphertext,
	     data_size,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libcaes_context_free(
	     &aes_context,
	     error ) != 1 )
	{
		goto on_error;
	}
	return( 1 );

on_error:
	if( aes_context != NULL )
	{
		libcaes_context_free(
		 &aes_context,
		 NULL );
	}
	return( -1 );
}

/* Helper to write a metadata entry header
 */
void bde_test_volume_write_entry_header(
      uint8_t *buffer,
      uint16_t size,
      uint16_t type,
      uint16_t value_type,
      uint16_t version )
{
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 0 ] ),
	 size );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 2 ] ),
	 type );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 4 ] ),
	 value_type );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 6 ] ),
	 version );
}

/* Builds a synthetic 144-byte .BEK startup key file in memory
 * Returns the number of bytes written
 */
size_t bde_test_volume_build_bek_data(
        uint8_t *bek_data,
        const uint8_t *startup_key_identifier,
        const uint8_t *startup_key )
{
	uint32_t metadata_size = 0;
	size_t entry_offset    = 0;

	if( memory_set(
	     bek_data,
	     0,
	     256 ) == NULL )
	{
		return( 0 );
	}

	/* Startup key entry: 8 + 24 + 44 = 76 bytes, plus 8-byte empty terminator = 84 bytes
	 */
	entry_offset = 48;
	bde_test_volume_write_entry_header(
	 &( bek_data[ entry_offset ] ),
	 76,
	 LIBBDE_ENTRY_TYPE_STARTUP_KEY,
	 LIBBDE_VALUE_TYPE_EXTERNAL_KEY,
	 1 );
	if( memory_copy(
	     &( bek_data[ entry_offset + 8 ] ),
	     startup_key_identifier,
	     16 ) == NULL )
	{
		return( 0 );
	}
	bde_test_volume_write_entry_header(
	 &( bek_data[ entry_offset + 8 + 24 ] ),
	 44,
	 0x0000,
	 LIBBDE_VALUE_TYPE_KEY,
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( bek_data[ entry_offset + 8 + 24 + 8 ] ),
	 LIBBDE_ENCRYPTION_METHOD_AES_256_CBC );
	if( memory_copy(
	     &( bek_data[ entry_offset + 8 + 24 + 12 ] ),
	     startup_key,
	     32 ) == NULL )
	{
		return( 0 );
	}

	metadata_size = 48 + 76 + 8;
	byte_stream_copy_from_uint32_little_endian(
	 &( bek_data[ 0 ] ),
	 metadata_size );
	byte_stream_copy_from_uint32_little_endian(
	 &( bek_data[ 4 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( bek_data[ 8 ] ),
	 48 );
	byte_stream_copy_from_uint32_little_endian(
	 &( bek_data[ 12 ] ),
	 metadata_size );

	return( (size_t) metadata_size );
}

/* Builds a 256 KiB synthetic BitLocker volume in memory
 * include_clear_key: 1 to include clear-key VMK, 0 for startup-key-only locked volume
 * is_eow: 1 for USED_DISK_SPACE_ONLY with EOW descriptor/block-map/block-records, 0 for Windows 7
 * Returns 1 if successful or -1 on error
 */
int bde_test_volume_build_synthetic_volume(
     uint8_t *volume_data,
     size_t volume_data_size,
     uint8_t include_clear_key,
     uint8_t is_eow,
     const uint8_t *startup_key_identifier,
     const uint8_t *startup_key,
     const uint8_t *fvek_out,
     libcerror_error_t **error )
{
	uint8_t fvek_64[ 64 ];
	uint8_t dummy_tweak[ 32 ];
	uint8_t clear_key[ 32 ];
	uint8_t vmk[ 32 ];
	uint8_t nonce[ 12 ];
	uint8_t vmk_plaintext[ 44 ];
	uint8_t clear_enc_vmk[ 44 ];
	uint8_t startup_enc_vmk[ 44 ];
	uint8_t fvek_plaintext[ 44 ];
	uint8_t enc_fvek[ 44 ];
	uint8_t metadata_block[ 1024 ];
	uint8_t ntfs_sector[ 512 ];
	uint8_t plain_sector[ 512 ];
	uint8_t description_utf16le[ 10 ] = { 'T', 0, 'e', 0, 's', 0, 't', 0, 0, 0 };

	libbde_encryption_context_t *encryption_context = NULL;
	uint8_t *entries                                = NULL;
	uint8_t *eow_desc                               = NULL;
	uint8_t *eow_map                                = NULL;
	uint8_t *eow_rec1                               = NULL;
	uint8_t *eow_rec2                               = NULL;
	size_t entry_offset                             = 0;
	size_t nested_offset                            = 0;
	size_t sector_index                             = 0;
	uint32_t metadata_size                          = 0;

	if( volume_data_size < 262144 )
	{
		return( -1 );
	}
	if( memory_set(
	     volume_data,
	     0,
	     volume_data_size ) == NULL )
	{
		goto on_error;
	}
	if( memory_set(
	     clear_key,
	     0x31,
	     32 ) == NULL )
	{
		goto on_error;
	}
	if( memory_set(
	     vmk,
	     0x42,
	     32 ) == NULL )
	{
		goto on_error;
	}
	if( memory_set(
	     nonce,
	     0x53,
	     12 ) == NULL )
	{
		goto on_error;
	}

	/* Prepare VMK and FVEK (AES-128-XTS uses 32-byte FVEK, payload 0x2c)
	 */
	if( memory_set(
	     vmk_plaintext,
	     0,
	     44 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( vmk_plaintext[ 0 ] ),
	 0x002c );
	byte_stream_copy_from_uint16_little_endian(
	 &( vmk_plaintext[ 4 ] ),
	 0x0001 );
	if( memory_copy(
	     &( vmk_plaintext[ 12 ] ),
	     vmk,
	     32 ) == NULL )
	{
		goto on_error;
	}

	if( memory_set(
	     fvek_plaintext,
	     0,
	     44 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( fvek_plaintext[ 0 ] ),
	 0x002c );
	byte_stream_copy_from_uint16_little_endian(
	 &( fvek_plaintext[ 4 ] ),
	 0x0001 );
	if( memory_copy(
	     &( fvek_plaintext[ 12 ] ),
	     fvek_out,
	     32 ) == NULL )
	{
		goto on_error;
	}

	if( bde_test_volume_encrypt_aes_ccm(
	     clear_key,
	     nonce,
	     vmk_plaintext,
	     44,
	     clear_enc_vmk,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( bde_test_volume_encrypt_aes_ccm(
	     startup_key,
	     nonce,
	     vmk_plaintext,
	     44,
	     startup_enc_vmk,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( bde_test_volume_encrypt_aes_ccm(
	     vmk,
	     nonce,
	     fvek_plaintext,
	     44,
	     enc_fvek,
	     error ) != 1 )
	{
		goto on_error;
	}
	/* 1. Volume header at offset 0 (512 bytes)
	 */
	if( memory_copy(
	     &( volume_data[ 3 ] ),
	     "-FVE-FS-",
	     8 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( volume_data[ 11 ] ),
	 512 );
	volume_data[ 13 ] = 8;
	volume_data[ 21 ] = 0xf8;
	if( is_eow != 0 )
	{
		if( memory_copy(
		     &( volume_data[ 160 ] ),
		     "\x3b\x4d\xa8\x92\x80\xdd\x0e\x4d\x9e\x4e\xb1\xe3\x28\x4e\xae\xd8",
		     16 ) == NULL )
		{
			goto on_error;
		}
	}
	else
	{
		if( memory_copy(
		     &( volume_data[ 160 ] ),
		     "\x3b\xd6\x67\x49\x29\x2e\xd8\x4a\x83\x99\xf6\xa3\x39\xe3\xd0\x01",
		     16 ) == NULL )
		{
			goto on_error;
		}
	}
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 176 ] ),
	 (uint64_t) 65536 );
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 184 ] ),
	 (uint64_t) 131072 );
	byte_stream_copy_from_uint64_little_endian(
	 &( volume_data[ 192 ] ),
	 (uint64_t) 196608 );
	if( is_eow != 0 )
	{
		byte_stream_copy_from_uint64_little_endian(
		 ( (bde_volume_header_used_space_only_t *) volume_data )->first_eow_descriptor_offset,
		 (uint64_t) 32768 );
		byte_stream_copy_from_uint64_little_endian(
		 ( (bde_volume_header_used_space_only_t *) volume_data )->second_eow_descriptor_offset,
		 (uint64_t) 36864 );
	}
	volume_data[ 510 ] = 0x55;
	volume_data[ 511 ] = 0xaa;

	/* 2. Build metadata block (copied to offsets 65536, 131072, 196608)
	 */
	if( memory_set(
	     metadata_block,
	     0,
	     sizeof( metadata_block ) ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( metadata_block[ 0 ] ),
	     "-FVE-FS-",
	     8 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( metadata_block[ 10 ] ),
	 2 );
	byte_stream_copy_from_uint64_little_endian(
	 &( metadata_block[ 16 ] ),
	 (uint64_t) 49152 );
	byte_stream_copy_from_uint32_little_endian(
	 &( metadata_block[ 28 ] ),
	 16 );
	byte_stream_copy_from_uint64_little_endian(
	 &( metadata_block[ 32 ] ),
	 (uint64_t) 65536 );
	byte_stream_copy_from_uint64_little_endian(
	 &( metadata_block[ 40 ] ),
	 (uint64_t) 131072 );
	byte_stream_copy_from_uint64_little_endian(
	 &( metadata_block[ 48 ] ),
	 (uint64_t) 196608 );
	byte_stream_copy_from_uint64_little_endian(
	 &( metadata_block[ 56 ] ),
	 (uint64_t) 8192 );

	entries      = &( metadata_block[ 112 ] );
	entry_offset = 0;

	if( include_clear_key != 0 )
	{
		bde_test_volume_write_entry_header(
		 &( entries[ entry_offset ] ),
		 8 + 28 + 44 + 80,
		 LIBBDE_ENTRY_TYPE_VOLUME_MASTER_KEY,
		 LIBBDE_VALUE_TYPE_VOLUME_MASTER_KEY,
		 1 );
		if( memory_set(
		     &( entries[ entry_offset + 8 ] ),
		     0x11,
		     16 ) == NULL )
		{
			goto on_error;
		}
		byte_stream_copy_from_uint16_little_endian(
		 &( entries[ entry_offset + 8 + 26 ] ),
		 LIBBDE_KEY_PROTECTION_TYPE_CLEAR_KEY );

		nested_offset = entry_offset + 8 + 28;
		bde_test_volume_write_entry_header(
		 &( entries[ nested_offset ] ),
		 44,
		 0x0000,
		 LIBBDE_VALUE_TYPE_KEY,
		 1 );
		if( memory_copy(
		     &( entries[ nested_offset + 12 ] ),
		     clear_key,
		     32 ) == NULL )
		{
			goto on_error;
		}
		nested_offset += 44;

		bde_test_volume_write_entry_header(
		 &( entries[ nested_offset ] ),
		 80,
		 0x0000,
		 LIBBDE_VALUE_TYPE_AES_CCM_ENCRYPTED_KEY,
		 1 );
		if( memory_copy(
		     &( entries[ nested_offset + 8 ] ),
		     nonce,
		     12 ) == NULL )
		{
			goto on_error;
		}
		if( memory_copy(
		     &( entries[ nested_offset + 36 ] ),
		     clear_enc_vmk,
		     44 ) == NULL )
		{
			goto on_error;
		}
		entry_offset += 8 + 28 + 44 + 80;
	}
	/* Startup key VMK
	 */
	bde_test_volume_write_entry_header(
	 &( entries[ entry_offset ] ),
	 8 + 28 + 80,
	 LIBBDE_ENTRY_TYPE_VOLUME_MASTER_KEY,
	 LIBBDE_VALUE_TYPE_VOLUME_MASTER_KEY,
	 1 );
	if( memory_copy(
	     &( entries[ entry_offset + 8 ] ),
	     startup_key_identifier,
	     16 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( entries[ entry_offset + 8 + 26 ] ),
	 LIBBDE_KEY_PROTECTION_TYPE_STARTUP_KEY );
	bde_test_volume_write_entry_header(
	 &( entries[ entry_offset + 8 + 28 ] ),
	 80,
	 0x0000,
	 LIBBDE_VALUE_TYPE_AES_CCM_ENCRYPTED_KEY,
	 1 );
	if( memory_copy(
	     &( entries[ entry_offset + 8 + 28 + 8 ] ),
	     nonce,
	     12 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( entries[ entry_offset + 8 + 28 + 36 ] ),
	     startup_enc_vmk,
	     44 ) == NULL )
	{
		goto on_error;
	}
	entry_offset += 8 + 28 + 80;

	/* Full volume encryption key
	 */
	bde_test_volume_write_entry_header(
	 &( entries[ entry_offset ] ),
	 80,
	 LIBBDE_ENTRY_TYPE_FULL_VOLUME_ENCRYPTION_KEY,
	 LIBBDE_VALUE_TYPE_AES_CCM_ENCRYPTED_KEY,
	 1 );
	if( memory_copy(
	     &( entries[ entry_offset + 8 ] ),
	     nonce,
	     12 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( entries[ entry_offset + 36 ] ),
	     enc_fvek,
	     44 ) == NULL )
	{
		goto on_error;
	}
	entry_offset += 80;

	/* Description
	 */
	bde_test_volume_write_entry_header(
	 &( entries[ entry_offset ] ),
	 18,
	 LIBBDE_ENTRY_TYPE_DESCRIPTION,
	 LIBBDE_VALUE_TYPE_UNICODE_STRING,
	 1 );
	if( memory_copy(
	     &( entries[ entry_offset + 8 ] ),
	     description_utf16le,
	     10 ) == NULL )
	{
		goto on_error;
	}
	entry_offset += 18;

	/* Volume header block
	 */
	bde_test_volume_write_entry_header(
	 &( entries[ entry_offset ] ),
	 24,
	 LIBBDE_ENTRY_TYPE_VOLUME_HEADER_BLOCK,
	 LIBBDE_VALUE_TYPE_OFFSET_AND_SIZE,
	 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( entries[ entry_offset + 8 ] ),
	 (uint64_t) 8192 );
	byte_stream_copy_from_uint64_little_endian(
	 &( entries[ entry_offset + 16 ] ),
	 (uint64_t) 8192 );
	entry_offset += 24;

	/* Terminator
	 */
	entry_offset += 8;

	metadata_size = (uint32_t) ( 48 + entry_offset );
	byte_stream_copy_from_uint32_little_endian(
	 &( metadata_block[ 64 + 0 ] ),
	 metadata_size );
	byte_stream_copy_from_uint32_little_endian(
	 &( metadata_block[ 64 + 4 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( metadata_block[ 64 + 8 ] ),
	 48 );
	byte_stream_copy_from_uint32_little_endian(
	 &( metadata_block[ 64 + 12 ] ),
	 metadata_size );
	if( memory_set(
	     &( metadata_block[ 64 + 16 ] ),
	     0xcc,
	     16 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( metadata_block[ 64 + 36 ] ),
	 LIBBDE_ENCRYPTION_METHOD_AES_128_XTS );
	byte_stream_copy_from_uint16_little_endian(
	 &( metadata_block[ 64 + 38 ] ),
	 LIBBDE_ENCRYPTION_METHOD_AES_128_XTS );
	byte_stream_copy_from_uint64_little_endian(
	 &( metadata_block[ 64 + 40 ] ),
	 (uint64_t) 0x01d0000000000000ULL );

	if( memory_copy(
	     &( volume_data[ 65536 ] ),
	     metadata_block,
	     64 + metadata_size ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( volume_data[ 131072 ] ),
	     metadata_block,
	     64 + metadata_size ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( volume_data[ 196608 ] ),
	     metadata_block,
	     64 + metadata_size ) == NULL )
	{
		goto on_error;
	}

	/* 3. Encrypt backup volume header (offset 8192, sector 16) + data sectors
	 */
	if( libbde_encryption_context_initialize(
	     &encryption_context,
	     LIBBDE_ENCRYPTION_METHOD_AES_128_XTS,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( memory_set(
	     fvek_64,
	     0,
	     64 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     fvek_64,
	     fvek_out,
	     32 ) == NULL )
	{
		goto on_error;
	}
	if( memory_set(
	     dummy_tweak,
	     0,
	     32 ) == NULL )
	{
		goto on_error;
	}
	if( libbde_encryption_context_set_keys(
	     encryption_context,
	     fvek_64,
	     64,
	     dummy_tweak,
	     32,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( memory_set(
	     ntfs_sector,
	     0,
	     512 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     &( ntfs_sector[ 3 ] ),
	     "NTFS    ",
	     8 ) == NULL )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( ntfs_sector[ 11 ] ),
	 512 );
	ntfs_sector[ 13 ] = 8;
	ntfs_sector[ 21 ] = 0xf8;
	byte_stream_copy_from_uint64_little_endian(
	 &( ntfs_sector[ 40 ] ),
	 (uint64_t) 511 );
	ntfs_sector[ 64 ]  = 0xf6;
	ntfs_sector[ 68 ]  = 1;
	ntfs_sector[ 510 ] = 0x55;
	ntfs_sector[ 511 ] = 0xaa;

	if( libbde_encryption_context_crypt(
	     encryption_context,
	     LIBBDE_ENCRYPTION_CRYPT_MODE_ENCRYPT,
	     ntfs_sector,
	     512,
	     &( volume_data[ 8192 ] ),
	     512,
	     (uint64_t) ( 8192 / 512 ),
	     error ) != 1 )
	{
		goto on_error;
	}
	for( sector_index = 17;
	     sector_index < 96;
	     sector_index++ )
	{
		if( memory_set(
		     plain_sector,
		     (int) ( sector_index & 0xff ),
		     512 ) == NULL )
		{
			goto on_error;
		}
		if( libbde_encryption_context_crypt(
		     encryption_context,
		     LIBBDE_ENCRYPTION_CRYPT_MODE_ENCRYPT,
		     plain_sector,
		     512,
		     &( volume_data[ sector_index * 512 ] ),
		     512,
		     (uint64_t) sector_index,
		     error ) != 1 )
		{
			goto on_error;
		}
	}
	if( libbde_encryption_context_free(
	     &encryption_context,
	     error ) != 1 )
	{
		goto on_error;
	}
	/* 4. Optional EOW descriptor (offset 32768), block map (offset 40960), block records (41472, 41984)
	 */
	if( is_eow != 0 )
	{
		eow_desc = &( volume_data[ 32768 ] );
		eow_map  = &( volume_data[ 40960 ] );
		eow_rec1 = &( volume_data[ 41472 ] );
		eow_rec2 = &( volume_data[ 41984 ] );

		if( memory_set(
		     eow_desc,
		     0,
		     4096 ) == NULL )
		{
			goto on_error;
		}
		if( memory_copy(
		     eow_desc,
		     "FVE-EOW",
		     8 ) == NULL )
		{
			goto on_error;
		}
		byte_stream_copy_from_uint16_little_endian(
		 ( (bde_eow_descriptor_t *) eow_desc )->header_size,
		 56 );
		byte_stream_copy_from_uint16_little_endian(
		 ( (bde_eow_descriptor_t *) eow_desc )->data_size,
		 64 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (bde_eow_descriptor_t *) eow_desc )->logical_sector_size,
		 512 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (bde_eow_descriptor_t *) eow_desc )->physical_sector_size,
		 512 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (bde_eow_descriptor_t *) eow_desc )->relocation_block_size,
		 4096 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (bde_eow_descriptor_t *) eow_desc )->relocation_log_area_size,
		 4096 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (bde_eow_descriptor_t *) eow_desc )->number_of_offsets,
		 1 );
		byte_stream_copy_from_uint64_little_endian(
		 ( (bde_eow_descriptor_t *) eow_desc )->first_eow_descriptor_offset,
		 (uint64_t) 32768 );
		byte_stream_copy_from_uint64_little_endian(
		 ( (bde_eow_descriptor_t *) eow_desc )->second_eow_descriptor_offset,
		 (uint64_t) 36864 );
		byte_stream_copy_from_uint64_little_endian(
		 &( eow_desc[ 56 ] ),
		 (uint64_t) 40960 );

		if( memory_set(
		     eow_map,
		     0,
		     4096 ) == NULL )
		{
			goto on_error;
		}
		if( memory_copy(
		     eow_map,
		     "FVE-EOWBM",
		     10 ) == NULL )
		{
			goto on_error;
		}
		byte_stream_copy_from_uint16_little_endian(
		 ( (bde_eow_block_map_t *) eow_map )->header_size,
		 60 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (bde_eow_block_map_t *) eow_map )->block_map_size,
		 1536 );
		byte_stream_copy_from_uint64_little_endian(
		 ( (bde_eow_block_map_t *) eow_map )->volume_region_offset,
		 (uint64_t) 0 );
		byte_stream_copy_from_uint64_little_endian(
		 ( (bde_eow_block_map_t *) eow_map )->volume_region_size,
		 (uint64_t) 65536 );
		byte_stream_copy_from_uint64_little_endian(
		 ( (bde_eow_block_map_t *) eow_map )->relocation_log_area_offset,
		 (uint64_t) 45056 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (bde_eow_block_map_t *) eow_map )->first_block_record_offset,
		 512 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (bde_eow_block_map_t *) eow_map )->second_block_record_offset,
		 1024 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (bde_eow_block_map_t *) eow_map )->block_record_size,
		 512 );

		/* Block record 1 (seq=1) and block record 2 (seq=2)
		 */
		if( memory_copy(
		     eow_rec1,
		     "FVE-EOWBR",
		     10 ) == NULL )
		{
			goto on_error;
		}
		byte_stream_copy_from_uint16_little_endian(
		 ( (bde_eow_block_record_t *) eow_rec1 )->header_size,
		 36 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (bde_eow_block_record_t *) eow_rec1 )->physical_sector_size,
		 512 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (bde_eow_block_record_t *) eow_rec1 )->number_of_bits,
		 16 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (bde_eow_block_record_t *) eow_rec1 )->sequence_number,
		 1 );
		eow_rec1[ 36 ] = 0xff;
		eow_rec1[ 37 ] = 0x00;

		if( memory_copy(
		     eow_rec2,
		     "FVE-EOWBR",
		     10 ) == NULL )
		{
			goto on_error;
		}
		byte_stream_copy_from_uint16_little_endian(
		 ( (bde_eow_block_record_t *) eow_rec2 )->header_size,
		 36 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (bde_eow_block_record_t *) eow_rec2 )->physical_sector_size,
		 512 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (bde_eow_block_record_t *) eow_rec2 )->number_of_bits,
		 16 );
		byte_stream_copy_from_uint32_little_endian(
		 ( (bde_eow_block_record_t *) eow_rec2 )->sequence_number,
		 2 );
		eow_rec2[ 36 ] = 0xff;
		eow_rec2[ 37 ] = 0x00;
	}
	return( 1 );

on_error:
	if( encryption_context != NULL )
	{
		libbde_encryption_context_free(
		 &encryption_context,
		 NULL );
	}
	return( -1 );
}

/* Tests libbde_volume_read_startup_key*, locked volume unlock, and EOW synthetic scenarios
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_synthetic_scenarios(
     void )
{
	uint8_t startup_key_identifier[ 16 ];
	uint8_t startup_key[ 32 ];
	uint8_t fvek[ 32 ];
	uint8_t bek_data[ 256 ];
	uint8_t read_buffer[ 512 ];
	uint8_t aligned_buffer[ 2048 ];
	uint8_t unaligned_buffer[ 2040 ];

	FILE *temp_file                  = NULL;
	void *memset_result              = NULL;
	uint8_t *volume_data             = NULL;
	libbde_volume_t *volume          = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libbfio_handle_t *bek_io_handle  = NULL;
	libcerror_error_t *error         = NULL;
	size_t bek_size                  = 0;
	size_t write_count               = 0;
	ssize_t read_count               = 0;
	int result                       = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 16;
	int test_number                  = 0;
#endif

	memset_result = memory_set(
	                 startup_key_identifier,
	                 0x22,
	                 16 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 startup_key,
	                 0x44,
	                 32 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 fvek,
	                 0x66,
	                 16 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 &( fvek[ 16 ] ),
	                 0x77,
	                 16 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	volume_data = (uint8_t *) memory_allocate(
	                           262144 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	/* 1. Test libbde_volume_read_startup_key* error cases and valid .BEK file IO handle
	 */
	result = libbde_volume_initialize(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_read_startup_key(
	          NULL,
	          "nonexistent.bek",
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_volume_read_startup_key(
	          volume,
	          "",
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_volume_read_startup_key(
	          volume,
	          "nonexistent_bde_test.bek",
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libbde_volume_read_startup_key_wide(
	          NULL,
	          L"nonexistent.bek",
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_volume_read_startup_key_wide(
	          volume,
	          L"",
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_volume_read_startup_key_wide(
	          volume,
	          L"nonexistent_bde_test.bek",
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	result = libbde_volume_read_startup_key_file_io_handle(
	          NULL,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_volume_read_startup_key_file_io_handle(
	          volume,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Build valid .BEK data and read via unopened handle (tests auto open/close)
	 */
	bek_size = bde_test_volume_build_bek_data(
	            bek_data,
	            startup_key_identifier,
	            startup_key );

	result = libbfio_memory_range_initialize(
	          &bek_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          bek_io_handle,
	          bek_data,
	          bek_size,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_read_startup_key_file_io_handle(
	          volume,
	          bek_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Calling again fails because external_key_metadata is already set
	 */
	result = libbde_volume_read_startup_key_file_io_handle(
	          volume,
	          bek_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbfio_handle_free(
	          &bek_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 2. Open startup-key-only volume (no clear key) and verify it unlocks via .BEK
	 */
	result = bde_test_volume_build_synthetic_volume(
	          volume_data,
	          262144,
	          0,
	          0,
	          startup_key_identifier,
	          startup_key,
	          fvek,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Use unopened memory_range handle to cover auto-open/auto-close in volume_open/close
	 */
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          volume_data,
	          262144,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBBDE_OPEN_READ,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_volume_is_locked(
	          volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbde_volume_close(
	          volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbde_volume_free(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 3. Open locked volume WITHOUT keys -> is_locked == 1, unlock -> 0, set_keys + unlock -> 1
	 */
	result = libbde_volume_initialize(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBBDE_OPEN_READ,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_is_locked(
	          volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_unlock(
	          volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbde_volume_unlock(
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_volume_set_keys(
	          volume,
	          fvek,
	          32,
	          startup_key,
	          0,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_unlock(
	          volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_is_locked(
	          volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbde_volume_close(
	          volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test open_file_io_handle error cases
	 */
	result = libbde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          0,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBBDE_ACCESS_FLAG_WRITE,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libbde_volume_open(
	          volume,
	          "nonexistent_bde_volume",
	          LIBBDE_OPEN_READ,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libbde_volume_open_wide(
	          volume,
	          L"nonexistent_bde_volume",
	          LIBBDE_OPEN_READ,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 4. Test USED_DISK_SPACE_ONLY volume with EOW descriptor, block map, and block records
	 */
	result = bde_test_volume_build_synthetic_volume(
	          volume_data,
	          262144,
	          1,
	          1,
	          startup_key_identifier,
	          startup_key,
	          fvek,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bde_test_open_file_io_handle(
	          &file_io_handle,
	          volume_data,
	          262144,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBBDE_OPEN_READ,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Read from encrypted range, unencrypted EOW range, and EOW metadata range
	 */
	read_count = libbde_volume_read_buffer_at_offset(
	              volume,
	              aligned_buffer,
	              2048,
	              16384,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 2048 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read across sector boundaries starting at an unaligned offset
	 */
	read_count = libbde_volume_read_buffer_at_offset(
	              volume,
	              unaligned_buffer,
	              2040,
	              16392,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 2040 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          unaligned_buffer,
	          &( aligned_buffer[ 8 ] ),
	          2040 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	read_count = libbde_volume_read_buffer_at_offset(
	              volume,
	              read_buffer,
	              512,
	              16384,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 512 );

	read_count = libbde_volume_read_buffer_at_offset(
	              volume,
	              read_buffer,
	              512,
	              32768,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 512 );

	read_count = libbde_volume_read_buffer_at_offset(
	              volume,
	              read_buffer,
	              512,
	              49152,
	              &error );

	BDE_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 512 );

	result = libbde_volume_close(
	          volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* 5. Test bytes_per_sector == 0 derivation from volume_header_size / number_of_volume_header_sectors
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( volume_data[ 11 ] ),
	 0 );

	result = libbde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBBDE_OPEN_READ,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_close(
	          volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* 6. Test EOW open_read on_error cleanup when both block records have equal sequence numbers
	 */
	byte_stream_copy_from_uint32_little_endian(
	 ( (bde_eow_block_record_t *) &( volume_data[ 41984 ] ) )->sequence_number,
	 1 );

	result = libbde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBBDE_OPEN_READ,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = bde_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbde_volume_free(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 7. Test libbde_volume_open, open_wide, read_startup_key, read_startup_key_wide
	 * with temporary synthetic files on disk
	 */
	result = bde_test_volume_build_synthetic_volume(
	          volume_data,
	          262144,
	          0,
	          0,
	          startup_key_identifier,
	          startup_key,
	          fvek,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	temp_file = file_stream_open(
	             "bde_test_volume_synthetic.raw",
	             FILE_STREAM_BINARY_OPEN_WRITE );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "temp_file",
	 temp_file );

	write_count = file_stream_write(
	               temp_file,
	               volume_data,
	               262144 );

	BDE_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 (size_t) 262144 );

	result = file_stream_close(
	          temp_file );

	temp_file = NULL;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	temp_file = file_stream_open(
	             "bde_test_volume_synthetic.bek",
	             FILE_STREAM_BINARY_OPEN_WRITE );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "temp_file",
	 temp_file );

	write_count = file_stream_write(
	               temp_file,
	               bek_data,
	               bek_size );

	BDE_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 bek_size );

	result = file_stream_close(
	          temp_file );

	temp_file = NULL;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbde_volume_initialize(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_read_startup_key(
	          volume,
	          "bde_test_volume_synthetic.bek",
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_volume_open(
	          volume,
	          "bde_test_volume_synthetic.raw",
	          LIBBDE_OPEN_READ,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Opening an already open volume should fail
	 */
	result = libbde_volume_open(
	          volume,
	          "bde_test_volume_synthetic.raw",
	          LIBBDE_OPEN_READ,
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

	result = libbde_volume_is_locked(
	          volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Free while still open to exercise auto-close in libbde_volume_free
	 */
	result = libbde_volume_free(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libbde_volume_initialize(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_read_startup_key_wide(
	          volume,
	          L"bde_test_volume_synthetic.bek",
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_volume_open_wide(
	          volume,
	          L"bde_test_volume_synthetic.raw",
	          LIBBDE_OPEN_READ,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbde_volume_open_wide(
	          volume,
	          L"bde_test_volume_synthetic.raw",
	          LIBBDE_OPEN_READ,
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

	result = libbde_volume_close(
	          volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libbde_volume_free(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

#if defined( HAVE_BDE_TEST_MEMORY )
	result = libbde_volume_initialize(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		bde_test_malloc_attempts_before_fail = test_number;

		result = libbde_volume_open(
		          volume,
		          "bde_test_volume_synthetic.raw",
		          LIBBDE_OPEN_READ,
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

			BDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		if( result == 1 )
		{
			result = libbde_volume_close(
			          volume,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
	}
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		bde_test_malloc_attempts_before_fail = test_number;

		result = libbde_volume_open_wide(
		          volume,
		          L"bde_test_volume_synthetic.raw",
		          LIBBDE_OPEN_READ,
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

			BDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		if( result == 1 )
		{
			result = libbde_volume_close(
			          volume,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
	}
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		bde_test_malloc_attempts_before_fail = test_number;

		result = libbde_volume_read_startup_key(
		          volume,
		          "bde_test_volume_synthetic.bek",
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

			BDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		bde_test_malloc_attempts_before_fail = test_number;

		result = libbde_volume_read_startup_key_wide(
		          volume,
		          L"bde_test_volume_synthetic.bek",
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

			BDE_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	result = libbde_volume_free(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
#endif /* defined( HAVE_BDE_TEST_MEMORY ) */

	remove(
	 "bde_test_volume_synthetic.raw" );
	remove(
	 "bde_test_volume_synthetic.bek" );

	memory_free(
	 volume_data );

	return( 1 );

on_error:
	if( temp_file != NULL )
	{
		file_stream_close(
		 temp_file );
	}
	remove(
	 "bde_test_volume_synthetic.raw" );
	remove(
	 "bde_test_volume_synthetic.bek" );
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( bek_io_handle != NULL )
	{
		libbfio_handle_free(
		 &bek_io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( volume != NULL )
	{
		libbde_volume_free(
		 &volume,
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

/* Creates a synthetic volume with the default startup key and full volume encryption key
 * Returns the volume data if successful or NULL on error
 */
uint8_t *bde_test_volume_create_synthetic_data(
          uint8_t include_clear_key,
          uint8_t is_eow )
{
	uint8_t startup_key_identifier[ 16 ];
	uint8_t startup_key[ 32 ];
	uint8_t fvek[ 32 ];

	uint8_t *volume_data     = NULL;
	libcerror_error_t *error = NULL;

	if( ( memory_set(
	       startup_key_identifier,
	       0x22,
	       16 ) == NULL )
	 || ( memory_set(
	       startup_key,
	       0x44,
	       32 ) == NULL )
	 || ( memory_set(
	       fvek,
	       0x66,
	       16 ) == NULL )
	 || ( memory_set(
	       &( fvek[ 16 ] ),
	       0x77,
	       16 ) == NULL ) )
	{
		return( NULL );
	}
	volume_data = (uint8_t *) memory_allocate(
	                           262144 );

	if( volume_data == NULL )
	{
		return( NULL );
	}
	if( bde_test_volume_build_synthetic_volume(
	     volume_data,
	     262144,
	     include_clear_key,
	     is_eow,
	     startup_key_identifier,
	     startup_key,
	     fvek,
	     &error ) != 1 )
	{
		libcerror_error_free(
		 &error );

		memory_free(
		 volume_data );

		return( NULL );
	}
	return( volume_data );
}

/* Opens a synthetic volume and reads a sector
 * Returns the result of libbde_volume_open_file_io_handle
 */
int bde_test_volume_open_synthetic_data(
     uint8_t *volume_data,
     off64_t read_offset,
     uint8_t *read_buffer )
{
	libbde_volume_t   *volume         = NULL;
	libbfio_handle_t  *file_io_handle = NULL;
	libcerror_error_t *error          = NULL;
	int               result          = 0;

	if( bde_test_open_file_io_handle(
	     &file_io_handle,
	     volume_data,
	     262144,
	     &error ) != 1 )
	{
		goto on_error;
	}
	if( libbde_volume_initialize(
	     &volume,
	     &error ) != 1 )
	{
		goto on_error;
	}
	result = libbde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBBDE_OPEN_READ,
	          &error );

	if( ( result == 1 )
	 && ( read_buffer != NULL ) )
	{
		if( libbde_volume_read_buffer_at_offset(
		     volume,
		     read_buffer,
		     512,
		     read_offset,
		     &error ) != 512 )
		{
			result = -2;
		}
	}
	/* Every failure must set an error
	 */
	if( ( result == -1 )
	 && ( error == NULL ) )
	{
		result = -2;
	}
	libcerror_error_free(
	 &error );

	if( libbde_volume_free(
	     &volume,
	     &error ) != 1 )
	{
		goto on_error;
	}
	if( bde_test_close_file_io_handle(
	     &file_io_handle,
	     &error ) != 0 )
	{
		goto on_error;
	}
	return( result );

on_error:
	libcerror_error_free(
	 &error );

	if( volume != NULL )
	{
		libbde_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( -2 );
}

/* Retrieves the offset of the data of a metadata entry in a synthetic metadata block
 * Returns the offset or 0 if not found
 */
size_t bde_test_volume_find_entry(
        const uint8_t *metadata_block,
        uint16_t entry_type )
{
	size_t entry_offset  = 112;
	uint16_t entry_size  = 0;
	uint16_t value_16bit = 0;

	while( entry_offset < 1024 )
	{
		byte_stream_copy_to_uint16_little_endian(
		 &( metadata_block[ entry_offset ] ),
		 entry_size );

		byte_stream_copy_to_uint16_little_endian(
		 &( metadata_block[ entry_offset + 2 ] ),
		 value_16bit );

		if( entry_size < 8 )
		{
			break;
		}
		if( value_16bit == entry_type )
		{
			return( entry_offset + 8 );
		}
		entry_offset += entry_size;
	}
	return( 0 );
}

/* Tests opening damaged and variant synthetic volumes
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_open_damaged(
     void )
{
	/* Offsets of the signatures of the metadata blocks, EOW descriptor, EOW block map and EOW block records
	 */
	size_t signature_offsets[ 7 ] = {
		65536, 131072, 196608, 32768, 40960, 41472, 41984 };

	uint32_t region_sizes[ 3 ] = {
		65536, 36864, 16384 };

	uint8_t read_buffer[ 512 ];
	uint8_t plain_buffer[ 512 ];

	uint8_t *volume_data   = NULL;
	void    *memset_result = NULL;
	size_t  entry_offset   = 0;
	int     block_index    = 0;
	int     result         = 0;
	int     test_number    = 0;

	memset_result = memory_set(
	                 plain_buffer,
	                 0x5a,
	                 512 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	volume_data = bde_test_volume_create_synthetic_data(
	               1,
	               1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	/* Test error cases where a signature is damaged
	 */
	for( test_number = 0;
	     test_number < 7;
	     test_number++ )
	{
		volume_data[ signature_offsets[ test_number ] ] ^= 0xff;

		result = bde_test_volume_open_synthetic_data(
		          volume_data,
		          0,
		          NULL );

		volume_data[ signature_offsets[ test_number ] ] ^= 0xff;

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );
	}
	/* Test an EOW relocation log area size that is not a multitude of 4096
	 */
	byte_stream_copy_from_uint32_little_endian(
	 ( (bde_eow_descriptor_t *) &( volume_data[ 32768 ] ) )->relocation_log_area_size,
	 4095 );

	result = bde_test_volume_open_synthetic_data(
	          volume_data,
	          0,
	          NULL );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Without a relocation log area sector 95 is not part of a metadata range
	 */
	byte_stream_copy_from_uint64_little_endian(
	 ( (bde_eow_block_map_t *) &( volume_data[ 40960 ] ) )->relocation_log_area_offset,
	 (uint64_t) 0 );

	memset_result = memory_set(
	                 &( volume_data[ 48640 ] ),
	                 0x5a,
	                 512 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Test the EOW volume region size. Sector 95 is within a range that the block record marks
	 * as unencrypted, which is only read as-is if the region contains the sector
	 */
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		byte_stream_copy_from_uint64_little_endian(
		 ( (bde_eow_block_map_t *) &( volume_data[ 40960 ] ) )->volume_region_size,
		 (uint64_t) region_sizes[ test_number ] );

		result = bde_test_volume_open_synthetic_data(
		          volume_data,
		          48640,
		          read_buffer );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = memory_compare(
		          read_buffer,
		          plain_buffer,
		          512 );

		if( test_number == 0 )
		{
			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
		else
		{
			BDE_TEST_ASSERT_NOT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
	}
	memory_free(
	 volume_data );

	volume_data = bde_test_volume_create_synthetic_data(
	               1,
	               0 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	/* Test a volume header block entry without a size, the size is then calculated from
	 * the number of volume header sectors
	 */
	entry_offset = bde_test_volume_find_entry(
	                &( volume_data[ 65536 ] ),
	                LIBBDE_ENTRY_TYPE_VOLUME_HEADER_BLOCK );

	BDE_TEST_ASSERT_NOT_EQUAL_INT(
	 "entry_offset",
	 (int) entry_offset,
	 0 );

	for( block_index = 1;
	     block_index <= 3;
	     block_index++ )
	{
		byte_stream_copy_from_uint64_little_endian(
		 &( volume_data[ ( block_index * 65536 ) + entry_offset + 8 ] ),
		 (uint64_t) 0 );
	}
	result = bde_test_volume_open_synthetic_data(
	          volume_data,
	          0,
	          read_buffer );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          &( read_buffer[ 3 ] ),
	          "NTFS    ",
	          8 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error case where neither the size nor the number of volume header sectors is set
	 */
	for( block_index = 1;
	     block_index <= 3;
	     block_index++ )
	{
		byte_stream_copy_from_uint32_little_endian(
		 &( volume_data[ ( block_index * 65536 ) + 28 ] ),
		 0 );
	}
	result = bde_test_volume_open_synthetic_data(
	          volume_data,
	          0,
	          NULL );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Test error case where the bytes per sector cannot be determined
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( volume_data[ 11 ] ),
	 0 );

	result = bde_test_volume_open_synthetic_data(
	          volume_data,
	          0,
	          NULL );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	memory_free(
	 volume_data );

	/* Test error case where the bytes per sector derived from the metadata is not supported.
	 * The volume is locked hence no sector data is read
	 */
	volume_data = bde_test_volume_create_synthetic_data(
	               0,
	               0 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	byte_stream_copy_from_uint16_little_endian(
	 &( volume_data[ 11 ] ),
	 0 );

	/* A volume header size of 8192 in 8 sectors, which results in 1024 bytes per sector
	 */
	for( block_index = 1;
	     block_index <= 3;
	     block_index++ )
	{
		byte_stream_copy_from_uint32_little_endian(
		 &( volume_data[ ( block_index * 65536 ) + 28 ] ),
		 8 );
	}
	result = bde_test_volume_open_synthetic_data(
	          volume_data,
	          0,
	          NULL );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	memory_free(
	 volume_data );

	return( 1 );

on_error:
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

/* A file IO handle of which a specific function can be made to fail
 */
typedef struct bde_test_volume_io_handle bde_test_volume_io_handle_t;

struct bde_test_volume_io_handle
{
	/* The data
	 */
	const uint8_t *data;

	/* The data size
	 */
	size_t data_size;

	/* The current offset
	 */
	off64_t offset;

	/* Value to indicate the file IO handle is open
	 */
	int is_open;

	/* The function that fails
	 */
	int fail_function;

	/* The number of calls of the function before it fails, or -1 for none
	 */
	int attempts_before_fail;
};

enum BDE_TEST_VOLUME_IO_FUNCTIONS
{
	BDE_TEST_VOLUME_IO_FUNCTION_OPEN,
	BDE_TEST_VOLUME_IO_FUNCTION_CLOSE,
	BDE_TEST_VOLUME_IO_FUNCTION_READ,
	BDE_TEST_VOLUME_IO_FUNCTION_SEEK,
	BDE_TEST_VOLUME_IO_FUNCTION_IS_OPEN,
	BDE_TEST_VOLUME_IO_FUNCTION_GET_SIZE
};

/* Determines if a file IO handle function should fail
 * Returns 1 if so or 0 if not
 */
int bde_test_volume_io_handle_fails(
     bde_test_volume_io_handle_t *io_handle,
     int function_identifier )
{
	if( ( io_handle->fail_function != function_identifier )
	 || ( io_handle->attempts_before_fail < 0 ) )
	{
		return( 0 );
	}
	io_handle->attempts_before_fail--;

	return( io_handle->attempts_before_fail < 0 );
}

/* Opens the file IO handle
 * Returns 1 if successful or -1 on error
 */
int bde_test_volume_io_handle_open(
     bde_test_volume_io_handle_t *io_handle,
     int access_flags BDE_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error BDE_TEST_ATTRIBUTE_UNUSED )
{
	BDE_TEST_UNREFERENCED_PARAMETER( access_flags )
	BDE_TEST_UNREFERENCED_PARAMETER( error )

	if( bde_test_volume_io_handle_fails(
	     io_handle,
	     BDE_TEST_VOLUME_IO_FUNCTION_OPEN ) != 0 )
	{
		return( -1 );
	}
	io_handle->is_open = 1;

	return( 1 );
}

/* Closes the file IO handle
 * Returns 0 if successful or -1 on error
 */
int bde_test_volume_io_handle_close(
     bde_test_volume_io_handle_t *io_handle,
     libcerror_error_t **error BDE_TEST_ATTRIBUTE_UNUSED )
{
	BDE_TEST_UNREFERENCED_PARAMETER( error )

	if( bde_test_volume_io_handle_fails(
	     io_handle,
	     BDE_TEST_VOLUME_IO_FUNCTION_CLOSE ) != 0 )
	{
		return( -1 );
	}
	io_handle->is_open = 0;

	return( 0 );
}

/* Reads from the file IO handle
 * Returns the number of bytes read or -1 on error
 */
ssize_t bde_test_volume_io_handle_read(
         bde_test_volume_io_handle_t *io_handle,
         uint8_t *buffer,
         size_t size,
         libcerror_error_t **error BDE_TEST_ATTRIBUTE_UNUSED )
{
	BDE_TEST_UNREFERENCED_PARAMETER( error )

	if( bde_test_volume_io_handle_fails(
	     io_handle,
	     BDE_TEST_VOLUME_IO_FUNCTION_READ ) != 0 )
	{
		return( -1 );
	}
	if( (size_t) io_handle->offset >= io_handle->data_size )
	{
		return( 0 );
	}
	if( size > ( io_handle->data_size - (size_t) io_handle->offset ) )
	{
		size = io_handle->data_size - (size_t) io_handle->offset;
	}
	if( memory_copy(
	     buffer,
	     &( io_handle->data[ io_handle->offset ] ),
	     size ) == NULL )
	{
		return( -1 );
	}
	io_handle->offset += size;

	return( (ssize_t) size );
}

/* Seeks an offset in the file IO handle
 * Returns the offset or -1 on error
 */
off64_t bde_test_volume_io_handle_seek_offset(
         bde_test_volume_io_handle_t *io_handle,
         off64_t offset,
         int whence,
         libcerror_error_t **error BDE_TEST_ATTRIBUTE_UNUSED )
{
	BDE_TEST_UNREFERENCED_PARAMETER( error )

	if( bde_test_volume_io_handle_fails(
	     io_handle,
	     BDE_TEST_VOLUME_IO_FUNCTION_SEEK ) != 0 )
	{
		return( -1 );
	}
	if( whence == SEEK_CUR )
	{
		offset += io_handle->offset;
	}
	else if( whence == SEEK_END )
	{
		offset += (off64_t) io_handle->data_size;
	}
	io_handle->offset = offset;

	return( offset );
}

/* Determines if the file IO handle is open
 * Returns 1 if open, 0 if not or -1 on error
 */
int bde_test_volume_io_handle_is_open(
     bde_test_volume_io_handle_t *io_handle,
     libcerror_error_t **error BDE_TEST_ATTRIBUTE_UNUSED )
{
	BDE_TEST_UNREFERENCED_PARAMETER( error )

	if( bde_test_volume_io_handle_fails(
	     io_handle,
	     BDE_TEST_VOLUME_IO_FUNCTION_IS_OPEN ) != 0 )
	{
		return( -1 );
	}
	return( io_handle->is_open );
}

/* Retrieves the size of the file IO handle
 * Returns 1 if successful or -1 on error
 */
int bde_test_volume_io_handle_get_size(
     bde_test_volume_io_handle_t *io_handle,
     size64_t *size,
     libcerror_error_t **error BDE_TEST_ATTRIBUTE_UNUSED )
{
	BDE_TEST_UNREFERENCED_PARAMETER( error )

	if( bde_test_volume_io_handle_fails(
	     io_handle,
	     BDE_TEST_VOLUME_IO_FUNCTION_GET_SIZE ) != 0 )
	{
		return( -1 );
	}
	*size = (size64_t) io_handle->data_size;

	return( 1 );
}

/* Tests opening and closing a volume with a file IO handle of which the functions fail
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_open_io_errors(
     void )
{
	bde_test_volume_io_handle_t io_handle;

	libbde_volume_t   *volume             = NULL;
	libbfio_handle_t  *file_io_handle     = NULL;
	libcerror_error_t *error              = NULL;
	uint8_t           *volume_data        = NULL;
	int               function_identifier = 0;
	int               result              = 0;
	int               test_number         = 0;

	volume_data = bde_test_volume_create_synthetic_data(
	               1,
	               1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	io_handle.data      = volume_data;
	io_handle.data_size = 262144;

	result = libbfio_handle_initialize(
	          &file_io_handle,
	          (intptr_t *) &io_handle,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, int, libcerror_error_t **)) bde_test_volume_io_handle_open,
	          (int (*)(intptr_t *, libcerror_error_t **)) bde_test_volume_io_handle_close,
	          (ssize_t (*)(intptr_t *, uint8_t *, size_t, libcerror_error_t **)) bde_test_volume_io_handle_read,
	          NULL,
	          (off64_t (*)(intptr_t *, off64_t, int, libcerror_error_t **)) bde_test_volume_io_handle_seek_offset,
	          NULL,
	          (int (*)(intptr_t *, libcerror_error_t **)) bde_test_volume_io_handle_is_open,
	          (int (*)(intptr_t *, size64_t *, libcerror_error_t **)) bde_test_volume_io_handle_get_size,
	          LIBBFIO_FLAG_IO_HANDLE_NON_MANAGED,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_initialize(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( function_identifier = BDE_TEST_VOLUME_IO_FUNCTION_OPEN;
	     function_identifier <= BDE_TEST_VOLUME_IO_FUNCTION_GET_SIZE;
	     function_identifier++ )
	{
		for( test_number = 0;
		     test_number < 64;
		     test_number++ )
		{
			io_handle.offset               = 0;
			io_handle.is_open              = 0;
			io_handle.fail_function        = function_identifier;
			io_handle.attempts_before_fail = test_number;

			result = libbde_volume_open_file_io_handle(
			          volume,
			          file_io_handle,
			          LIBBDE_OPEN_READ,
			          &error );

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

				/* The volume has no file IO handle after a failed open
				 */
				result = libbde_volume_close(
				          volume,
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

				continue;
			}
			result = libbde_volume_close(
			          volume,
			          &error );

			/* The failure was not triggered if there are attempts left
			 */
			if( io_handle.attempts_before_fail >= 0 )
			{
				BDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 0 );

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
		BDE_TEST_ASSERT_LESS_THAN_INT(
		 "test_number",
		 test_number,
		 64 );
	}
	io_handle.fail_function = -1;

	result = libbde_volume_free(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 volume_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libbde_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

/* Tests opening a locked volume with memory functions that fail
 * A locked volume is used so that the crypto library is not involved
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_open_memory_errors(
     void )
{
	int *fail_counters[ 4 ] = {
		&bde_test_malloc_attempts_before_fail,
		&bde_test_memcpy_attempts_before_fail,
		&bde_test_memset_attempts_before_fail,
		&bde_test_realloc_attempts_before_fail };

	libbde_volume_t   *volume         = NULL;
	libbfio_handle_t  *file_io_handle = NULL;
	libcerror_error_t *error          = NULL;
	uint8_t           *volume_data    = NULL;
	int               counter_index   = 0;
	int               is_eow          = 0;
	int               result          = 0;
	int               test_number     = 0;

	for( is_eow = 0;
	     is_eow < 2;
	     is_eow++ )
	{
		volume_data = bde_test_volume_create_synthetic_data(
		               0,
		               (uint8_t) is_eow );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "volume_data",
		 volume_data );

		result = bde_test_open_file_io_handle(
		          &file_io_handle,
		          volume_data,
		          262144,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		for( counter_index = 0;
		     counter_index < 4;
		     counter_index++ )
		{
			for( test_number = 0;
			     test_number < 512;
			     test_number++ )
			{
				result = libbde_volume_initialize(
				          &volume,
				          &error );

				BDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				*( fail_counters[ counter_index ] ) = test_number;

				result = libbde_volume_open_file_io_handle(
				          volume,
				          file_io_handle,
				          LIBBDE_OPEN_READ,
				          &error );

				if( *( fail_counters[ counter_index ] ) != -1 )
				{
					*( fail_counters[ counter_index ] ) = -1;

					libcerror_error_free(
					 &error );

					result = libbde_volume_free(
					          &volume,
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

				result = libbde_volume_free(
				          &volume,
				          &error );

				BDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
			BDE_TEST_ASSERT_LESS_THAN_INT(
			 "test_number",
			 test_number,
			 512 );
		}
		result = bde_test_close_file_io_handle(
		          &file_io_handle,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		memory_free(
		 volume_data );

		volume_data = NULL;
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
	if( volume != NULL )
	{
		libbde_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

/* Tests the fallback to the secondary and tertiary metadata and the handling of missing or invalid
 * internal values
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_internal_values(
     void )
{
	uint8_t key_data[ 64 ];

	/* The functions store values of up to 64-bit in the data
	 */
	uint64_t aligned_data[ 16 ];
	uint64_t aligned_expected_data[ 16 ];

	libbde_internal_volume_t    *internal_volume         = NULL;
	libbde_io_handle_t          *io_handle               = NULL;
	libbde_key_protector_t      *key_protector           = NULL;
	libbde_metadata_t           *primary_metadata        = NULL;
	libbde_metadata_t           *secondary_metadata      = NULL;
	libbde_metadata_t           *tertiary_metadata       = NULL;
	libbde_password_keep_t      *password_keep           = NULL;
	libbfio_handle_t            *unopened_file_io_handle = NULL;
	libcdata_range_list_t       *metadata_range_list     = NULL;
	libbde_sector_data_vector_t *vector                  = NULL;
	libbde_volume_header_t      *volume_header           = NULL;
	libbde_volume_t             *volume                  = NULL;
	libbfio_handle_t            *file_io_handle          = NULL;
	libcerror_error_t           *error                   = NULL;
	uint8_t                     *data                    = (uint8_t *) aligned_data;
	uint8_t                     *expected_data           = (uint8_t *) aligned_expected_data;
	uint8_t                     *volume_data             = NULL;
	void                        *memset_result           = NULL;
	size_t                      data_size                = 0;
	int                         function_index           = 0;
	int                         metadata_index           = 0;
	int                         result                   = 0;

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	int *fail_counters[ 2 ] = {
		&bde_test_memcpy_attempts_before_fail,
		&bde_test_memset_attempts_before_fail };
	int counter_index       = 0;
	int test_number         = 0;
#endif

	memset_result = memory_set(
	                 key_data,
	                 0x12,
	                 64 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	volume_data = bde_test_volume_create_synthetic_data(
	               1,
	               0 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "volume_data",
	 volume_data );

	result = bde_test_open_file_io_handle(
	          &file_io_handle,
	          volume_data,
	          262144,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_initialize(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBBDE_OPEN_READ,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_volume    = (libbde_internal_volume_t *) volume;
	primary_metadata   = internal_volume->primary_metadata;
	secondary_metadata = internal_volume->secondary_metadata;
	tertiary_metadata  = internal_volume->tertiary_metadata;

	/* The metadata values are read from the secondary or tertiary metadata when needed.
	 * Functions 4 to 10 are the functions that retrieve a metadata value
	 */
	for( function_index = 4;
	     function_index < 11;
	     function_index++ )
	{
		memset_result = memory_set(
		                 expected_data,
		                 0,
		                 128 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );

		result = bde_test_volume_call_locked_function(
		          volume,
		          function_index,
		          expected_data,
		          &key_protector,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* 0: secondary metadata, 1: tertiary metadata, 2: no metadata
		 */
		for( metadata_index = 0;
		     metadata_index < 3;
		     metadata_index++ )
		{
			memset_result = memory_set(
			                 data,
			                 0,
			                 128 );

			BDE_TEST_ASSERT_IS_NOT_NULL(
			 "memset_result",
			 memset_result );

			internal_volume->primary_metadata   = NULL;
			internal_volume->secondary_metadata = ( metadata_index == 0 ) ? secondary_metadata : NULL;
			internal_volume->tertiary_metadata  = ( metadata_index == 1 ) ? tertiary_metadata : NULL;

			result = bde_test_volume_call_locked_function(
			          volume,
			          function_index,
			          data,
			          &key_protector,
			          &error );

			internal_volume->primary_metadata   = primary_metadata;
			internal_volume->secondary_metadata = secondary_metadata;
			internal_volume->tertiary_metadata  = tertiary_metadata;

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 ( metadata_index < 2 ) ? 1 : 0 );

			BDE_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			if( metadata_index < 2 )
			{
				result = memory_compare(
				          data,
				          expected_data,
				          128 );

				BDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 0 );
			}
		}
	}
	/* Test error cases where the IO handle is missing
	 */
	io_handle                  = internal_volume->io_handle;
	internal_volume->io_handle = NULL;

	result = libbde_volume_signal_abort(
	          volume,
	          &error );

	internal_volume->io_handle = io_handle;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Functions 2 (size) and 18 (unlock) require the IO handle
	 */
	for( function_index = 2;
	     function_index <= 18;
	     function_index += 16 )
	{
		internal_volume->io_handle = NULL;
		internal_volume->is_locked = (uint8_t) ( function_index == 18 );

		result = bde_test_volume_call_locked_function(
		          volume,
		          function_index,
		          data,
		          &key_protector,
		          &error );

		internal_volume->io_handle = io_handle;
		internal_volume->is_locked = 0;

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
	/* Test error cases where the password keep is missing
	 */
	password_keep = internal_volume->password_keep;

	for( function_index = 14;
	     function_index <= 17;
	     function_index++ )
	{
		internal_volume->password_keep = NULL;

		result = bde_test_volume_call_locked_function(
		          volume,
		          function_index,
		          data,
		          &key_protector,
		          &error );

		internal_volume->password_keep = password_keep;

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
	/* Test reading and seeking with invalid internal values
	 */
	result = (int) libbde_internal_volume_read_buffer_from_file_io_handle(
	                NULL,
	                file_io_handle,
	                data,
	                16,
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

	result = (int) libbde_internal_volume_seek_offset(
	                NULL,
	                0,
	                SEEK_SET,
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

	result = (int) libbde_volume_seek_offset(
	                volume,
	                0,
	                -1,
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

	/* 0: locked, 1: missing IO handle, 2: missing sector data vector, 3: negative offset
	 */
	vector = internal_volume->sector_data_vector;

	for( function_index = 0;
	     function_index < 4;
	     function_index++ )
	{
		internal_volume->is_locked          = (uint8_t) ( function_index == 0 );
		internal_volume->io_handle          = ( function_index == 1 ) ? NULL : io_handle;
		internal_volume->sector_data_vector = ( function_index == 2 ) ? NULL : vector;
		internal_volume->current_offset     = ( function_index == 3 ) ? -1 : 0;

		result = (int) libbde_internal_volume_read_buffer_from_file_io_handle(
		                internal_volume,
		                file_io_handle,
		                data,
		                16,
		                &error );

		internal_volume->is_locked          = 0;
		internal_volume->io_handle          = io_handle;
		internal_volume->sector_data_vector = vector;
		internal_volume->current_offset     = 0;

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
	/* 0: locked, 1: missing IO handle
	 */
	for( function_index = 0;
	     function_index < 2;
	     function_index++ )
	{
		internal_volume->is_locked = (uint8_t) ( function_index == 0 );
		internal_volume->io_handle = ( function_index == 1 ) ? NULL : io_handle;

		result = (int) libbde_internal_volume_seek_offset(
		                internal_volume,
		                0,
		                SEEK_SET,
		                &error );

		internal_volume->is_locked = 0;
		internal_volume->io_handle = io_handle;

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
#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* Test error cases of reading where memcpy fails
	 */
	bde_test_memcpy_attempts_before_fail = 0;

	result = (int) libbde_volume_read_buffer_at_offset(
	                volume,
	                data,
	                16,
	                0,
	                &error );

	bde_test_memcpy_attempts_before_fail = -1;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases of libbde_volume_set_keys where memcpy or memset fails
	 */
	for( counter_index = 0;
	     counter_index < 2;
	     counter_index++ )
	{
		for( test_number = 0;
		     test_number < 8;
		     test_number++ )
		{
			*( fail_counters[ counter_index ] ) = test_number;

			result = libbde_volume_set_keys(
			          volume,
			          key_data,
			          16,
			          key_data,
			          16,
			          &error );

			if( *( fail_counters[ counter_index ] ) != -1 )
			{
				*( fail_counters[ counter_index ] ) = -1;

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
		BDE_TEST_ASSERT_EQUAL_INT(
		 "test_number",
		 test_number,
		 2 );
	}
#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	/* Test error cases where open_read is called on a volume that already has values
	 */
	volume_header = internal_volume->volume_header;

	/* 0: volume header, 1: primary metadata, 2: secondary metadata, 3: tertiary metadata,
	 * 4: sector data vector
	 */
	for( function_index = 0;
	     function_index < 5;
	     function_index++ )
	{
		internal_volume->volume_header      = ( function_index == 0 ) ? volume_header : NULL;
		internal_volume->primary_metadata   = ( function_index == 1 ) ? primary_metadata : NULL;
		internal_volume->secondary_metadata = ( function_index == 2 ) ? secondary_metadata : NULL;
		internal_volume->tertiary_metadata  = ( function_index == 3 ) ? tertiary_metadata : NULL;
		internal_volume->sector_data_vector = ( function_index == 4 ) ? vector : NULL;

		result = libbde_internal_volume_open_read(
		          internal_volume,
		          file_io_handle,
		          &error );

		internal_volume->volume_header      = volume_header;
		internal_volume->primary_metadata   = primary_metadata;
		internal_volume->secondary_metadata = secondary_metadata;
		internal_volume->tertiary_metadata  = tertiary_metadata;
		internal_volume->sector_data_vector = vector;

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
	/* Test error cases of the internal functions
	 */
	result = libbde_internal_volume_open_read(
	          NULL,
	          file_io_handle,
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

	result = libbde_internal_volume_open_read_encrypt_on_write_data(
	          NULL,
	          file_io_handle,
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

	result = libbde_internal_volume_open_read_keys(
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

	result = libbde_internal_volume_unlock(
	          NULL,
	          file_io_handle,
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

	result = libbde_internal_volume_open_read_keys_from_metadata(
	          NULL,
	          primary_metadata,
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

	result = libbde_internal_volume_open_read_keys_from_metadata(
	          internal_volume,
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

	internal_volume->io_handle = NULL;

	result = libbde_internal_volume_unlock(
	          internal_volume,
	          file_io_handle,
	          &error );

	internal_volume->io_handle = io_handle;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases of reading the Encrypt-on-Write data and keys with missing values
	 */
	internal_volume->volume_header = NULL;

	result = libbde_internal_volume_open_read_encrypt_on_write_data(
	          internal_volume,
	          file_io_handle,
	          &error );

	internal_volume->volume_header = volume_header;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_volume->io_handle = NULL;

	result = libbde_internal_volume_open_read_encrypt_on_write_data(
	          internal_volume,
	          file_io_handle,
	          &error );

	internal_volume->io_handle = io_handle;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_volume->io_handle = NULL;

	result = libbde_internal_volume_open_read_keys_from_metadata(
	          internal_volume,
	          primary_metadata,
	          &error );

	internal_volume->io_handle = io_handle;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* The size of a locked volume cannot be retrieved
	 */
	internal_volume->is_locked = 1;

	result = libbde_volume_get_size(
	          volume,
	          (size64_t *) data,
	          &error );

	internal_volume->is_locked = 0;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* A startup key cannot be read while a file IO handle is set
	 */
	result = libbde_volume_read_startup_key(
	          volume,
	          "bde_test_volume",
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

#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )

	/* Test error cases where the read/write lock cannot be grabbed on close
	 */
	bde_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	result = libbde_volume_close(
	          volume,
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

#endif /* defined( HAVE_BDE_TEST_RWLOCK_HOOKS ) */

	/* The IO handle is missing when the volume is read
	 */
	internal_volume->io_handle = NULL;

	result = libbde_internal_volume_open_read(
	          internal_volume,
	          file_io_handle,
	          &error );

	internal_volume->io_handle = io_handle;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_volume->io_handle = NULL;

	result = libbde_volume_set_keys(
	          volume,
	          key_data,
	          16,
	          key_data,
	          16,
	          &error );

	internal_volume->io_handle = io_handle;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* The range list of the IO handle cannot be cleared on close
	 */
	metadata_range_list            = io_handle->metadata_range_list;
	io_handle->metadata_range_list = NULL;

	result = libbde_volume_close(
	          volume,
	          &error );

	io_handle->metadata_range_list = metadata_range_list;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Open the volume again to read the keys
	 */
	result = libbde_volume_free(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_initialize(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_open_file_io_handle(
	          volume,
	          file_io_handle,
	          LIBBDE_OPEN_READ,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_volume  = (libbde_internal_volume_t *) volume;
	primary_metadata = internal_volume->primary_metadata;

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* The sector data cannot be copied into the buffer
	 */
	bde_test_memcpy_fail_destination = data;

	result = (int) libbde_volume_read_buffer_at_offset(
	                volume,
	                data,
	                16,
	                0,
	                &error );

	bde_test_memcpy_fail_destination = NULL;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* The keys cannot be cleared before they are read from the metadata
	 */
	for( metadata_index = 0;
	     metadata_index < 2;
	     metadata_index++ )
	{
		internal_volume->keys_are_set = 0;

		bde_test_memset_fail_destination = ( metadata_index == 0 ) ? internal_volume->full_volume_encryption_key : internal_volume->tweak_key;

		result = libbde_internal_volume_open_read_keys_from_metadata(
		          internal_volume,
		          primary_metadata,
		          &error );

		bde_test_memset_fail_destination = NULL;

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
	/* The keys cannot be copied into a new encryption context,
	 * the AES implementation of libcaes does not copy the keys
	 */
	result = libbde_encryption_context_free(
	          &( internal_volume->encryption_context ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_volume->keys_are_set = 1;

	bde_test_memcpy_attempts_before_fail = 0;

	result = libbde_internal_volume_open_read_keys(
	          internal_volume,
	          &error );

	if( bde_test_memcpy_attempts_before_fail != -1 )
	{
		bde_test_memcpy_attempts_before_fail = -1;

		/* The function succeeds without a failure
		 */
		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "internal_volume->encryption_context",
		 internal_volume->encryption_context );
	}
	else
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

		BDE_TEST_ASSERT_IS_NULL(
		 "internal_volume->encryption_context",
		 internal_volume->encryption_context );
	}

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	/* The full volume encryption key in the metadata is too small
	 */
	internal_volume->keys_are_set = 0;
	data_size                     = primary_metadata->full_volume_encryption_key->data_size;

	primary_metadata->full_volume_encryption_key->data_size = 16;

	result = libbde_internal_volume_open_read_keys_from_metadata(
	          internal_volume,
	          primary_metadata,
	          &error );

	primary_metadata->full_volume_encryption_key->data_size = data_size;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* The size of a file IO handle that is not open cannot be retrieved
	 */
	result = libbde_volume_free(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_initialize(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_file_initialize(
	          &unopened_file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_internal_volume_open_read(
	          (libbde_internal_volume_t *) volume,
	          unopened_file_io_handle,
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

	result = libbfio_handle_free(
	          &unopened_file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_free(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bde_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 volume_data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( key_protector != NULL )
	{
		libbde_key_protector_free(
		 &key_protector,
		 NULL );
	}
	if( volume != NULL )
	{
		libbde_volume_free(
		 &volume,
		 NULL );
	}
	if( unopened_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &unopened_file_io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( volume_data != NULL )
	{
		memory_free(
		 volume_data );
	}
	return( 0 );
}

/* Tests the error cases of reading a startup key and of opening a volume
 * Returns 1 if successful or 0 if not
 */
int bde_test_volume_startup_key_errors(
     void )
{
	uint8_t bek_data[ 256 ];
	uint8_t startup_key_identifier[ 16 ];
	uint8_t startup_key[ 32 ];

	bde_test_volume_io_handle_t io_handle;

	libbde_volume_t   *volume             = NULL;
	libbfio_handle_t  *file_io_handle     = NULL;
	libcerror_error_t *error              = NULL;
	void              *memset_result      = NULL;
	size_t            bek_size            = 0;
	int               function_identifier = 0;
	int               result              = 0;
	int               test_number         = 0;

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	int *fail_counters[ 4 ] = {
		&bde_test_malloc_attempts_before_fail,
		&bde_test_memcpy_attempts_before_fail,
		&bde_test_memset_attempts_before_fail,
		&bde_test_realloc_attempts_before_fail };
	int counter_index       = 0;
	int not_triggered       = 0;
#endif

	memset_result = memory_set(
	                 startup_key_identifier,
	                 0x22,
	                 16 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 startup_key,
	                 0x44,
	                 32 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	bek_size = bde_test_volume_build_bek_data(
	            bek_data,
	            startup_key_identifier,
	            startup_key );

	io_handle.data      = bek_data;
	io_handle.data_size = bek_size;

	result = libbfio_handle_initialize(
	          &file_io_handle,
	          (intptr_t *) &io_handle,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, int, libcerror_error_t **)) bde_test_volume_io_handle_open,
	          (int (*)(intptr_t *, libcerror_error_t **)) bde_test_volume_io_handle_close,
	          (ssize_t (*)(intptr_t *, uint8_t *, size_t, libcerror_error_t **)) bde_test_volume_io_handle_read,
	          NULL,
	          (off64_t (*)(intptr_t *, off64_t, int, libcerror_error_t **)) bde_test_volume_io_handle_seek_offset,
	          NULL,
	          (int (*)(intptr_t *, libcerror_error_t **)) bde_test_volume_io_handle_is_open,
	          (int (*)(intptr_t *, size64_t *, libcerror_error_t **)) bde_test_volume_io_handle_get_size,
	          LIBBFIO_FLAG_IO_HANDLE_NON_MANAGED,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_initialize(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( function_identifier = BDE_TEST_VOLUME_IO_FUNCTION_OPEN;
	     function_identifier <= BDE_TEST_VOLUME_IO_FUNCTION_IS_OPEN;
	     function_identifier++ )
	{
		for( test_number = 0;
		     test_number < 16;
		     test_number++ )
		{
			io_handle.offset               = 0;
			io_handle.is_open              = 0;
			io_handle.fail_function        = function_identifier;
			io_handle.attempts_before_fail = test_number;

			result = libbde_volume_read_startup_key_file_io_handle(
			          volume,
			          file_io_handle,
			          &error );

			if( io_handle.attempts_before_fail >= 0 )
			{
				BDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				/* Discard the external key metadata for the next test
				 */
				result = libbde_volume_free(
				          &volume,
				          &error );

				BDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				result = libbde_volume_initialize(
				          &volume,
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
		}
		BDE_TEST_ASSERT_LESS_THAN_INT(
		 "test_number",
		 test_number,
		 16 );
	}
	io_handle.fail_function = -1;

#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )

	/* Test error case where the read/write lock cannot be released
	 */
	bde_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	result = libbde_volume_read_startup_key_file_io_handle(
	          volume,
	          file_io_handle,
	          &error );

	bde_test_pthread_rwlock_unlock_attempts_before_fail = -1;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbde_volume_free(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_volume_initialize(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_BDE_TEST_RWLOCK_HOOKS ) */

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* Test error cases where malloc, memcpy, memset or realloc fails
	 */
	for( counter_index = 0;
	     counter_index < 4;
	     counter_index++ )
	{
		for( test_number = 0;
		     test_number < 128;
		     test_number++ )
		{
			io_handle.offset = 0;

			*( fail_counters[ counter_index ] ) = test_number;

			result = libbde_volume_read_startup_key_file_io_handle(
			          volume,
			          file_io_handle,
			          &error );

			not_triggered = ( *( fail_counters[ counter_index ] ) != -1 );

			*( fail_counters[ counter_index ] ) = -1;

			if( not_triggered == 0 )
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

				continue;
			}
			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			/* Discard the external key metadata for the next test
			 */
			result = libbde_volume_free(
			          &volume,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libbde_volume_initialize(
			          &volume,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			break;
		}
		BDE_TEST_ASSERT_LESS_THAN_INT(
		 "test_number",
		 test_number,
		 128 );
	}
#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	/* Test error case where the metadata size is smaller than the metadata header
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( bek_data[ 0 ] ),
	 47 );
	byte_stream_copy_from_uint32_little_endian(
	 &( bek_data[ 12 ] ),
	 47 );

	io_handle.offset = 0;

	result = libbde_volume_read_startup_key_file_io_handle(
	          volume,
	          file_io_handle,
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

	/* Test error cases of open
	 */
	result = libbde_volume_open(
	          volume,
	          "bde_test_volume",
	          0,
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

	result = libbde_volume_open(
	          volume,
	          "",
	          LIBBDE_OPEN_READ,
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

	result = libbde_volume_open_file_io_handle(
	          volume,
	          NULL,
	          LIBBDE_OPEN_READ,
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

	result = libbde_volume_free(
	          &volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )
	bde_test_pthread_rwlock_unlock_attempts_before_fail = -1;
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libbde_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	libbde_volume_t *volume                      = NULL;
	libbfio_handle_t *file_io_handle             = NULL;
	libcerror_error_t *error                     = NULL;
	system_character_t *option_offset            = NULL;
	system_character_t *option_password          = NULL;
	system_character_t *option_recovery_password = NULL;
	system_character_t *option_startup_key       = NULL;
	system_character_t *source                   = NULL;
	system_integer_t option                      = 0;
	size_t string_length                         = 0;
	off64_t volume_offset                        = 0;
	int result                                   = 0;

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )
	uint8_t startup_key_identifier[ 16 ];
	uint8_t startup_key[ 32 ];
	uint8_t fvek[ 32 ];

	uint8_t *synthetic_volume_data               = NULL;
	void *memset_result                          = NULL;
#endif

	while( ( option = bde_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "o:p:r:s:" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );

			case (system_integer_t) 'o':
				option_offset = optarg;

				break;

			case (system_integer_t) 'p':
				option_password = optarg;

				break;

			case (system_integer_t) 'r':
				option_recovery_password = optarg;

				break;

			case (system_integer_t) 's':
				option_startup_key = optarg;

				break;
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	if( option_offset != NULL )
	{
		string_length = system_string_length(
		                 option_offset );

		result = bde_test_system_string_copy_from_64_bit_in_decimal(
		          option_offset,
		          string_length + 1,
		          (uint64_t *) &volume_offset,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( BDE_TEST_VOLUME_VERBOSE )
	libbde_notify_set_verbose(
	 1 );
	libbde_notify_set_stream(
	 stderr,
	 NULL );
#endif

	BDE_TEST_RUN(
	 "libbde_volume_initialize",
	 bde_test_volume_initialize );

	BDE_TEST_RUN(
	 "libbde_volume_free",
	 bde_test_volume_free );

	BDE_TEST_RUN(
	 "libbde_volume_close",
	 bde_test_volume_close );

	BDE_TEST_RUN(
	 "libbde_volume_set_keys",
	 bde_test_volume_set_keys );

	BDE_TEST_RUN(
	 "libbde_volume_set_password",
	 bde_test_volume_set_password );

	BDE_TEST_RUN(
	 "libbde_volume_set_recovery_password",
	 bde_test_volume_set_recovery_password );

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

	BDE_TEST_RUN(
	 "libbde_volume_synthetic_scenarios",
	 bde_test_volume_synthetic_scenarios );

	BDE_TEST_RUN(
	 "libbde_volume_open_damaged",
	 bde_test_volume_open_damaged );

	BDE_TEST_RUN(
	 "libbde_volume_open_io_errors",
	 bde_test_volume_open_io_errors );

	BDE_TEST_RUN(
	 "libbde_volume_internal_values",
	 bde_test_volume_internal_values );

	BDE_TEST_RUN(
	 "libbde_volume_startup_key_errors",
	 bde_test_volume_startup_key_errors );

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	BDE_TEST_RUN(
	 "libbde_volume_open_memory_errors",
	 bde_test_volume_open_memory_errors );

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#endif /* defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		result = libbfio_file_range_initialize(
		          &file_io_handle,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_range_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_range_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_file_range_set(
		          file_io_handle,
		          volume_offset,
		          0,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbde_check_volume_signature_file_io_handle(
		          file_io_handle,
		          &error );

		BDE_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )
	else
	{
		memset_result = memory_set(
		                 startup_key_identifier,
		                 0x22,
		                 16 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );

		memset_result = memory_set(
		                 startup_key,
		                 0x44,
		                 32 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );

		memset_result = memory_set(
		                 fvek,
		                 0x66,
		                 16 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );

		memset_result = memory_set(
		                 &( fvek[ 16 ] ),
		                 0x77,
		                 16 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );

		synthetic_volume_data = (uint8_t *) memory_allocate(
		                                     262144 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "synthetic_volume_data",
		 synthetic_volume_data );

		result = bde_test_volume_build_synthetic_volume(
		          synthetic_volume_data,
		          262144,
		          1,
		          0,
		          startup_key_identifier,
		          startup_key,
		          fvek,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = bde_test_open_file_io_handle(
		          &file_io_handle,
		          synthetic_volume_data,
		          262144,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

	if( ( source != NULL )
	 && ( result != 0 )
	 && ( volume_offset == 0 ) )
	{
		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_open",
		 bde_test_volume_open,
		 source,
		 option_password,
		 option_recovery_password,
		 option_startup_key );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_open_wide",
		 bde_test_volume_open_wide,
		 source,
		 option_password,
		 option_recovery_password,
		 option_startup_key );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_open_file_io_handle",
		 bde_test_volume_open_file_io_handle,
		 source,
		 option_password,
		 option_recovery_password,
		 option_startup_key );

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_open_close",
		 bde_test_volume_open_close,
		 source,
		 option_password,
		 option_recovery_password,
		 option_startup_key );
	}
	if( result != 0 )
	{
		/* Initialize volume for tests
		 */
		result = bde_test_volume_open_source(
		          &volume,
		          file_io_handle,
		          option_password,
		          option_recovery_password,
		          option_startup_key,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 "volume",
		 volume );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_signal_abort",
		 bde_test_volume_signal_abort,
		 volume );

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_is_locked",
		 bde_test_volume_is_locked,
		 volume );

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_internal_volume_read_buffer_from_file_io_handle",
		 bde_test_internal_volume_read_buffer_from_file_io_handle,
		 volume );

#endif /* defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_read_buffer",
		 bde_test_volume_read_buffer,
		 volume );

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_read_buffer_at_offset",
		 bde_test_volume_read_buffer_at_offset,
		 volume );

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_seek_offset",
		 bde_test_volume_seek_offset,
		 volume );

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_get_offset",
		 bde_test_volume_get_offset,
		 volume );

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_get_size",
		 bde_test_volume_get_size,
		 volume );

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_get_encryption_method",
		 bde_test_volume_get_encryption_method,
		 volume );

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_get_volume_identifier",
		 bde_test_volume_get_volume_identifier,
		 volume );

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_get_creation_time",
		 bde_test_volume_get_creation_time,
		 volume );

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_get_utf8_description_size",
		 bde_test_volume_get_utf8_description_size,
		 volume );

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_get_utf8_description",
		 bde_test_volume_get_utf8_description,
		 volume );

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_get_utf16_description_size",
		 bde_test_volume_get_utf16_description_size,
		 volume );

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_get_utf16_description",
		 bde_test_volume_get_utf16_description,
		 volume );

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_get_number_of_key_protectors",
		 bde_test_volume_get_number_of_key_protectors,
		 volume );

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_get_key_protector_by_index",
		 bde_test_volume_get_key_protector_by_index,
		 volume );

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_volume_lock_errors",
		 bde_test_volume_lock_errors,
		 volume );

		/* Clean up
		 */
		result = bde_test_volume_close_source(
		          &volume,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		BDE_TEST_ASSERT_IS_NULL(
		 "volume",
		 volume );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		if( source == NULL )
		{
			result = bde_test_close_file_io_handle(
			          &file_io_handle,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
		else
		{
			result = libbfio_handle_free(
			          &file_io_handle,
			          &error );

			BDE_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		BDE_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )
	if( synthetic_volume_data != NULL )
	{
		memory_free(
		 synthetic_volume_data );

		synthetic_volume_data = NULL;
	}
#endif
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( volume != NULL )
	{
		libbde_volume_free(
		 &volume,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )
	if( synthetic_volume_data != NULL )
	{
		memory_free(
		 synthetic_volume_data );
	}
#endif
	return( EXIT_FAILURE );
}

