/*
 * Tools mount_handle type test program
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

#if defined( HAVE_SYS_STAT_H )
#include <sys/stat.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_SYS_STAT_H )
#include <sys/stat.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "modi_test_function_hooks.h"
#include "modi_test_functions.h"
#include "modi_test_libcerror.h"
#include "modi_test_macros.h"
#include "modi_test_memory.h"
#include "modi_test_unused.h"

#include "../moditools/mount_file_entry.h"
#include "../moditools/mount_handle.h"

/* Tests the mount_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_mount_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	mount_handle_t *mount_handle    = NULL;
	int result                      = 0;

#if defined( HAVE_MODI_TEST_MEMORY )
	int number_of_malloc_fail_tests = 4;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "mount_handle",
	 mount_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "mount_handle",
	 mount_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = mount_handle_initialize(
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

	mount_handle = (mount_handle_t *) 0x12345678UL;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	mount_handle = NULL;

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_MODI_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		modi_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( modi_test_malloc_attempts_before_fail != -1 )
		{
			modi_test_malloc_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
				 NULL );
			}
		}
		else
		{
			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			MODI_TEST_ASSERT_IS_NULL(
			 "mount_handle",
			 mount_handle );

			MODI_TEST_ASSERT_IS_NOT_NULL(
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
		modi_test_memset_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( modi_test_memset_attempts_before_fail != -1 )
		{
			modi_test_memset_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
				 NULL );
			}
		}
		else
		{
			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			MODI_TEST_ASSERT_IS_NULL(
			 "mount_handle",
			 mount_handle );

			MODI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_MODI_TEST_MEMORY ) */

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

/* Tests the mount_handle_free function
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_mount_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = mount_handle_free(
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

/* Tests mount_handle signal_abort, set_path_prefix, open, close, and get_file_entry_by_path
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_mount_handle_functions(
     void )
{
	uint8_t raw_image_data[ 512 ];

#if defined( HAVE_UNISTD_H ) && !defined( __MINGW32__ ) && !defined( _WIN32 )
	char temp_filename[ 64 ];
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	wchar_t wide_filename[ 64 ];
	size_t char_index              = 0;
#endif
	FILE *file_stream              = NULL;
	int file_created               = 0;
#endif
	libcerror_error_t *error       = NULL;
	mount_file_entry_t *file_entry = NULL;
	mount_handle_t *mount_handle   = NULL;
	void *memset_result            = NULL;
	int result                     = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 raw_image_data,
	                 0x33,
	                 512 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "mount_handle",
	 mount_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test mount_handle_signal_abort
	 */
	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_signal_abort(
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

	/* Test mount_handle_set_path_prefix
	 */
	result = mount_handle_set_path_prefix(
	          NULL,
	          _SYSTEM_STRING( "/modi" ),
	          6,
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

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          NULL,
	          6,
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

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          _SYSTEM_STRING( "/modi" ),
	          6,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test mount_handle_open error cases
	 */
	result = mount_handle_open(
	          NULL,
	          _SYSTEM_STRING( "non_existing.raw" ),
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

	result = mount_handle_open(
	          mount_handle,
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

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "non_existing_modi_mount_test.raw" ),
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

	/* Test mount_handle_close error case
	 */
	result = mount_handle_close(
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

	/* Test mount_handle_get_file_entry_by_path error cases
	 */
	result = mount_handle_get_file_entry_by_path(
	          NULL,
	          _SYSTEM_STRING( "/" ),
	          &file_entry,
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

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          NULL,
	          &file_entry,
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

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "" ),
	          &file_entry,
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

#if defined( HAVE_UNISTD_H ) && !defined( __MINGW32__ ) && !defined( _WIN32 )
	/* Create a temporary raw disk image file and test open, get_file_entry_by_path, and close
	 */
	narrow_string_snprintf(
	 temp_filename,
	 sizeof( temp_filename ),
	 "tmp_modi_mount_handle_%d.raw",
	 (int) getpid() );

	file_stream = file_stream_open(
	               temp_filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	file_created = 1;

	file_stream_write(
	 file_stream,
	 raw_image_data,
	 512 );

	file_stream_close(
	 file_stream );

	file_stream = NULL;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	for( char_index = 0;
	     temp_filename[ char_index ] != 0;
	     char_index++ )
	{
		wide_filename[ char_index ] = (wchar_t) temp_filename[ char_index ];
	}
	wide_filename[ char_index ] = 0;

	result = mount_handle_open(
	          mount_handle,
	          wide_filename,
	          &error );
#else
	result = mount_handle_open(
	          mount_handle,
	          temp_filename,
	          &error );
#endif
	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test root path "/"
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/" ),
	          &file_entry,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test child path "/modi1"
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/modi1" ),
	          &file_entry,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test non-existent path "/other" returns 0
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/other" ),
	          &file_entry,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test out-of-bounds path "/modi9" returns -1
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/modi9" ),
	          &file_entry,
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

	/* Test trailing slash path "/modi1/"
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          _SYSTEM_STRING( "/modi1/" ),
	          &file_entry,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test mount_handle_close
	 */
	result = mount_handle_close(
	          mount_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	unlink(
	 temp_filename );

	file_created = 0;
#endif /* defined( HAVE_UNISTD_H ) && !defined( __MINGW32__ ) && !defined( _WIN32 ) */

	/* Clean up
	 */
	result = mount_handle_free(
	          &mount_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "mount_handle",
	 mount_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
#if defined( HAVE_UNISTD_H ) && !defined( __MINGW32__ ) && !defined( _WIN32 )
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( file_created != 0 )
	{
		unlink(
		 temp_filename );
	}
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
	return( 0 );
}

#if defined( HAVE_MODI_TEST_MEMORY ) && defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI )

/* Opens, browses and closes a mount handle
 * Returns 1 if successful or -1 on error
 */
int modi_test_tools_mount_handle_open_browse_close(
     mount_handle_t *mount_handle,
     const system_character_t *filename,
     libcerror_error_t **error )
{
	mount_file_entry_t *file_entry     = NULL;
	mount_file_entry_t *sub_file_entry = NULL;
	size64_t file_entry_size           = 0;
	int number_of_sub_file_entries     = 0;

	if( mount_handle_set_path_prefix(
	     mount_handle,
	     _SYSTEM_STRING( "/modi" ),
	     6,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( mount_handle_open(
	     mount_handle,
	     filename,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( mount_handle_get_file_entry_by_path(
	     mount_handle,
	     _SYSTEM_STRING( "/" ),
	     &file_entry,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( ( mount_file_entry_get_number_of_sub_file_entries(
	       file_entry,
	       &number_of_sub_file_entries,
	       error ) != 1 )
	 || ( number_of_sub_file_entries != 1 ) )
	{
		goto on_error;
	}
	if( mount_file_entry_get_sub_file_entry_by_index(
	     file_entry,
	     0,
	     &sub_file_entry,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( ( mount_file_entry_get_size(
	       sub_file_entry,
	       &file_entry_size,
	       error ) != 1 )
	 || ( file_entry_size != 1024 ) )
	{
		goto on_error;
	}
	if( mount_file_entry_free(
	     &sub_file_entry,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( mount_file_entry_free(
	     &file_entry,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( mount_handle_signal_abort(
	     mount_handle,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( mount_handle_close(
	     mount_handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	return( 1 );

on_error:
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
	mount_handle_close(
	 mount_handle,
	 NULL );

	return( -1 );
}

/* Tests the mount_handle functions with failing memory and read/write lock functions
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_mount_handle_function_failures(
     void )
{
	uint8_t data[ 1024 ];

	int *attempts_before_fail[ 4 ] = {
		&modi_test_malloc_attempts_before_fail,
		&modi_test_realloc_attempts_before_fail,
		&modi_test_pthread_rwlock_rdlock_attempts_before_fail,
		&modi_test_pthread_rwlock_destroy_attempts_before_fail };

	const char *filename            = "modi_test_tools_mount_handle.raw";
	libcdata_array_t *handles_array = NULL;
	libcerror_error_t *error        = NULL;
	mount_handle_t *mount_handle    = NULL;
	int hook_index                  = 0;
	int has_failed                  = 0;
	int result                      = 0;
	int test_number                 = 0;

	/* Initialize test
	 */
	if( memory_set(
	     data,
	     0,
	     1024 ) == NULL )
	{
		goto on_error;
	}
	result = modi_test_write_file(
	          filename,
	          data,
	          1024 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( hook_index = 0;
	     hook_index < 4;
	     hook_index++ )
	{
		for( test_number = 0;
		     test_number < 2000;
		     test_number++ )
		{
			result = mount_handle_initialize(
			          &mount_handle,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			*( attempts_before_fail[ hook_index ] ) = test_number;

			result = modi_test_tools_mount_handle_open_browse_close(
			          mount_handle,
			          filename,
			          &error );

			has_failed = (int) ( *( attempts_before_fail[ hook_index ] ) == -1 );

			*( attempts_before_fail[ hook_index ] ) = -1;

			if( has_failed == 0 )
			{
				MODI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
			if( result != 1 )
			{
				MODI_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
			result = mount_handle_free(
			          &mount_handle,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			if( has_failed == 0 )
			{
				break;
			}
		}
	}
	/* Test error cases: the handle cannot be appended to the file system
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	handles_array                            = mount_handle->file_system->handles_array;
	mount_handle->file_system->handles_array = NULL;

	result = mount_handle_open(
	          mount_handle,
	          filename,
	          &error );

	mount_handle->file_system->handles_array = handles_array;

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 filename );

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
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	remove(
	 filename );

	return( 0 );
}

#endif /* defined( HAVE_MODI_TEST_MEMORY ) && defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) */

/* Tests the mount_handle functions with failing functions and unexpected internal values
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_mount_handle_unexpected_values(
     void )
{
	libcdata_array_t *handles_array = NULL;
	libcerror_error_t *error        = NULL;
	mount_handle_t *mount_handle    = NULL;
	int result                      = 0;

	/* Initialize test
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	/* Test error cases: missing handles array
	 */
	handles_array                            = mount_handle->file_system->handles_array;
	mount_handle->file_system->handles_array = NULL;

	result = mount_handle_close(
	          mount_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	mount_handle->file_system->handles_array = handles_array;
	handles_array                            = NULL;

#if defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H )
	modi_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	if( modi_test_pthread_rwlock_destroy_attempts_before_fail != -1 )
	{
		modi_test_pthread_rwlock_destroy_attempts_before_fail = -1;
	}
	else
	{
		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 (int) result,
		 -1 );

		MODI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
#endif /* defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) */

	/* Clean up
	 */
	result = mount_handle_free(
	          &mount_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handles_array != NULL )
	{
		mount_handle->file_system->handles_array = handles_array;
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_UNISTD_H ) && defined( HAVE_SYS_STAT_H ) && !defined( WINAPI )

/* Tests mount_handle_open with a sparse bundle of which a band data file is too large
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_mount_handle_open_oversized_band(
     void )
{
	const char *info_plist =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
		"<plist version=\"1.0\"><dict>"
		"<key>CFBundleInfoDictionaryVersion</key><string>6.0</string>"
		"<key>band-size</key><integer>16</integer>"
		"<key>diskimage-bundle-type</key><string>com.apple.diskimage.sparsebundle</string>"
		"<key>size</key><integer>16</integer>"
		"</dict></plist>\n";

	char temp_directory[ 32 ] = "tmp_modi_oversized_XXXXXX";
	char band_path[ 64 ];
	char bands_path[ 64 ];
	char plist_path[ 64 ];

	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int result                   = 0;

	if( mkdtemp(
	     temp_directory ) == NULL )
	{
		return( 0 );
	}
	narrow_string_snprintf(
	 bands_path,
	 sizeof( bands_path ),
	 "%s/bands",
	 temp_directory );
	narrow_string_snprintf(
	 band_path,
	 sizeof( band_path ),
	 "%s/bands/0",
	 temp_directory );
	narrow_string_snprintf(
	 plist_path,
	 sizeof( plist_path ),
	 "%s/Info.plist",
	 temp_directory );

	result = mkdir(
	          bands_path,
	          0700 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = modi_test_write_file(
	          plist_path,
	          (uint8_t *) info_plist,
	          narrow_string_length(
	           info_plist ) );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The band data file contains 32 bytes while the band size is 16
	 */
	result = modi_test_write_file(
	          band_path,
	          (uint8_t *) info_plist,
	          32 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          mount_handle,
	          temp_directory,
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

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	unlink(
	 band_path );
	unlink(
	 plist_path );
	rmdir(
	 bands_path );
	rmdir(
	 temp_directory );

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
	unlink(
	 band_path );
	unlink(
	 plist_path );
	rmdir(
	 bands_path );
	rmdir(
	 temp_directory );

	return( 0 );
}

#endif /* defined( HAVE_UNISTD_H ) && defined( HAVE_SYS_STAT_H ) && !defined( WINAPI ) */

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

	MODI_TEST_RUN(
	 "mount_handle_initialize",
	 modi_test_tools_mount_handle_initialize );

	MODI_TEST_RUN(
	 "mount_handle_free",
	 modi_test_tools_mount_handle_free );

	MODI_TEST_RUN(
	 "mount_handle_functions",
	 modi_test_tools_mount_handle_functions );

#if defined( HAVE_MODI_TEST_MEMORY ) && defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI )

	MODI_TEST_RUN(
	 "mount_handle_function_failures",
	 modi_test_tools_mount_handle_function_failures );

#endif

	MODI_TEST_RUN(
	 "mount_handle_unexpected_values",
	 modi_test_tools_mount_handle_unexpected_values );

#if defined( HAVE_UNISTD_H ) && defined( HAVE_SYS_STAT_H ) && !defined( WINAPI )

	MODI_TEST_RUN(
	 "mount_handle_open_oversized_band",
	 modi_test_tools_mount_handle_open_oversized_band );

#endif

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
