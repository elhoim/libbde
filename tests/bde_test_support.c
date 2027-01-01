/*
 * Library support functions test program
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

#include "bde_test_functions.h"
#include "bde_test_getopt.h"
#include "bde_test_libbde.h"
#include "bde_test_libbfio.h"
#include "bde_test_libcerror.h"
#include "bde_test_macros.h"
#include "bde_test_memory.h"
#include "bde_test_unused.h"

#if !defined( LIBBDE_HAVE_BFIO )

LIBBDE_EXTERN \
int libbde_check_volume_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

#endif /* !defined( LIBBDE_HAVE_BFIO ) */

/* Tests the libbde_get_version function
 * Returns 1 if successful or 0 if not
 */
int bde_test_get_version(
     void )
{
	const char *version_string = NULL;
	int result                 = 0;

	version_string = libbde_get_version();

	result = narrow_string_compare(
	          version_string,
	          LIBBDE_VERSION_STRING,
	          9 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libbde_get_access_flags_read function
 * Returns 1 if successful or 0 if not
 */
int bde_test_get_access_flags_read(
     void )
{
	int access_flags = 0;

	access_flags = libbde_get_access_flags_read();

	BDE_TEST_ASSERT_EQUAL_INT(
	 "access_flags",
	 access_flags,
	 LIBBDE_ACCESS_FLAG_READ );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libbde_get_codepage function
 * Returns 1 if successful or 0 if not
 */
int bde_test_get_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int codepage             = 0;
	int result               = 0;

	result = libbde_get_codepage(
	          &codepage,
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
	result = libbde_get_codepage(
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

/* Tests the libbde_set_codepage function
 * Returns 1 if successful or 0 if not
 */
int bde_test_set_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = libbde_set_codepage(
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
	result = libbde_set_codepage(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libbde_check_volume_signature function
 * Returns 1 if successful or 0 if not
 */
int bde_test_check_volume_signature(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( source != NULL )
	{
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

		/* Test check volume signature
		 */
		result = libbde_check_volume_signature(
		          narrow_source,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libbde_check_volume_signature(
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

	result = libbde_check_volume_signature(
	          "",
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

	result = libbde_check_volume_signature(
	          "nonexistent_bde_test_file",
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

	if( source != NULL )
	{
#if defined( HAVE_BDE_TEST_MEMORY )

		/* Test libbde_check_volume_signature with malloc failing in libbfio_file_initialize
		 */
		bde_test_malloc_attempts_before_fail = 0;

		result = libbde_check_volume_signature(
		          narrow_source,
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
#endif /* defined( HAVE_BDE_TEST_MEMORY ) */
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

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libbde_check_volume_signature_wide function
 * Returns 1 if successful or 0 if not
 */
int bde_test_check_volume_signature_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( source != NULL )
	{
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

		/* Test check volume signature
		 */
		result = libbde_check_volume_signature_wide(
		          wide_source,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libbde_check_volume_signature_wide(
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

	result = libbde_check_volume_signature_wide(
	          L"",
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

	result = libbde_check_volume_signature_wide(
	          L"nonexistent_bde_test_file",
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

	if( source != NULL )
	{
#if defined( HAVE_BDE_TEST_MEMORY )

		/* Test libbde_check_volume_signature_wide with malloc failing in libbfio_file_initialize
		 */
		bde_test_malloc_attempts_before_fail = 0;

		result = libbde_check_volume_signature_wide(
		          wide_source,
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
#endif /* defined( HAVE_BDE_TEST_MEMORY ) */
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

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libbde_check_volume_signature_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int bde_test_check_volume_signature_file_io_handle(
     const system_character_t *source )
{
	uint8_t empty_block[ 8192 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	void *memset_result              = NULL;
	void *memcpy_result              = NULL;
	size_t source_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 empty_block,
	                 0,
	                 sizeof( uint8_t ) * 8192 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	if( source != NULL )
	{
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

		source_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          source_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          source_length,
		          &error );
#endif
		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_handle_open(
		          file_io_handle,
		          LIBBFIO_OPEN_READ,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test check volume signature
		 */
		result = libbde_check_volume_signature_file_io_handle(
		          file_io_handle,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		BDE_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libbde_check_volume_signature_file_io_handle(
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

	/* Clean up
	 */
	if( source != NULL )
	{
		result = libbfio_handle_close(
		          file_io_handle,
		          &error );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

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
	}
	/* Test check volume signature with data too small
	 */
	result = bde_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 1,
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

	result = libbde_check_volume_signature_file_io_handle(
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

	result = bde_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test check volume signature with empty block
	 */
	result = bde_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          sizeof( uint8_t ) * 8192,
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

	result = libbde_check_volume_signature_file_io_handle(
	          file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = bde_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test check volume signature with synthetic BDE signatures
	 */
	/* 1. Windows 7 BDE identifier at offset 160 (unopened handle to test auto open/close)
	 */
	memcpy_result = memory_copy(
	                 &( empty_block[ 160 ] ),
	                 "\x3b\xd6\x67\x49\x29\x2e\xd8\x4a\x83\x99\xf6\xa3\x39\xe3\xd0\x01",
	                 16 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          empty_block,
	          512,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_check_volume_signature_file_io_handle(
	          file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

	/* 2. Used disk space only BDE identifier at offset 160
	 */
	memset_result = memory_set(
	                 empty_block,
	                 0,
	                 512 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memcpy_result = memory_copy(
	                 &( empty_block[ 160 ] ),
	                 "\x3b\x4d\xa8\x92\x80\xdd\x0e\x4d\x9e\x4e\xb1\xe3\x28\x4e\xae\xd8",
	                 16 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = bde_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          512,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_check_volume_signature_file_io_handle(
	          file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = bde_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* 3. Windows To Go BDE identifier at offset 424
	 */
	memset_result = memory_set(
	                 empty_block,
	                 0,
	                 512 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memcpy_result = memory_copy(
	                 &( empty_block[ 424 ] ),
	                 "\x3b\xd6\x67\x49\x29\x2e\xd8\x4a\x83\x99\xf6\xa3\x39\xe3\xd0\x01",
	                 16 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = bde_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          512,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_check_volume_signature_file_io_handle(
	          file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = bde_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* 4. Windows Vista -FVE-FS- signature at offset 3
	 */
	memset_result = memory_set(
	                 empty_block,
	                 0,
	                 512 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memcpy_result = memory_copy(
	                 &( empty_block[ 3 ] ),
	                 "-FVE-FS-",
	                 8 );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );

	result = bde_test_open_file_io_handle(
	          &file_io_handle,
	          empty_block,
	          512,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbde_check_volume_signature_file_io_handle(
	          file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = bde_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

/* Tests the libbde_check_volume_signature_file_io_handle function with memory functions that fail
 * Returns 1 if successful or 0 if not
 */
int bde_test_check_volume_signature_file_io_handle_memory_errors(
     void )
{
	int               *fail_counters[ 4 ] = {
		&bde_test_malloc_attempts_before_fail,
		&bde_test_memcpy_attempts_before_fail,
		&bde_test_memset_attempts_before_fail,
		&bde_test_realloc_attempts_before_fail };
	uint8_t           volume_data[ 512 ]  = { 0xeb, 0x58, 0x90, '-', 'F', 'V', 'E', '-', 'F', 'S', '-' };
	libbfio_handle_t  *file_io_handle     = NULL;
	libcerror_error_t *error              = NULL;
	int               counter_index       = 0;
	int               result              = 0;
	int               test_number         = 0;

	result = bde_test_open_file_io_handle(
	          &file_io_handle,
	          volume_data,
	          512,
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
		     test_number < 64;
		     test_number++ )
		{
			*( fail_counters[ counter_index ] ) = test_number;

			result = libbde_check_volume_signature_file_io_handle(
			          file_io_handle,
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
	result = bde_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

/* The functions of a file IO handle of which is_open or close fails
 */
int bde_test_support_fail_close = 0;

int bde_test_support_io_handle_get_size(
     intptr_t *io_handle BDE_TEST_ATTRIBUTE_UNUSED,
     size64_t *size,
     libcerror_error_t **error BDE_TEST_ATTRIBUTE_UNUSED )
{
	BDE_TEST_UNREFERENCED_PARAMETER( io_handle )
	BDE_TEST_UNREFERENCED_PARAMETER( error )

	*size = 8192;

	return( 1 );
}

int bde_test_support_io_handle_open(
     intptr_t *io_handle BDE_TEST_ATTRIBUTE_UNUSED,
     int access_flags BDE_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error BDE_TEST_ATTRIBUTE_UNUSED )
{
	BDE_TEST_UNREFERENCED_PARAMETER( io_handle )
	BDE_TEST_UNREFERENCED_PARAMETER( access_flags )
	BDE_TEST_UNREFERENCED_PARAMETER( error )

	return( 1 );
}

int bde_test_support_io_handle_close(
     intptr_t *io_handle BDE_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error BDE_TEST_ATTRIBUTE_UNUSED )
{
	BDE_TEST_UNREFERENCED_PARAMETER( io_handle )
	BDE_TEST_UNREFERENCED_PARAMETER( error )

	return( -1 );
}

ssize_t bde_test_support_io_handle_read(
         intptr_t *io_handle BDE_TEST_ATTRIBUTE_UNUSED,
         uint8_t *buffer,
         size_t size,
         libcerror_error_t **error BDE_TEST_ATTRIBUTE_UNUSED )
{
	BDE_TEST_UNREFERENCED_PARAMETER( io_handle )
	BDE_TEST_UNREFERENCED_PARAMETER( error )

	if( memory_set(
	     buffer,
	     0,
	     size ) == NULL )
	{
		return( -1 );
	}
	return( (ssize_t) size );
}

off64_t bde_test_support_io_handle_seek_offset(
         intptr_t *io_handle BDE_TEST_ATTRIBUTE_UNUSED,
         off64_t offset,
         int whence BDE_TEST_ATTRIBUTE_UNUSED,
         libcerror_error_t **error BDE_TEST_ATTRIBUTE_UNUSED )
{
	BDE_TEST_UNREFERENCED_PARAMETER( io_handle )
	BDE_TEST_UNREFERENCED_PARAMETER( whence )
	BDE_TEST_UNREFERENCED_PARAMETER( error )

	return( offset );
}

int bde_test_support_io_handle_is_open(
     intptr_t *io_handle BDE_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error BDE_TEST_ATTRIBUTE_UNUSED )
{
	BDE_TEST_UNREFERENCED_PARAMETER( io_handle )
	BDE_TEST_UNREFERENCED_PARAMETER( error )

	if( bde_test_support_fail_close != 0 )
	{
		return( 0 );
	}
	return( -1 );
}

/* Tests the libbde_check_volume_signature functions with failing file IO functions
 * Returns 1 if successful or 0 if not
 */
int bde_test_check_volume_signature_io_errors(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	int result                       = 0;

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	int test_number                  = 0;
#endif

	result = libbfio_handle_initialize(
	          &file_io_handle,
	          (intptr_t *) &bde_test_support_fail_close,
	          NULL,
	          NULL,
	          &bde_test_support_io_handle_open,
	          &bde_test_support_io_handle_close,
	          &bde_test_support_io_handle_read,
	          NULL,
	          &bde_test_support_io_handle_seek_offset,
	          NULL,
	          &bde_test_support_io_handle_is_open,
	          &bde_test_support_io_handle_get_size,
	          LIBBFIO_FLAG_IO_HANDLE_NON_MANAGED,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* It cannot be determined if the file IO handle is open
	 */
	bde_test_support_fail_close = 0;

	result = libbde_check_volume_signature_file_io_handle(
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

	/* The file IO handle cannot be closed
	 */
	bde_test_support_fail_close = 1;

	result = libbde_check_volume_signature_file_io_handle(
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

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* The file does not need to exist, the failures occur before it is opened
	 */
	for( test_number = 0;
	     test_number < 5;
	     test_number++ )
	{
		bde_test_malloc_attempts_before_fail = test_number;

		result = libbde_check_volume_signature(
		          "bde_test_support_nonexistent",
		          &error );

		bde_test_malloc_attempts_before_fail = -1;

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
#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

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
	libcerror_error_t *error          = NULL;
	system_character_t *option_offset = NULL;
	system_character_t *source        = NULL;
	system_integer_t option           = 0;
	size_t string_length              = 0;
	off64_t volume_offset             = 0;
	int result                        = 0;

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
			case (system_integer_t) 'r':
			case (system_integer_t) 's':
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
	BDE_TEST_RUN(
	 "libbde_get_version",
	 bde_test_get_version );

	BDE_TEST_RUN(
	 "libbde_get_access_flags_read",
	 bde_test_get_access_flags_read );

	BDE_TEST_RUN(
	 "libbde_get_codepage",
	 bde_test_get_codepage );

	BDE_TEST_RUN(
	 "libbde_set_codepage",
	 bde_test_set_codepage );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( volume_offset == 0 )
	{
		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_check_volume_signature",
		 bde_test_check_volume_signature,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_check_volume_signature_wide",
		 bde_test_check_volume_signature_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		BDE_TEST_RUN_WITH_ARGS(
		 "libbde_check_volume_signature_file_io_handle",
		 bde_test_check_volume_signature_file_io_handle,
		 source );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	BDE_TEST_RUN(
	 "libbde_check_volume_signature_file_io_handle with memory failures",
	 bde_test_check_volume_signature_file_io_handle_memory_errors );

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	BDE_TEST_RUN(
	 "libbde_check_volume_signature IO errors",
	 bde_test_check_volume_signature_io_errors );

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( EXIT_FAILURE );
}

