/*
 * Tools bdemount program test program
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
#include "../bdetools/mount_fuse.h"
#include "../bdetools/mount_handle.h"

/* The main function of the tool is renamed by the build
 */
#undef main
#undef wmain

extern int bde_test_tools_bdemount_main(
            int argc,
            char * const argv[] );

extern void bdemount_signal_handler(
             bdetools_signal_t signal );

extern mount_handle_t *bdemount_mount_handle;

extern int bdemount_abort;

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_UNISTD_H ) && defined( HAVE_FCNTL_H )

/* The fuse functions can only be replaced in versions of libfuse, before 3.17, where fuse_new is
 * not an inline function
 */
#if defined( HAVE_LIBFUSE3 ) && !defined( __APPLE__ )
#if ( FUSE_MAJOR_VERSION == 3 ) && ( FUSE_MINOR_VERSION < 17 )

#define HAVE_BDE_TEST_FUSE_HOOKS	1

#endif /* ( FUSE_MAJOR_VERSION == 3 ) && ( FUSE_MINOR_VERSION < 17 ) */
#endif /* defined( HAVE_LIBFUSE3 ) && !defined( __APPLE__ ) */

#if defined( HAVE_BDE_TEST_FUSE_HOOKS )

/* Replacements of the fuse functions, so that no file system is mounted
 * The functions override those of libfuse
 */
enum BDE_TEST_FUSE_FUNCTIONS
{
	BDE_TEST_FUSE_FUNCTION_NONE,
	BDE_TEST_FUSE_FUNCTION_OPT_ADD_ARG,
	BDE_TEST_FUSE_FUNCTION_NEW,
	BDE_TEST_FUSE_FUNCTION_MOUNT,
	BDE_TEST_FUSE_FUNCTION_DAEMONIZE,
	BDE_TEST_FUSE_FUNCTION_LOOP
};

int bde_test_fuse_fail_function        = BDE_TEST_FUSE_FUNCTION_NONE;
int bde_test_fuse_attempts_before_fail = 0;

static struct fuse_operations bde_test_fuse_operations;

static int bde_test_fuse_handle        = 0;

/* Determines if a fuse function should fail
 * Returns 1 if so or 0 if not
 */
int bde_test_fuse_fails(
     int function_identifier )
{
	if( bde_test_fuse_fail_function != function_identifier )
	{
		return( 0 );
	}
	return( bde_test_fuse_attempts_before_fail-- == 0 );
}

int fuse_opt_add_arg(
     struct fuse_args *args BDE_TEST_ATTRIBUTE_UNUSED,
     const char *argument )
{
	BDE_TEST_UNREFERENCED_PARAMETER( args )

	fprintf(
	 stdout,
	 "fuse_opt_add_arg: %s\n",
	 argument );

	if( bde_test_fuse_fails(
	     BDE_TEST_FUSE_FUNCTION_OPT_ADD_ARG ) != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

void fuse_opt_free_args(
      struct fuse_args *args BDE_TEST_ATTRIBUTE_UNUSED )
{
	BDE_TEST_UNREFERENCED_PARAMETER( args )
}

struct fuse *fuse_new(
              struct fuse_args *args BDE_TEST_ATTRIBUTE_UNUSED,
              const struct fuse_operations *operations,
              size_t operations_size,
              void *private_data BDE_TEST_ATTRIBUTE_UNUSED )
{
	BDE_TEST_UNREFERENCED_PARAMETER( args )
	BDE_TEST_UNREFERENCED_PARAMETER( private_data )

	if( ( bde_test_fuse_fails(
	       BDE_TEST_FUSE_FUNCTION_NEW ) != 0 )
	 || ( operations_size != sizeof( struct fuse_operations ) ) )
	{
		return( NULL );
	}
	bde_test_fuse_operations = *operations;

	return( (struct fuse *) &bde_test_fuse_handle );
}

int fuse_mount(
     struct fuse *handle BDE_TEST_ATTRIBUTE_UNUSED,
     const char *mount_point )
{
	BDE_TEST_UNREFERENCED_PARAMETER( handle )

	fprintf(
	 stdout,
	 "fuse_mount: %s\n",
	 mount_point );

	if( bde_test_fuse_fails(
	     BDE_TEST_FUSE_FUNCTION_MOUNT ) != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

int fuse_daemonize(
     int foreground )
{
	fprintf(
	 stdout,
	 "fuse_daemonize: %d\n",
	 foreground );

	if( bde_test_fuse_fails(
	     BDE_TEST_FUSE_FUNCTION_DAEMONIZE ) != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

/* Calls the operations like fuse would, on the volume
 */
int fuse_loop(
     struct fuse *handle BDE_TEST_ATTRIBUTE_UNUSED )
{
	mount_fuse_stat_t stat_info;

	BDE_TEST_UNREFERENCED_PARAMETER( handle )

	if( ( bde_test_fuse_operations.open != &mount_fuse_open )
	 || ( bde_test_fuse_operations.read != &mount_fuse_read )
	 || ( bde_test_fuse_operations.release != &mount_fuse_release )
	 || ( bde_test_fuse_operations.opendir != &mount_fuse_opendir )
	 || ( bde_test_fuse_operations.readdir != &mount_fuse_readdir )
	 || ( bde_test_fuse_operations.releasedir != &mount_fuse_releasedir )
	 || ( bde_test_fuse_operations.getattr != &mount_fuse_getattr )
	 || ( bde_test_fuse_operations.destroy != &mount_fuse_destroy ) )
	{
		return( -1 );
	}
	if( bde_test_fuse_operations.getattr(
	     "/bde1",
	     &stat_info,
	     NULL ) != 0 )
	{
		return( -1 );
	}
	fprintf(
	 stdout,
	 "fuse_loop: volume size: %d\n",
	 (int) stat_info.st_size );

	if( bde_test_fuse_fails(
	     BDE_TEST_FUSE_FUNCTION_LOOP ) != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

void fuse_unmount(
      struct fuse *handle BDE_TEST_ATTRIBUTE_UNUSED )
{
	BDE_TEST_UNREFERENCED_PARAMETER( handle )

	fprintf(
	 stdout,
	 "fuse_unmount\n" );
}

void fuse_destroy(
      struct fuse *handle BDE_TEST_ATTRIBUTE_UNUSED )
{
#if defined( HAVE_BDE_TEST_MEMORY )
	int malloc_attempts_before_fail  = bde_test_malloc_attempts_before_fail;
	int memset_attempts_before_fail  = bde_test_memset_attempts_before_fail;
	int realloc_attempts_before_fail = bde_test_realloc_attempts_before_fail;
#endif

	BDE_TEST_UNREFERENCED_PARAMETER( handle )

	fprintf(
	 stdout,
	 "fuse_destroy\n" );

#if defined( HAVE_BDE_TEST_MEMORY )
	/* Only the functions up to the end of the fuse loop are tested with memory functions that fail
	 */
	bde_test_malloc_attempts_before_fail  = -1;
	bde_test_memset_attempts_before_fail  = -1;
	bde_test_realloc_attempts_before_fail = -1;
#endif
	if( bde_test_fuse_operations.destroy != NULL )
	{
		bde_test_fuse_operations.destroy(
		 NULL );
	}
#if defined( HAVE_BDE_TEST_MEMORY )
	bde_test_malloc_attempts_before_fail  = malloc_attempts_before_fail;
	bde_test_memset_attempts_before_fail  = memset_attempts_before_fail;
	bde_test_realloc_attempts_before_fail = realloc_attempts_before_fail;
#endif
}

#endif /* defined( HAVE_BDE_TEST_FUSE_HOOKS ) */

/* Runs the main function of bdemount in a child process, since it keeps global state
 * The standard output and error of the child are stored in output
 * Returns the exit status of the child or -1 on error
 */
int bde_test_tools_bdemount_run_main(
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
		                   "bde_test_tools_bdemount.log",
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
		status = bde_test_tools_bdemount_main(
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
	               "bde_test_tools_bdemount.log",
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
	 "bde_test_tools_bdemount.log" );

	if( WIFEXITED( status ) == 0 )
	{
		return( -1 );
	}
	return( WEXITSTATUS( status ) );
}

typedef struct bde_test_bdemount_test bde_test_bdemount_test_t;

struct bde_test_bdemount_test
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

/* Tests the main function of bdemount
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_bdemount_main_arguments(
     void )
{
	char output[ 8192 ];

	bde_test_bdemount_test_t tests[ 9 ] = {
		{ { "bdemount", "-h", NULL },
		  EXIT_SUCCESS, "Usage: bdemount" },
		{ { "bdemount", "-V", NULL },
		  EXIT_SUCCESS, "Copyright" },
		{ { "bdemount", "-Z", NULL },
		  EXIT_FAILURE, "Invalid argument: -Z" },
		{ { "bdemount", NULL },
		  EXIT_FAILURE, "Missing source volume." },
		{ { "bdemount", "bde_test_tools_bdemount.raw", NULL },
		  EXIT_FAILURE, "Missing mount point." },
		{ { "bdemount", "-k", "aa", "bde_test_tools_bdemount.raw", "mount_point", NULL },
		  EXIT_FAILURE, "Unable to set keys." },
		{ { "bdemount", "-o", "x", "bde_test_tools_bdemount.raw", "mount_point", NULL },
		  EXIT_FAILURE, "Unable to set volume offset." },
		{ { "bdemount", "-u", "bde_test_tools_bdemount_locked.raw", "mount_point", NULL },
		  EXIT_FAILURE, "Unable to open source volume" },
		{ { "bdemount", "-u", "-v", "-o", "0", "-k", "00112233445566778899aabbccddeeff", "-p", "password",
		    "-r", "000011-000022-000033-000044-000055-000066-000077-000088", "-s",
		    "bde_test_tools_nonexistent.bek", "bde_test_tools_bdemount.raw", "mount_point", NULL },
		  EXIT_FAILURE, "Unable to open source volume" } };

	int result      = 0;
	int test_number = 0;

	for( test_number = 0;
	     test_number < 9;
	     test_number++ )
	{
		result = bde_test_tools_bdemount_run_main(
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

#if defined( HAVE_BDE_TEST_FUSE_HOOKS )

typedef struct bde_test_bdemount_mount_test bde_test_bdemount_mount_test_t;

struct bde_test_bdemount_mount_test
{
	/* The arguments of the main function
	 */
	const char *arguments[ 16 ];

	/* The fuse function that fails
	 */
	int fail_function;

	/* The number of calls of the fuse function before it fails
	 */
	int attempts_before_fail;

	/* The expected exit status
	 */
	int expected_result;

	/* A string that is expected in the output
	 */
	const char *expected_output;
};

/* Tests mounting by the main function of bdemount
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_bdemount_main_mount(
     void )
{
	char output[ 8192 ];

	bde_test_bdemount_mount_test_t tests[ 10 ] = {
		{ { "bdemount", "bde_test_tools_bdemount.raw", "mount_point", NULL },
		  BDE_TEST_FUSE_FUNCTION_NONE, 0,
		  EXIT_SUCCESS, "fuse_daemonize: 0\nfuse_loop: volume size: 262656\n" },
		{ { "bdemount", "-v", "bde_test_tools_bdemount.raw", "mount_point", NULL },
		  BDE_TEST_FUSE_FUNCTION_NONE, 0,
		  EXIT_SUCCESS, "fuse_unmount" },
		{ { "bdemount", "-X", "allow_other", "bde_test_tools_bdemount.raw", "mount_point", NULL },
		  BDE_TEST_FUSE_FUNCTION_NONE, 0,
		  EXIT_SUCCESS, "fuse_opt_add_arg: allow_other" },
		{ { "bdemount", "-X", "allow_other", "bde_test_tools_bdemount.raw", "mount_point", NULL },
		  BDE_TEST_FUSE_FUNCTION_OPT_ADD_ARG, 0,
		  EXIT_FAILURE, "Unable add fuse arguments." },
		{ { "bdemount", "-X", "allow_other", "bde_test_tools_bdemount.raw", "mount_point", NULL },
		  BDE_TEST_FUSE_FUNCTION_OPT_ADD_ARG, 1,
		  EXIT_FAILURE, "Unable add fuse arguments." },
		{ { "bdemount", "-X", "allow_other", "bde_test_tools_bdemount.raw", "mount_point", NULL },
		  BDE_TEST_FUSE_FUNCTION_OPT_ADD_ARG, 2,
		  EXIT_FAILURE, "Unable add fuse arguments." },
		{ { "bdemount", "bde_test_tools_bdemount.raw", "mount_point", NULL },
		  BDE_TEST_FUSE_FUNCTION_NEW, 0,
		  EXIT_FAILURE, "Unable to create fuse handle." },
		{ { "bdemount", "bde_test_tools_bdemount.raw", "mount_point", NULL },
		  BDE_TEST_FUSE_FUNCTION_MOUNT, 0,
		  EXIT_FAILURE, "Unable to fuse mount file system." },
		{ { "bdemount", "bde_test_tools_bdemount.raw", "mount_point", NULL },
		  BDE_TEST_FUSE_FUNCTION_DAEMONIZE, 0,
		  EXIT_FAILURE, "Unable to daemonize fuse." },
		{ { "bdemount", "bde_test_tools_bdemount.raw", "mount_point", NULL },
		  BDE_TEST_FUSE_FUNCTION_LOOP, 0,
		  EXIT_FAILURE, "Unable to run fuse loop." } };

	int result      = 0;
	int test_number = 0;

	for( test_number = 0;
	     test_number < 10;
	     test_number++ )
	{
		bde_test_fuse_fail_function        = tests[ test_number ].fail_function;
		bde_test_fuse_attempts_before_fail = tests[ test_number ].attempts_before_fail;

		result = bde_test_tools_bdemount_run_main(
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

#endif /* defined( HAVE_BDE_TEST_FUSE_HOOKS ) */

/* Tests the bdemount_signal_handler function, which closes stdin
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_bdemount_signal_handler(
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
		bdemount_signal_handler(
		 0 );

		if( ( bdemount_abort != 1 )
		 || ( fcntl(
		       STDIN_FILENO,
		       F_GETFD ) != -1 ) )
		{
			exit(
			 1 );
		}
		/* With a handle and stdin already closed
		 */
		if( mount_handle_initialize(
		     &bdemount_mount_handle,
		     1,
		     &error ) != 1 )
		{
			exit(
			 2 );
		}
		bdemount_abort = 0;

		bdemount_signal_handler(
		 0 );

		if( bdemount_abort != 1 )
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
		if( mount_handle_set_path_prefix(
		     bdemount_mount_handle,
		     _SYSTEM_STRING( "/bde" ),
		     5,
		     &error ) != 1 )
		{
			exit(
			 5 );
		}
		if( mount_handle_open(
		     bdemount_mount_handle,
		     _SYSTEM_STRING( "bde_test_tools_bdemount.raw" ),
		     &error ) != 1 )
		{
			exit(
			 6 );
		}
		if( mount_file_system_get_volume_by_index(
		     bdemount_mount_handle->file_system,
		     0,
		     &bde_volume,
		     &error ) != 1 )
		{
			exit(
			 7 );
		}
		io_handle                                              = ( (libbde_internal_volume_t *) bde_volume )->io_handle;
		( (libbde_internal_volume_t *) bde_volume )->io_handle = NULL;

		bdemount_abort = 0;

		bdemount_signal_handler(
		 0 );

		( (libbde_internal_volume_t *) bde_volume )->io_handle = io_handle;

		if( bdemount_abort != 1 )
		{
			exit(
			 8 );
		}

#endif /* defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

		if( mount_handle_free(
		     &bdemount_mount_handle,
		     &error ) != 1 )
		{
			exit(
			 9 );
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

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) && defined( HAVE_BDE_TEST_FUSE_HOOKS )

/* Tests the main function of bdemount with memory functions that fail
 * The volume is not encrypted hence the crypto library is not involved
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_bdemount_main_memory_errors(
     void )
{
	char output[ 8192 ];

	const char *arguments[] = {
		"bdemount", "-v", "-X", "ro", "bde_test_tools_bdemount.raw", "mount_point", NULL };

	int *fail_counters[ 3 ] = {
		&bde_test_malloc_attempts_before_fail,
		&bde_test_memset_attempts_before_fail,
		&bde_test_realloc_attempts_before_fail };

	int counter_index = 0;
	int result        = 0;
	int test_number   = 0;

	bde_test_fuse_fail_function = BDE_TEST_FUSE_FUNCTION_NONE;

	for( counter_index = 0;
	     counter_index < 3;
	     counter_index++ )
	{
		for( test_number = 0;
		     test_number < 512;
		     test_number++ )
		{
			result = bde_test_tools_bdemount_run_main(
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

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) && defined( HAVE_BDE_TEST_FUSE_HOOKS ) */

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
	          _SYSTEM_STRING( "bde_test_tools_bdemount.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_NONE,
	          0,
	          0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_bdemount_locked.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_AES_128_CBC,
	          0,
	          0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_RUN(
	 "bdemount main",
	 bde_test_tools_bdemount_main_arguments );

#if defined( HAVE_BDE_TEST_FUSE_HOOKS )

	BDE_TEST_RUN(
	 "bdemount main mount",
	 bde_test_tools_bdemount_main_mount );

#endif /* defined( HAVE_BDE_TEST_FUSE_HOOKS ) */

	BDE_TEST_RUN(
	 "bdemount_signal_handler",
	 bde_test_tools_bdemount_signal_handler );

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) && defined( HAVE_BDE_TEST_FUSE_HOOKS )

	BDE_TEST_RUN(
	 "bdemount main with memory failures",
	 bde_test_tools_bdemount_main_memory_errors );

#endif /* defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) && defined( HAVE_BDE_TEST_FUSE_HOOKS ) */

	remove(
	 "bde_test_tools_bdemount.raw" );
	remove(
	 "bde_test_tools_bdemount_locked.raw" );

#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_UNISTD_H ) && defined( HAVE_FCNTL_H ) */

	return( EXIT_SUCCESS );

#if !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_UNISTD_H ) && defined( HAVE_FCNTL_H )

on_error:
	remove(
	 "bde_test_tools_bdemount.raw" );
	remove(
	 "bde_test_tools_bdemount_locked.raw" );

	return( EXIT_FAILURE );

#endif /* !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && defined( HAVE_UNISTD_H ) && defined( HAVE_FCNTL_H ) */
}
