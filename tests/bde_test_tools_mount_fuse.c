/*
 * Tools mount_fuse functions test program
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

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_FCNTL_H ) || defined( WINAPI )
#include <fcntl.h>
#endif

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
#include "../libbde/libbde_volume.h"
#endif
#include "bde_test_unused.h"

#include "../bdetools/mount_fuse.h"

mount_handle_t *bdemount_mount_handle = NULL;

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

typedef struct bde_test_directory bde_test_directory_t;

struct bde_test_directory
{
	/* The number of entries
	 */
	int number_of_entries;

	/* The index of the entry for which the filler fails, or -1 for none
	 */
	int fail_entry_index;

	/* The entry names
	 */
	char names[ 4 ][ 16 ];

	/* The entry stat info
	 */
	mount_fuse_stat_t stat_info[ 4 ];
};

/* Fills a test directory
 * Returns 0 if successful or 1 on error
 */
#if defined( HAVE_LIBFUSE3 )
int bde_test_tools_mount_fuse_filler(
     void *buffer,
     const char *name,
     const mount_fuse_stat_t *stat_info,
     off_t offset BDE_TEST_ATTRIBUTE_UNUSED,
     enum fuse_fill_dir_flags flags BDE_TEST_ATTRIBUTE_UNUSED )
#else
int bde_test_tools_mount_fuse_filler(
     void *buffer,
     const char *name,
     const mount_fuse_stat_t *stat_info,
     off_t offset BDE_TEST_ATTRIBUTE_UNUSED )
#endif
{
	bde_test_directory_t *directory  = NULL;
	size_t               name_length = 0;

	BDE_TEST_UNREFERENCED_PARAMETER( offset )
#if defined( HAVE_LIBFUSE3 )
	BDE_TEST_UNREFERENCED_PARAMETER( flags )
#endif

	directory = (bde_test_directory_t *) buffer;

	if( directory->number_of_entries == directory->fail_entry_index )
	{
		return( 1 );
	}
	name_length = narrow_string_length(
	               name );

	if( ( directory->number_of_entries >= 4 )
	 || ( name_length >= 16 ) )
	{
		return( 1 );
	}
	memory_copy(
	 directory->names[ directory->number_of_entries ],
	 name,
	 name_length + 1 );

	memory_copy(
	 &( directory->stat_info[ directory->number_of_entries ] ),
	 stat_info,
	 sizeof( mount_fuse_stat_t ) );

	directory->number_of_entries += 1;

	return( 0 );
}

/* Reads a directory into a test directory
 * Returns the result of mount_fuse_readdir
 */
int bde_test_tools_mount_fuse_read_directory(
     const char *path,
     bde_test_directory_t *directory,
     struct fuse_file_info *file_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_readdir(
	         path,
	         (void *) directory,
	         (mount_fuse_fill_dir_t) &bde_test_tools_mount_fuse_filler,
	         0,
	         file_info,
	         0 ) );
#else
	return( mount_fuse_readdir(
	         path,
	         (void *) directory,
	         (mount_fuse_fill_dir_t) &bde_test_tools_mount_fuse_filler,
	         0,
	         file_info ) );
#endif
}

/* Retrieves the stat info of a path
 * Returns the result of mount_fuse_getattr
 */
int bde_test_tools_mount_fuse_get_attributes(
     const char *path,
     mount_fuse_stat_t *stat_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_getattr(
	         path,
	         stat_info,
	         NULL ) );
#else
	return( mount_fuse_getattr(
	         path,
	         stat_info ) );
#endif
}

/* Tests the mount_fuse_set_stat_info function
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_fuse_set_stat_info(
     void )
{
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error         = NULL;
	void              *memset_result = NULL;
	int               result         = 0;

	memset_result = memory_set(
	                 &stat_info,
	                 0,
	                 sizeof( mount_fuse_stat_t ) );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Test regular cases
	 */
	result = mount_fuse_set_stat_info(
	          &stat_info,
	          1024,
	          0x8124,
	          (int64_t) 1000000001,
	          (int64_t) 2000000002,
	          (int64_t) 3000000003,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if !defined( __APPLE__ )
	BDE_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 1024 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_mode",
	 (int) stat_info.st_mode,
	 0x8124 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 1 );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_atime",
	 (int64_t) stat_info.st_atime,
	 (int64_t) 1 );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_ctime",
	 (int64_t) stat_info.st_ctime,
	 (int64_t) 2 );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mtime",
	 (int64_t) stat_info.st_mtime,
	 (int64_t) 3 );

#if defined( STAT_HAVE_NSEC )
	BDE_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_atime_nsec",
	 (int64_t) stat_info.st_atime_nsec,
	 (int64_t) 1 );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_ctime_nsec",
	 (int64_t) stat_info.st_ctime_nsec,
	 (int64_t) 2 );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mtime_nsec",
	 (int64_t) stat_info.st_mtime_nsec,
	 (int64_t) 3 );
#endif
#endif /* !defined( __APPLE__ ) */

	/* A directory has 2 links
	 */
	result = mount_fuse_set_stat_info(
	          &stat_info,
	          0,
	          0x416d,
	          0,
	          0,
	          0,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if !defined( __APPLE__ )
	BDE_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 2 );
#endif

	/* Test error cases
	 */
	result = mount_fuse_set_stat_info(
	          NULL,
	          1024,
	          0x8124,
	          0,
	          0,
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

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          (size64_t) UINT64_MAX,
	          0x8124,
	          0,
	          0,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_fuse_filldir function
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_fuse_filldir(
     void )
{
	bde_test_directory_t directory;
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error         = NULL;
	void              *memset_result = NULL;
	int               result         = 0;

	memset_result = memory_set(
	                 &directory,
	                 0,
	                 sizeof( bde_test_directory_t ) );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	directory.fail_entry_index = 1;

	/* Test regular cases
	 */
	result = mount_fuse_filldir(
	          (void *) &directory,
	          (mount_fuse_fill_dir_t) &bde_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
	          NULL,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 1 );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "directory.names[ 0 ]",
	 directory.names[ 0 ],
	 "name" );

	/* Test error cases
	 */
	result = mount_fuse_filldir(
	          (void *) &directory,
	          NULL,
	          "name",
	          &stat_info,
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

	/* The filler fails on the second entry
	 */
	result = mount_fuse_filldir(
	          (void *) &directory,
	          (mount_fuse_fill_dir_t) &bde_test_tools_mount_fuse_filler,
	          "other",
	          &stat_info,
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

#if defined( HAVE_BDE_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* Test mount_fuse_filldir with memset failing
	 */
	bde_test_memset_attempts_before_fail = 0;

	result = mount_fuse_filldir(
	          (void *) &directory,
	          (mount_fuse_fill_dir_t) &bde_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
	          NULL,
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
	return( 0 );
}

/* Tests the mount_fuse_open, mount_fuse_read and mount_fuse_release functions
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_fuse_open_read_release(
     void )
{
	struct fuse_file_info file_info;

	char buffer[ 16 ];

	void *memset_result = NULL;
	int  result         = 0;

	memset_result = memory_set(
	                 &file_info,
	                 0,
	                 sizeof( struct fuse_file_info ) );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	file_info.flags = O_RDONLY;

	/* Test regular cases
	 */
	result = mount_fuse_open(
	          "/bde1",
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BDE_TEST_ASSERT_NOT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	/* The unencrypted volume header contains the NTFS signature
	 */
	result = mount_fuse_read(
	          "/bde1",
	          buffer,
	          8,
	          3,
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 8 );

	result = memory_compare(
	          buffer,
	          "NTFS    ",
	          8 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = mount_fuse_read(
	          NULL,
	          buffer,
	          8,
	          0,
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/bde1",
	          buffer,
	          (size_t) INT_MAX + 1,
	          0,
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/bde1",
	          buffer,
	          8,
	          0,
	          NULL );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/bde1",
	          buffer,
	          8,
	          -1,
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* The file handle is already set
	 */
	result = mount_fuse_open(
	          "/bde1",
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          NULL,
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/bde1",
	          NULL );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/bde1",
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BDE_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	/* Releasing without a file handle succeeds
	 */
	result = mount_fuse_release(
	          "/bde1",
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_read(
	          "/bde1",
	          buffer,
	          8,
	          0,
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          NULL,
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/bde1",
	          NULL );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/bde2",
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	file_info.flags = O_WRONLY;

	result = mount_fuse_open(
	          "/bde1",
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EACCES );

	BDE_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	return( 1 );

on_error:
	if( file_info.fh != 0 )
	{
		mount_fuse_release(
		 "/bde1",
		 &file_info );
	}
	return( 0 );
}

/* Tests the mount_fuse_opendir, mount_fuse_readdir and mount_fuse_releasedir functions
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_fuse_directory(
     void )
{
	bde_test_directory_t directory;
	struct fuse_file_info file_info;

	void *memset_result   = NULL;
	int  fail_entry_index = 0;
	int  result           = 0;

	memset_result = memory_set(
	                 &file_info,
	                 0,
	                 sizeof( struct fuse_file_info ) );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 &directory,
	                 0,
	                 sizeof( bde_test_directory_t ) );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	directory.fail_entry_index = -1;

	/* Test regular cases
	 */
	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = bde_test_tools_mount_fuse_read_directory(
	          "/",
	          &directory,
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 3 );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "directory.names[ 0 ]",
	 directory.names[ 0 ],
	 "." );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "directory.names[ 1 ]",
	 directory.names[ 1 ],
	 ".." );

	BDE_TEST_ASSERT_EQUAL_STRING(
	 "directory.names[ 2 ]",
	 directory.names[ 2 ],
	 "bde1" );

#if !defined( __APPLE__ )
	BDE_TEST_ASSERT_EQUAL_INT(
	 "directory.stat_info[ 0 ].st_nlink",
	 (int) directory.stat_info[ 0 ].st_nlink,
	 2 );

	/* The root directory has no parent
	 */
	BDE_TEST_ASSERT_EQUAL_INT(
	 "directory.stat_info[ 1 ].st_mode",
	 (int) directory.stat_info[ 1 ].st_mode,
	 0 );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "directory.stat_info[ 2 ].st_size",
	 (int64_t) directory.stat_info[ 2 ].st_size,
	 (int64_t) 262656 );
#endif /* !defined( __APPLE__ ) */

	/* Test error cases
	 */
	for( fail_entry_index = 0;
	     fail_entry_index < 3;
	     fail_entry_index++ )
	{
		directory.number_of_entries = 0;
		directory.fail_entry_index  = fail_entry_index;

		result = bde_test_tools_mount_fuse_read_directory(
		          "/",
		          &directory,
		          &file_info );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );

		BDE_TEST_ASSERT_EQUAL_INT(
		 "directory.number_of_entries",
		 directory.number_of_entries,
		 fail_entry_index );
	}
	directory.number_of_entries = 0;
	directory.fail_entry_index  = -1;

	result = bde_test_tools_mount_fuse_read_directory(
	          NULL,
	          &directory,
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = bde_test_tools_mount_fuse_read_directory(
	          "/",
	          &directory,
	          NULL );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          NULL,
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          NULL );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	BDE_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = bde_test_tools_mount_fuse_read_directory(
	          "/",
	          &directory,
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          NULL,
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          NULL );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/bde2",
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	return( 1 );

on_error:
	if( file_info.fh != 0 )
	{
		mount_fuse_releasedir(
		 "/",
		 &file_info );
	}
	return( 0 );
}

/* Tests the mount_fuse_getattr function
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_fuse_getattr(
     void )
{
	mount_fuse_stat_t stat_info;

	int result = 0;

#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )
	struct fuse_file_info file_info;

	bde_test_directory_t directory;

	void *memset_result = NULL;
#endif

#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )
	memset_result = memory_set(
	                 &file_info,
	                 0,
	                 sizeof( struct fuse_file_info ) );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );
#endif

	/* Test regular cases
	 */
	result = bde_test_tools_mount_fuse_get_attributes(
	          "/",
	          &stat_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if !defined( __APPLE__ )
	BDE_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 2 );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 0 );
#endif

	result = bde_test_tools_mount_fuse_get_attributes(
	          "/bde1",
	          &stat_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if !defined( __APPLE__ )
	BDE_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 1 );

	BDE_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 262656 );
#endif

	/* Test error cases
	 */
	result = bde_test_tools_mount_fuse_get_attributes(
	          "/bde2",
	          &stat_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = bde_test_tools_mount_fuse_get_attributes(
	          "/foo",
	          &stat_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = bde_test_tools_mount_fuse_get_attributes(
	          "",
	          &stat_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = bde_test_tools_mount_fuse_get_attributes(
	          NULL,
	          &stat_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = bde_test_tools_mount_fuse_get_attributes(
	          "/",
	          NULL );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )

	/* The volume size and the times require the read/write lock of the volume
	 */
	bde_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = bde_test_tools_mount_fuse_get_attributes(
	          "/bde1",
	          &stat_info );

	bde_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Reading the root directory retrieves the size of the volume
	 */
	memset_result = memory_set(
	                 &directory,
	                 0,
	                 sizeof( bde_test_directory_t ) );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	directory.fail_entry_index = -1;

	bde_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = bde_test_tools_mount_fuse_read_directory(
	          "/",
	          &directory,
	          &file_info );

	bde_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 2 );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
#endif /* defined( HAVE_BDE_TEST_RWLOCK_HOOKS ) */

	return( 1 );

on_error:
#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )
	if( file_info.fh != 0 )
	{
		mount_fuse_releasedir(
		 "/",
		 &file_info );
	}
#endif
	return( 0 );
}

#if defined( HAVE_BDE_TEST_MEMORY )

/* Tests the mount_fuse_getattr and mount_fuse_open functions with malloc failing
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_fuse_malloc_errors(
     void )
{
	mount_fuse_stat_t stat_info;
	struct fuse_file_info file_info;

	void *memset_result = NULL;
	int result          = 0;

	memset_result = memory_set(
	                 &file_info,
	                 0,
	                 sizeof( struct fuse_file_info ) );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Creating the file entry fails
	 */
	bde_test_malloc_attempts_before_fail = 0;

	result = bde_test_tools_mount_fuse_get_attributes(
	          "/",
	          &stat_info );

	bde_test_malloc_attempts_before_fail = -1;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	bde_test_malloc_attempts_before_fail = 0;

	result = mount_fuse_open(
	          "/bde1",
	          &file_info );

	bde_test_malloc_attempts_before_fail = -1;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	BDE_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( HAVE_BDE_TEST_MEMORY ) */

/* Tests the mount_fuse_readdir function with failing sub entries and an invalid volume size
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_fuse_directory_failures(
     void )
{
	struct fuse_file_info file_info;

	bde_test_directory_t directory;

	void *memset_result = NULL;
	int result          = 0;

#if defined( HAVE_BDE_TEST_MEMORY )
	int test_number = 0;
#endif

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )
	mount_fuse_stat_t stat_info;

	libbde_volume_t *bde_volume = NULL;
	libcerror_error_t *error    = NULL;
	size64_t volume_size        = 0;
#endif

	memset_result = memory_set(
	                 &file_info,
	                 0,
	                 sizeof( struct fuse_file_info ) );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	memset_result = memory_set(
	                 &directory,
	                 0,
	                 sizeof( bde_test_directory_t ) );

	BDE_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = mount_fuse_opendir(
	          "/bde1",
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* The filler fails on the parent directory of the volume
	 */
	directory.number_of_entries = 0;
	directory.fail_entry_index  = 1;

	result = bde_test_tools_mount_fuse_read_directory(
	          "/bde1",
	          &directory,
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

#if defined( HAVE_BDE_TEST_MEMORY )

	/* The second allocation is that of the parent file entry
	 */
	directory.number_of_entries = 0;
	directory.fail_entry_index  = -1;

	bde_test_malloc_attempts_before_fail = 1;

	result = bde_test_tools_mount_fuse_read_directory(
	          "/bde1",
	          &directory,
	          &file_info );

	bde_test_malloc_attempts_before_fail = -1;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

#endif /* defined( HAVE_BDE_TEST_MEMORY ) */

	result = mount_fuse_releasedir(
	          "/bde1",
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	directory.fail_entry_index = -1;

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_BDE_TEST_MEMORY )

	/* The second and third allocation are that of the sub file entry and its name
	 */
	for( test_number = 1;
	     test_number <= 2;
	     test_number++ )
	{
		directory.number_of_entries = 0;

		bde_test_malloc_attempts_before_fail = test_number;

		result = bde_test_tools_mount_fuse_read_directory(
		          "/",
		          &directory,
		          &file_info );

		bde_test_malloc_attempts_before_fail = -1;

		BDE_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
#endif /* defined( HAVE_BDE_TEST_MEMORY ) */

#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )

	/* A volume size that does not fit in the stat info
	 */
	result = mount_file_system_get_volume_by_index(
	          bdemount_mount_handle->file_system,
	          0,
	          &bde_volume,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	volume_size = ( (libbde_internal_volume_t *) bde_volume )->io_handle->volume_size;

	( (libbde_internal_volume_t *) bde_volume )->io_handle->volume_size = (size64_t) UINT64_MAX;

	result = bde_test_tools_mount_fuse_get_attributes(
	          "/bde1",
	          &stat_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	directory.number_of_entries = 0;

	result = bde_test_tools_mount_fuse_read_directory(
	          "/",
	          &directory,
	          &file_info );

	( (libbde_internal_volume_t *) bde_volume )->io_handle->volume_size = volume_size;

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "directory.number_of_entries",
	 directory.number_of_entries,
	 2 );

#endif /* defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT ) */

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
#if defined( __GNUC__ ) && !defined( LIBBDE_DLL_IMPORT )
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
#endif
	if( file_info.fh != 0 )
	{
		mount_fuse_releasedir(
		 "/",
		 &file_info );
	}
	return( 0 );
}

/* Tests the mount_fuse_destroy function
 * Returns 1 if successful or 0 if not
 */
int bde_test_tools_mount_fuse_destroy(
     void )
{
	/* Test regular cases
	 */
	mount_fuse_destroy(
	 NULL );

	BDE_TEST_ASSERT_IS_NULL(
	 "bdemount_mount_handle",
	 bdemount_mount_handle );

	mount_fuse_destroy(
	 NULL );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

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
#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )
	libcerror_error_t *error = NULL;
	int result               = 0;
#endif

	BDE_TEST_UNREFERENCED_PARAMETER( argc )
	BDE_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

	BDE_TEST_RUN(
	 "mount_fuse_set_stat_info",
	 bde_test_tools_mount_fuse_set_stat_info );

	BDE_TEST_RUN(
	 "mount_fuse_filldir",
	 bde_test_tools_mount_fuse_filldir );

	/* Initialize the mount handle for the tests
	 */
	result = bde_test_tools_create_synthetic_volume_file(
	          _SYSTEM_STRING( "bde_test_tools_mount_fuse.raw" ),
	          LIBBDE_ENCRYPTION_METHOD_NONE,
	          0,
	          0 );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &bdemount_mount_handle,
	          1,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_path_prefix(
	          bdemount_mount_handle,
	          _SYSTEM_STRING( "/bde" ),
	          5,
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          bdemount_mount_handle,
	          _SYSTEM_STRING( "bde_test_tools_mount_fuse.raw" ),
	          &error );

	BDE_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	BDE_TEST_RUN(
	 "mount_fuse_open",
	 bde_test_tools_mount_fuse_open_read_release );

	BDE_TEST_RUN(
	 "mount_fuse_readdir",
	 bde_test_tools_mount_fuse_directory );

	BDE_TEST_RUN(
	 "mount_fuse_getattr",
	 bde_test_tools_mount_fuse_getattr );

#if defined( HAVE_BDE_TEST_MEMORY )

	BDE_TEST_RUN(
	 "mount_fuse_open with malloc failing",
	 bde_test_tools_mount_fuse_malloc_errors );

#endif /* defined( HAVE_BDE_TEST_MEMORY ) */

	BDE_TEST_RUN(
	 "mount_fuse_readdir failures",
	 bde_test_tools_mount_fuse_directory_failures );

	/* Closes and frees the mount handle
	 */
	BDE_TEST_RUN(
	 "mount_fuse_destroy",
	 bde_test_tools_mount_fuse_destroy );

	remove(
	 "bde_test_tools_mount_fuse.raw" );

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( bdemount_mount_handle != NULL )
	{
		mount_handle_free(
		 &bdemount_mount_handle,
		 NULL );
	}
	remove(
	 "bde_test_tools_mount_fuse.raw" );

	return( EXIT_FAILURE );

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */
}
