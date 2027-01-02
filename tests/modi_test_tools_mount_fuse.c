/*
 * Tools mount_fuse functions test program
 *
 * Copyright (C) 2012-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include "modi_test_function_hooks.h"
#include "modi_test_functions.h"
#include "modi_test_libbfio.h"
#include "modi_test_libcerror.h"
#include "modi_test_libmodi.h"
#include "modi_test_macros.h"
#include "modi_test_memory.h"
#include "modi_test_unused.h"

#include "../libmodi/libmodi_handle.h"

#include "../moditools/mount_file_system.h"
#include "../moditools/mount_fuse.h"
#include "../moditools/mount_handle.h"

#if !defined( LIBMODI_HAVE_BFIO )

LIBMODI_EXTERN \
int libmodi_handle_open_file_io_handle(
     libmodi_handle_t *handle,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libmodi_error_t **error );

#endif /* !defined( LIBMODI_HAVE_BFIO ) */

/* The mount handle used by the mount_fuse functions
 */
mount_handle_t *modimount_mount_handle = NULL;

/* The handle of the image, managed by the mount handle
 */
libmodi_handle_t *modi_test_handle = NULL;

#if ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) ) && !defined( __APPLE__ )

#define MODI_TEST_TOOLS_MOUNT_FUSE	1

/* The directory entries passed to the filler function
 */
int modi_test_number_of_directory_entries = 0;
int modi_test_filler_attempts_before_fail = -1;
char modi_test_directory_entry_names[ 4 ][ 16 ];
size64_t modi_test_directory_entry_sizes[ 4 ];

/* Filler function that stores the directory entries
 * Returns 0 if successful or 1 on error
 */
#if defined( HAVE_LIBFUSE3 )
int modi_test_tools_mount_fuse_filler(
     void *buffer MODI_TEST_ATTRIBUTE_UNUSED,
     const char *name,
     const mount_fuse_stat_t *stat_info,
     off_t offset MODI_TEST_ATTRIBUTE_UNUSED,
     enum fuse_fill_dir_flags flags MODI_TEST_ATTRIBUTE_UNUSED )
#else
int modi_test_tools_mount_fuse_filler(
     void *buffer MODI_TEST_ATTRIBUTE_UNUSED,
     const char *name,
     const mount_fuse_stat_t *stat_info,
     off_t offset MODI_TEST_ATTRIBUTE_UNUSED )
#endif
{
	MODI_TEST_UNREFERENCED_PARAMETER( buffer )
	MODI_TEST_UNREFERENCED_PARAMETER( offset )
#if defined( HAVE_LIBFUSE3 )
	MODI_TEST_UNREFERENCED_PARAMETER( flags )
#endif

	if( modi_test_filler_attempts_before_fail == 0 )
	{
		modi_test_filler_attempts_before_fail = -1;

		return( 1 );
	}
	else if( modi_test_filler_attempts_before_fail > 0 )
	{
		modi_test_filler_attempts_before_fail--;
	}
	if( modi_test_number_of_directory_entries < 4 )
	{
		narrow_string_snprintf(
		 modi_test_directory_entry_names[ modi_test_number_of_directory_entries ],
		 16,
		 "%s",
		 name );

		modi_test_directory_entry_sizes[ modi_test_number_of_directory_entries ] = (size64_t) stat_info->st_size;
	}
	modi_test_number_of_directory_entries++;

	return( 0 );
}

#if defined( HAVE_LIBFUSE3 )
#define modi_test_mount_fuse_getattr( path, stat_info ) mount_fuse_getattr( path, stat_info, NULL )
#define modi_test_mount_fuse_readdir( path, filler, file_info ) mount_fuse_readdir( path, NULL, filler, 0, file_info, (enum fuse_readdir_flags) 0 )
#else
#define modi_test_mount_fuse_getattr( path, stat_info ) mount_fuse_getattr( path, stat_info )
#define modi_test_mount_fuse_readdir( path, filler, file_info ) mount_fuse_readdir( path, NULL, filler, 0, file_info )
#endif

/* Creates the mount handle with a single raw image
 * Returns 1 if successful or -1 on error
 */
int modi_test_tools_mount_fuse_open_mount_handle(
     libbfio_handle_t **file_io_handle,
     uint8_t *data,
     size_t data_size,
     libcerror_error_t **error )
{
	libmodi_handle_t *modi_handle = NULL;

	if( mount_handle_initialize(
	     &modimount_mount_handle,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( mount_handle_set_path_prefix(
	     modimount_mount_handle,
	     _SYSTEM_STRING( "/modi" ),
	     6,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( modi_test_open_file_io_handle(
	     file_io_handle,
	     data,
	     data_size,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libmodi_handle_initialize(
	     &modi_handle,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libmodi_handle_open_file_io_handle(
	     modi_handle,
	     *file_io_handle,
	     LIBMODI_OPEN_READ,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( mount_file_system_append_handle(
	     modimount_mount_handle->file_system,
	     modi_handle,
	     error ) != 1 )
	{
		goto on_error;
	}
	modi_test_handle = modi_handle;

	return( 1 );

on_error:
	if( modi_handle != NULL )
	{
		libmodi_handle_free(
		 &modi_handle,
		 NULL );
	}
	return( -1 );
}

/* Tests the mount_fuse_set_stat_info and mount_fuse_filldir functions
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_mount_fuse_set_stat_info(
     void )
{
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( memory_set(
	     &stat_info,
	     0,
	     sizeof( mount_fuse_stat_t ) ) == NULL )
	{
		goto on_error;
	}
	/* Test regular cases: a directory
	 */
	result = mount_fuse_set_stat_info(
	          &stat_info,
	          1024,
	          0x41ed,
	          (int64_t) 1500000000123456789LL,
	          (int64_t) 1600000000000000000LL,
	          (int64_t) 1700000000000000000LL,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 1024 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_mode",
	 (int) stat_info.st_mode,
	 0x41ed );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 2 );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_atime",
	 (int64_t) stat_info.st_atime,
	 (int64_t) 1500000000 );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_ctime",
	 (int64_t) stat_info.st_ctime,
	 (int64_t) 1600000000 );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mtime",
	 (int64_t) stat_info.st_mtime,
	 (int64_t) 1700000000 );

#if defined( STAT_HAVE_NSEC )
	MODI_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_atime_nsec",
	 (int64_t) stat_info.st_atime_nsec,
	 (int64_t) 123456789 );

#endif /* defined( STAT_HAVE_NSEC ) */

	/* Test regular cases: a file
	 */
	result = mount_fuse_set_stat_info(
	          &stat_info,
	          512,
	          0x8124,
	          0,
	          0,
	          0,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 1 );

	/* Test error cases
	 */
	result = mount_fuse_set_stat_info(
	          NULL,
	          512,
	          0x8124,
	          0,
	          0,
	          0,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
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

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_fuse_filldir(
	          NULL,
	          NULL,
	          ".",
	          &stat_info,
	          NULL,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	modi_test_filler_attempts_before_fail = 0;

	result = mount_fuse_filldir(
	          NULL,
	          &modi_test_tools_mount_fuse_filler,
	          ".",
	          &stat_info,
	          NULL,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the mount_fuse file and directory functions
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_mount_fuse_functions(
     void )
{
	struct fuse_file_info file_info;
	mount_fuse_stat_t stat_info;
	uint8_t data[ 1024 ];
	char buffer[ 64 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	size_t byte_index                = 0;
	int result                       = 0;
	int test_number                  = 0;

	/* Initialize test
	 */
	for( byte_index = 0;
	     byte_index < 1024;
	     byte_index++ )
	{
		data[ byte_index ] = (uint8_t) ( ( byte_index * 3 + 5 ) & 0xff );
	}
	if( memory_set(
	     &file_info,
	     0,
	     sizeof( struct fuse_file_info ) ) == NULL )
	{
		goto on_error;
	}
	result = modi_test_tools_mount_fuse_open_mount_handle(
	          &file_io_handle,
	          data,
	          1024,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test mount_fuse_getattr
	 */
	result = modi_test_mount_fuse_getattr(
	          "/",
	          &stat_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 2 );

	result = modi_test_mount_fuse_getattr(
	          "/modi1",
	          &stat_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 1024 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 1 );

	result = modi_test_mount_fuse_getattr(
	          "/modi2",
	          &stat_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = modi_test_mount_fuse_getattr(
	          NULL,
	          &stat_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = modi_test_mount_fuse_getattr(
	          "/",
	          NULL );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_open
	 */
	result = mount_fuse_open(
	          NULL,
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/modi1",
	          NULL );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	file_info.flags = O_WRONLY;

	result = mount_fuse_open(
	          "/modi1",
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EACCES );

	MODI_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	file_info.flags = O_RDONLY;

	result = mount_fuse_open(
	          "invalid",
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_open(
	          "/modi1",
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_NOT_EQUAL_INT(
	 "file_info.fh",
	 ( file_info.fh != 0 ),
	 0 );

	result = mount_fuse_open(
	          "/modi1",
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_read
	 */
	result = mount_fuse_read(
	          "/modi1",
	          buffer,
	          64,
	          100,
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 64 );

	result = memory_compare(
	          buffer,
	          &( data[ 100 ] ),
	          64 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_read(
	          NULL,
	          buffer,
	          64,
	          0,
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/modi1",
	          buffer,
	          (size_t) INT_MAX + 1,
	          0,
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/modi1",
	          buffer,
	          64,
	          0,
	          NULL );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/modi1",
	          NULL,
	          64,
	          0,
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* Test mount_fuse_release
	 */
	result = mount_fuse_release(
	          NULL,
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/modi1",
	          NULL );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/modi1",
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	result = mount_fuse_read(
	          "/modi1",
	          buffer,
	          64,
	          0,
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_opendir
	 */
	result = mount_fuse_opendir(
	          NULL,
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          NULL );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "invalid",
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = modi_test_mount_fuse_readdir(
	          "/",
	          &modi_test_tools_mount_fuse_filler,
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_readdir
	 */
	modi_test_number_of_directory_entries = 0;

	result = modi_test_mount_fuse_readdir(
	          "/",
	          &modi_test_tools_mount_fuse_filler,
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "number_of_directory_entries",
	 modi_test_number_of_directory_entries,
	 3 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "name",
	 narrow_string_compare(
	  modi_test_directory_entry_names[ 0 ],
	  ".",
	  2 ),
	 0 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "name",
	 narrow_string_compare(
	  modi_test_directory_entry_names[ 1 ],
	  "..",
	  3 ),
	 0 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "name",
	 narrow_string_compare(
	  modi_test_directory_entry_names[ 2 ],
	  "modi1",
	  6 ),
	 0 );

	MODI_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 (uint64_t) modi_test_directory_entry_sizes[ 2 ],
	 (uint64_t) 1024 );

	result = modi_test_mount_fuse_readdir(
	          NULL,
	          &modi_test_tools_mount_fuse_filler,
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = modi_test_mount_fuse_readdir(
	          "/",
	          &modi_test_tools_mount_fuse_filler,
	          NULL );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_readdir with the filler function failing for every entry
	 */
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		modi_test_filler_attempts_before_fail = test_number;

		result = modi_test_mount_fuse_readdir(
		          "/",
		          &modi_test_tools_mount_fuse_filler,
		          &file_info );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
#if defined( HAVE_MODI_TEST_MEMORY )

	/* Test mount_fuse_readdir with malloc failing
	 */
	for( test_number = 0;
	     test_number < 100;
	     test_number++ )
	{
		/* The failing malloc function does not set errno like the system one does
		 */
		errno = ENOMEM;

		modi_test_malloc_attempts_before_fail = test_number;

		result = modi_test_mount_fuse_readdir(
		          "/",
		          &modi_test_tools_mount_fuse_filler,
		          &file_info );

		if( modi_test_malloc_attempts_before_fail != -1 )
		{
			modi_test_malloc_attempts_before_fail = -1;

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			break;
		}
		MODI_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
#endif /* defined( HAVE_MODI_TEST_MEMORY ) */

	/* Test mount_fuse_releasedir
	 */
	result = mount_fuse_releasedir(
	          NULL,
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          NULL );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	/* Test mount_fuse_readdir of the image, which has a parent and no sub entries
	 */
	result = mount_fuse_opendir(
	          "/modi1",
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	modi_test_number_of_directory_entries = 0;

	result = modi_test_mount_fuse_readdir(
	          "/modi1",
	          &modi_test_tools_mount_fuse_filler,
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "number_of_directory_entries",
	 modi_test_number_of_directory_entries,
	 2 );

	MODI_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 (uint64_t) modi_test_directory_entry_sizes[ 0 ],
	 (uint64_t) 1024 );

	for( test_number = 0;
	     test_number < 2;
	     test_number++ )
	{
		modi_test_filler_attempts_before_fail = test_number;

		result = modi_test_mount_fuse_readdir(
		          "/modi1",
		          &modi_test_tools_mount_fuse_filler,
		          &file_info );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
	result = mount_fuse_releasedir(
	          "/modi1",
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test mount_fuse_destroy without a mount handle
	 */
	result = mount_handle_close(
	          modimount_mount_handle,
	          &error );

	MODI_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = mount_handle_free(
	          &modimount_mount_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	mount_fuse_destroy(
	 NULL );

	MODI_TEST_ASSERT_IS_NULL(
	 "modimount_mount_handle",
	 modimount_mount_handle );

	/* Test error cases: missing mount handle
	 */
	result = modi_test_mount_fuse_getattr(
	          "/",
	          &stat_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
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
	if( modimount_mount_handle != NULL )
	{
		mount_handle_free(
		 &modimount_mount_handle,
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

#if defined( HAVE_MODI_TEST_MEMORY ) && defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H )

/* Tests the mount_fuse functions with failing functions and unsupported values
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_mount_fuse_function_failures(
     void )
{
	struct fuse_file_info file_info;
	struct fuse_file_info root_file_info;
	mount_fuse_stat_t stat_info;
	uint8_t data[ 1024 ];

	/* The functions that fail during a call. With optimization the compiler can
	 * remove the check of the return value of the memcpy and memset functions,
	 * therefore these are only used without optimization
	 */
	int *attempts_before_fail[ 4 ] = {
		&modi_test_malloc_attempts_before_fail,
		&modi_test_pthread_rwlock_rdlock_attempts_before_fail,
		&modi_test_memset_attempts_before_fail,
		&modi_test_memcpy_attempts_before_fail };

#if defined( __OPTIMIZE__ )
	int number_of_functions          = 2;
#else
	int number_of_functions          = 4;
#endif

	libbfio_handle_t *file_io_handle = NULL;
	libcdata_array_t *handles_array  = NULL;
	libcerror_error_t *error         = NULL;
	size64_t media_size              = 0;
	int call_index                   = 0;
	int has_failed                   = 0;
	int hook_index                   = 0;
	int result                       = 0;
	int test_number                  = 0;

	/* Initialize test
	 */
	if( ( memory_set(
	       data,
	       0,
	       1024 ) == NULL )
	 || ( memory_set(
	       &file_info,
	       0,
	       sizeof( struct fuse_file_info ) ) == NULL )
	 || ( memory_set(
	       &root_file_info,
	       0,
	       sizeof( struct fuse_file_info ) ) == NULL ) )
	{
		goto on_error;
	}
	result = modi_test_tools_mount_fuse_open_mount_handle(
	          &file_io_handle,
	          data,
	          1024,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_fuse_opendir(
	          "/modi1",
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/",
	          &root_file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test getattr of the image, readdir of the image and readdir of the root with
	 * every call of the functions failing
	 */
	for( call_index = 0;
	     call_index < 3;
	     call_index++ )
	{
		for( hook_index = 0;
		     hook_index < number_of_functions;
		     hook_index++ )
		{
			for( test_number = 0;
			     test_number < 100;
			     test_number++ )
			{
				/* The failing malloc function does not set errno like the system one does
				 */
				errno = ENOMEM;

				*( attempts_before_fail[ hook_index ] ) = test_number;

				if( call_index == 0 )
				{
					result = modi_test_mount_fuse_getattr(
					          "/modi1",
					          &stat_info );
				}
				else if( call_index == 1 )
				{
					result = modi_test_mount_fuse_readdir(
					          "/modi1",
					          &modi_test_tools_mount_fuse_filler,
					          &file_info );
				}
				else
				{
					result = modi_test_mount_fuse_readdir(
					          "/",
					          &modi_test_tools_mount_fuse_filler,
					          &root_file_info );
				}
				has_failed = (int) ( *( attempts_before_fail[ hook_index ] ) == -1 );

				*( attempts_before_fail[ hook_index ] ) = -1;

				if( has_failed == 0 )
				{
					MODI_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 0 );

					break;
				}
				MODI_TEST_ASSERT_NOT_EQUAL_INT(
				 "result",
				 result,
				 0 );
			}
		}
	}
	/* Test readdir of the root with a missing handles array
	 */
	handles_array = modimount_mount_handle->file_system->handles_array;

	modimount_mount_handle->file_system->handles_array = NULL;

	result = modi_test_mount_fuse_readdir(
	          "/",
	          &modi_test_tools_mount_fuse_filler,
	          &root_file_info );

	modimount_mount_handle->file_system->handles_array = handles_array;

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_releasedir(
	          "/",
	          &root_file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test a media size that cannot be stored in the stat info
	 */
	result = libmodi_handle_get_media_size(
	          (libmodi_handle_t *) modi_test_handle,
	          &media_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	( (libmodi_internal_handle_t *) modi_test_handle )->io_handle->media_size = (size64_t) UINT64_MAX;

	result = modi_test_mount_fuse_getattr(
	          "/modi1",
	          &stat_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = modi_test_mount_fuse_readdir(
	          "/modi1",
	          &modi_test_tools_mount_fuse_filler,
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	( (libmodi_internal_handle_t *) modi_test_handle )->io_handle->media_size = media_size;

	result = mount_fuse_releasedir(
	          "/modi1",
	          &file_info );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test mount_fuse_destroy with a mount handle that fails to close, which is then
	 * not freed
	 */
	modi_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	mount_fuse_destroy(
	 NULL );

	modi_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "modimount_mount_handle",
	 modimount_mount_handle );

	result = mount_handle_free(
	          &modimount_mount_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	for( hook_index = 0;
	     hook_index < 4;
	     hook_index++ )
	{
		*( attempts_before_fail[ hook_index ] ) = -1;
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( modimount_mount_handle != NULL )
	{
		mount_handle_free(
		 &modimount_mount_handle,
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

#endif /* defined( HAVE_MODI_TEST_MEMORY ) && defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) */

#endif /* ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) ) && !defined( __APPLE__ ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc MODI_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] MODI_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc MODI_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] MODI_TEST_ATTRIBUTE_UNUSED )
#endif
{
	MODI_TEST_UNREFERENCED_PARAMETER( argc )
	MODI_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( MODI_TEST_TOOLS_MOUNT_FUSE )

	MODI_TEST_RUN(
	 "mount_fuse_set_stat_info",
	 modi_test_tools_mount_fuse_set_stat_info );

	MODI_TEST_RUN(
	 "mount_fuse_functions",
	 modi_test_tools_mount_fuse_functions );

#if defined( HAVE_MODI_TEST_MEMORY ) && defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H )

	MODI_TEST_RUN(
	 "mount_fuse_function_failures",
	 modi_test_tools_mount_fuse_function_failures );

#endif

#endif /* defined( MODI_TEST_TOOLS_MOUNT_FUSE ) */

	return( EXIT_SUCCESS );

#if defined( MODI_TEST_TOOLS_MOUNT_FUSE )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( MODI_TEST_TOOLS_MOUNT_FUSE ) */
}

