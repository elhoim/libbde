/*
 * Tools bdeinfo program test program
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

#if defined( HAVE_FCNTL_H )
#include <fcntl.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_UNISTD_H )
#include <sys/types.h>
#include <sys/wait.h>
#endif

#include "bde_test_libbde.h"
#include "bde_test_libcerror.h"
#include "bde_test_macros.h"
#include "bde_test_memory.h"
#include "bde_test_tools_synthetic_volume.h"
#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )
#include "../libbde/libbde_volume.h"
#endif
#include "bde_test_unused.h"

#include "../bdetools/bdetools_signal.h"
#include "../bdetools/info_handle.h"

/* The main function of the tool is renamed by the build
 */
#undef main
#undef wmain

extern int bde_test_tools_bdeinfo_main(
            int argc,
            char * const argv[] );

extern void bdeinfo_signal_handler(
             bdetools_signal_t signal );

extern info_handle_t *bdeinfo_info_handle;

extern int bdeinfo_abort;

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_UNISTD_H ) && defined( HAVE_FCNTL_H )

/* Runs the main function of bdeinfo in a child process, since it keeps global state
 * The standard output and error of the child are stored in output
 * Returns the exit status of the child or -1 on error
 */
int bde_test_tools_bdeinfo_run_main(
     const char * const arguments[],
     int *fail_counter,
     int attempts_before_fail,
     char *output,
     size_t output_size )
{
	char *argv[ 16 ];

	FILE *file_stream   = NULL;
	size_t read_count   = 0;
	pid_t process_id    = 0;
	int argc            = 0;
	int file_descriptor = -1;
	int status          = 0;

	while( ( argc < 15 )
	    && ( arguments[ argc ] != NULL ) )
	{
		argv[ argc ] = (char *) arguments[ argc ];

		argc++;
	}
	argv[ argc ] = NULL;

	fflush(
	 stdout );
	fflush(
	 stderr );

	process_id = fork();

	if( process_id == -1 )
	{
		return( -1 );
	}
	if( process_id == 0 )
	{
		file_descriptor = open(
		                   "bde_test_tools_bdeinfo.log",
		                   O_WRONLY | O_CREAT | O_TRUNC,
		                   0644 );

		if( ( file_descriptor == -1 )
		 || ( dup2(
		       file_descriptor,
		       STDOUT_FILENO ) == -1 )
		 || ( dup2(
		       file_descriptor,
		       STDERR_FILENO ) == -1 ) )
		{
			_exit(
			 127 );
		}
		close(
		 file_descriptor );

		if( fail_counter != NULL )
		{
			*fail_counter = attempts_before_fail;
		}
		status = bde_test_tools_bdeinfo_main(
		          argc,
		          argv );

		/* Report if the injected failure did not occur
		 */
		if( ( fail_counter != NULL )
		 && ( *fail_counter != -1 ) )
		{
			*fail_counter = -1;

			status += 64;
		}
		exit(
		 status );
	}
	if( waitpid(
	     process_id,
	     &status,
	     0 ) != process_id )
	{
		return( -1 );
	}
	output[ 0 ] = 0;

	file_stream = file_stream_open(
	               "bde_test_tools_bdeinfo.log",
	               FILE_STREAM_OPEN_READ );

	if( file_stream == NULL )
	{
		return( -1 );
	}
	read_count = file_stream_read(
	              file_stream,
	              output,
	              output_size - 1 );

	output[ read_count ] = 0;

	file_stream_close(
	 file_stream );

	remove(
	 "bde_test_tools_bdeinfo.log" );

	if( WIFEXITED( status ) == 0 )
	{
		return( -1 );
	}
	return( WEXITSTATUS( status ) );
}

typedef struct bde_test_bdeinfo_test bde_test_bdeinfo_test_t;

struct bde_test_bdeinfo_test
{
	/* The arguments of the main function
	 */
	const char *arguments[ 16 ];

	/* The expected exit status
	 */
	int expected_result;

	/* A string that is expected in the output
	 */
	const char *expected_output;
};

/* Tests the main function of bdeinfo
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_bdeinfo_main_arguments(
     void )
{
	char output[ 8192 ];

	bde_test_bdeinfo_test_t tests[ 11 ] = {
		{ { "bdeinfo", "-h", NULL },
		  EXIT_SUCCESS, "Usage: bdeinfo" },
		{ { "bdeinfo", "-V", NULL },
		  EXIT_SUCCESS, "Copyright" },
		{ { "bdeinfo", "-Z", NULL },
		  EXIT_FAILURE, "Invalid argument: -Z" },
		{ { "bdeinfo", NULL },
		  EXIT_FAILURE, "Missing source volume." },
		{ { "bdeinfo", "bde_test_tools_bdeinfo.raw", NULL },
		  EXIT_SUCCESS, "BitLocker Drive Encryption information:" },
		{ { "bdeinfo", "-u", "-v", "-o", "0", "-k", "00112233445566778899aabbccddeeff", "-p", "password",
		    "-r", "000011-000022-000033-000044-000055-000066-000077-000088", "-s",
		    "bde_test_tools_nonexistent.bek", "bde_test_tools_bdeinfo.raw", NULL },
		  EXIT_FAILURE, "Unable to open: " },
		{ { "bdeinfo", "-u", "-o", "0", "-k", "00112233445566778899aabbccddeeff", "-p", "password", "-r",
		    "000011-000022-000033-000044-000055-000066-000077-000088", "bde_test_tools_bdeinfo.raw", NULL },
		  EXIT_SUCCESS, "Size" },
		{ { "bdeinfo", "-u", "bde_test_tools_bdeinfo_locked.raw", NULL },
		  EXIT_SUCCESS, "Is locked" },
		{ { "bdeinfo", "-k", "aa", "bde_test_tools_bdeinfo.raw", NULL },
		  EXIT_FAILURE, "Unable to set keys." },
		{ { "bdeinfo", "-o", "x", "bde_test_tools_bdeinfo.raw", NULL },
		  EXIT_FAILURE, "Unable to set volume offset." },
		{ { "bdeinfo", "bde_test_tools_nonexistent.raw", NULL },
		  EXIT_FAILURE, "Unable to open: bde_test_tools_nonexistent.raw." } };

	int result      = 0;
	int test_number = 0;

	for( test_number = 0;
	     test_number < 11;
	     test_number++ )
	{
		result = bde_test_tools_bdeinfo_run_main(
		          tests[ test_number ].arguments,
		          NULL,
		          0,
		          output,
		          8192 );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 tests[ test_number ].expected_result );

		BDE_TEST_ASSERT_IS_NOT_NULL(
		 tests[ test_number ].expected_output,
		 narrow_string_search_string(
		  output,
		  tests[ test_number ].expected_output,
		  8192 ) );
	}
	return( 1 );

on_error:
	return( 0 );
}

/* Tests the bdeinfo_signal_handler function, which closes stdin
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_bdeinfo_signal_handler(
     void )
{
	libcerror_error_t *error      = NULL;
#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )
	libbde_io_handle_t *io_handle = NULL;
	libbde_volume_t *bde_volume   = NULL;
#endif
	pid_t process_id              = 0;
	int result                    = 0;
	int status                    = 0;

	fflush(
	 stdout );

	process_id = fork();

	BDE_TEST_ASSERT_NOT_EQUAL_INT(
	 "process_id",
	 (int) process_id,
	 -1 );

	if( process_id == 0 )
	{
		/* Without a handle
		 */
		bdeinfo_signal_handler(
		 0 );

		if( ( bdeinfo_abort != 1 )
		 || ( fcntl(
		       STDIN_FILENO,
		       F_GETFD ) != -1 ) )
		{
			exit(
			 1 );
		}
		/* With a handle and stdin already closed
		 */
		if( info_handle_initialize(
		     &bdeinfo_info_handle,
		     1,
		     &error ) != 1 )
		{
			exit(
			 2 );
		}
		bdeinfo_abort = 0;

		bdeinfo_signal_handler(
		 0 );

		if( bdeinfo_abort != 1 )
		{
			exit(
			 3 );
		}
#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

		/* Occupy the descriptor of stdin, so that the signal handler does not close the volume
		 */
		if( open(
		     "/dev/null",
		     O_RDONLY ) != STDIN_FILENO )
		{
			exit(
			 4 );
		}
		/* The abort cannot be signaled to a volume without an IO handle
		 */
		if( info_handle_open(
		     bdeinfo_info_handle,
		     _SYSTEM_STRING( "bde_test_tools_bdeinfo.raw" ),
		     &error ) != 1 )
		{
			exit(
			 5 );
		}
		bde_volume = bdeinfo_info_handle->volume;
		io_handle                                              = ( (libbde_internal_volume_t *) bde_volume )->io_handle;
		( (libbde_internal_volume_t *) bde_volume )->io_handle = NULL;

		bdeinfo_abort = 0;

		bdeinfo_signal_handler(
		 0 );

		( (libbde_internal_volume_t *) bde_volume )->io_handle = io_handle;

		if( bdeinfo_abort != 1 )
		{
			exit(
			 6 );
		}

#endif /* defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

		if( info_handle_free(
		     &bdeinfo_info_handle,
		     &error ) != 1 )
		{
			exit(
			 7 );
		}
		exit(
		 0 );
	}
	result = (int) waitpid(
	                process_id,
	                &status,
	                0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 (int) process_id );

	BDE_TEST_ASSERT_NOT_EQUAL_INT(
	 "WIFEXITED( status )",
	 WIFEXITED( status ),
	 0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "WEXITSTATUS( status )",
	 WEXITSTATUS( status ),
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

/* Tests the main function of bdeinfo with memory functions that fail
 * The volume is not encrypted hence the crypto library is not involved
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_bdeinfo_main_memory_errors(
     void )
{
	char output[ 8192 ];

	const char *arguments[] = {
		"bdeinfo", "-u", "bde_test_tools_bdeinfo.raw", NULL };

	int *fail_counters[ 3 ] = {
		&bde_test_malloc_attempts_before_fail,
		&bde_test_memset_attempts_before_fail,
		&bde_test_realloc_attempts_before_fail };

	int counter_index = 0;
	int result        = 0;
	int test_number   = 0;

	for( counter_index = 0;
	     counter_index < 3;
	     counter_index++ )
	{
		for( test_number = 0;
		     test_number < 512;
		     test_number++ )
		{
			result = bde_test_tools_bdeinfo_run_main(
			          arguments,
			          fail_counters[ counter_index ],
			          test_number,
			          output,
			          8192 );

			/* The injected failure did not occur
			 */
			if( result >= 64 )
			{
				BDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 64 + EXIT_SUCCESS );

				break;
			}
			/* The process must not crash, some failures are not fatal
			 */
			if( result != EXIT_SUCCESS )
			{
				BDE_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 EXIT_FAILURE );
			}
		}
		BDE_TEST_ASSERT_LESS_THAN_INT(
		 "test_number",
		 test_number,
		 512 );
	}
	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_UNISTD_H ) && defined( HAVE_FCNTL_H ) */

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
#if !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_UNISTD_H ) && defined( HAVE_FCNTL_H )
	int result = 0;
#endif

	BDE_TEST_UNREFERENCED_PARAMETER( argc )
	BDE_TEST_UNREFERENCED_PARAMETER( argv )

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_UNISTD_H ) && defined( HAVE_FCNTL_H )

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_bdeinfo.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_NONE,
	          0,
	          0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_bdeinfo_locked.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC,
	          0,
	          0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_RUN(
	 "bdeinfo main",
	 bde_test_tools_bdeinfo_main_arguments );

	BDE_TEST_RUN(
	 "bdeinfo_signal_handler",
	 bde_test_tools_bdeinfo_signal_handler );

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	BDE_TEST_RUN(
	 "bdeinfo main with memory failures",
	 bde_test_tools_bdeinfo_main_memory_errors );

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	remove(
	 "bde_test_tools_bdeinfo.raw" );
	remove(
	 "bde_test_tools_bdeinfo_locked.raw" );

#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_UNISTD_H ) && defined( HAVE_FCNTL_H ) */

	return( EXIT_SUCCESS );

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_UNISTD_H ) && defined( HAVE_FCNTL_H )

on_error:
	remove(
	 "bde_test_tools_bdeinfo.raw" );
	remove(
	 "bde_test_tools_bdeinfo_locked.raw" );

	return( EXIT_FAILURE );

#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_UNISTD_H ) && defined( HAVE_FCNTL_H ) */
}
