/*
 * Tools info_handle type test program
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

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "modi_test_function_hooks.h"
#include "modi_test_libcerror.h"
#include "modi_test_libmodi.h"
#include "modi_test_macros.h"
#include "modi_test_memory.h"
#include "modi_test_unused.h"

#include "../libmodi/libmodi_handle.h"
#include "../moditools/info_handle.h"

#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )

static const int modi_test_info_handle_image_types[ 6 ] = {
	LIBMODI_IMAGE_TYPE_RAW,
	LIBMODI_IMAGE_TYPE_SPARSE_BUNDLE,
	LIBMODI_IMAGE_TYPE_SPARSE_IMAGE,
	LIBMODI_IMAGE_TYPE_UDIF_COMPRESSED,
	LIBMODI_IMAGE_TYPE_UDIF_UNCOMPRESSED,
	LIBMODI_IMAGE_TYPE_UNKNOWN
};

#endif /* defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT ) */

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_MODI_TEST_MEMORY )
	int number_of_malloc_fail_tests = 4;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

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
		/* Test info_handle_initialize with malloc failing
		 */
		modi_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( modi_test_malloc_attempts_before_fail != -1 )
		{
			modi_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
		/* Test info_handle_initialize with memset failing
		 */
		modi_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( modi_test_memset_attempts_before_fail != -1 )
		{
			modi_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
int modi_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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

/* Tests the info_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_info_handle_signal_abort(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	libmodi_handle_t *input    = NULL;
	FILE *log_stream           = NULL;
	int result                 = 0;

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_signal_abort(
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

	/* Test error cases: missing input
	 */
	log_stream = file_stream_open(
	              _SYSTEM_STRING( "modi_test_tools_info_handle.log" ),
	              FILE_STREAM_OPEN_WRITE );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "log_stream",
	 log_stream );

	input                      = info_handle->input;
	info_handle->input         = NULL;
	info_handle->notify_stream = log_stream;

	result = info_handle_image_fprint(
	          info_handle,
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

	info_handle->input         = input;
	info_handle->notify_stream = stdout;
	input                      = NULL;

	result = file_stream_close(
	          log_stream );

	log_stream = NULL;

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Clean up
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( input != NULL )
	{
		info_handle->input = input;
	}
	if( log_stream != NULL )
	{
		file_stream_close(
		 log_stream );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_open_input, info_handle_close, and info_handle_image_fprint functions
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_info_handle_open_close_fprint(
     void )
{
	uint8_t raw_image_data[ 512 ];

#if defined( HAVE_UNISTD_H ) && !defined( __MINGW32__ ) && !defined( _WIN32 )
	char temp_filename[ 64 ];
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	wchar_t wide_filename[ 64 ];
	size_t char_index                       = 0;
#endif
	int file_created                        = 0;
#endif
	FILE *file_stream                       = NULL;
	FILE *log_stream                        = NULL;
	info_handle_t *info_handle              = NULL;
	libcerror_error_t *error                = NULL;
	libmodi_handle_t *saved_input           = NULL;
	void *memset_result                     = NULL;
	int result                              = 0;

#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )
	libmodi_internal_handle_t *internal     = NULL;
	int saved_image_type                    = 0;
	int type_index                          = 0;
#endif

	/* Initialize test
	 */
	memset_result = memory_set(
	                 raw_image_data,
	                 0x5a,
	                 512 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	log_stream = file_stream_open(
	              _SYSTEM_STRING( "modi_test_tools_info_handle.log" ),
	              FILE_STREAM_OPEN_WRITE );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "log_stream",
	 log_stream );

	info_handle->notify_stream = log_stream;

	/* Test error cases
	 */
	result = info_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "non_existing.dmg" ),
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

	result = info_handle_open_input(
	          info_handle,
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

	result = info_handle_close(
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

	/* Test close with missing input
	 */
	saved_input        = info_handle->input;
	info_handle->input = NULL;

	result = info_handle_close(
	          info_handle,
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

	/* Test image_fprint with missing input
	 */
	result = info_handle_image_fprint(
	          info_handle,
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

	info_handle->input = saved_input;
	saved_input        = NULL;

	/* Test close on unopened handle
	 */
	result = info_handle_close(
	          info_handle,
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

	result = info_handle_image_fprint(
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

#if defined( HAVE_UNISTD_H ) && !defined( __MINGW32__ ) && !defined( _WIN32 )
	/* Create a temporary raw disk image file and test open, image_fprint, and close
	 */
	narrow_string_snprintf(
	 temp_filename,
	 sizeof( temp_filename ),
	 "tmp_modi_info_handle_%d.raw",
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

	result = info_handle_open_input(
	          info_handle,
	          wide_filename,
	          &error );
#else
	result = info_handle_open_input(
	          info_handle,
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

	result = info_handle_image_fprint(
	          info_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )
	internal         = (libmodi_internal_handle_t *) info_handle->input;
	saved_image_type = internal->io_handle->image_type;

	for( type_index = 0;
	     type_index < 6;
	     type_index++ )
	{
		internal->io_handle->image_type = modi_test_info_handle_image_types[ type_index ];

		result = info_handle_image_fprint(
		          info_handle,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	internal->io_handle->image_type = saved_image_type;
#endif /* defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT ) */

	result = info_handle_close(
	          info_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	unlink(
	 temp_filename );

	file_created = 0;
#endif /* defined( HAVE_UNISTD_H ) && !defined( __MINGW32__ ) && !defined( _WIN32 ) */

	/* Clean up
	 */
	result = file_stream_close(
	          log_stream );

	log_stream = NULL;

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	info_handle->notify_stream = stdout;

	result = info_handle_free(
	          &info_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( saved_input != NULL )
	{
		info_handle->input = saved_input;
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
#if defined( HAVE_UNISTD_H ) && !defined( __MINGW32__ ) && !defined( _WIN32 )
	if( file_created != 0 )
	{
		unlink(
		 temp_filename );
	}
#endif
	if( log_stream != NULL )
	{
		file_stream_close(
		 log_stream );
	}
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

/* Tests the info_handle functions with failing functions and unexpected internal values
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_info_handle_unexpected_values(
     void )
{
#if defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_LOCALE_H )
	char buffer[ 1024 ];
#endif

	FILE *log_stream               = NULL;
	info_handle_t *info_handle     = NULL;
	libcerror_error_t *error       = NULL;
#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )
	libmodi_io_handle_t *io_handle = NULL;
#endif
#if defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_LOCALE_H )
	size_t read_count              = 0;
#endif
	int result                     = 0;

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )
	/* Test error cases: missing IO handle
	 */
	io_handle = ( (libmodi_internal_handle_t *) info_handle->input )->io_handle;

	( (libmodi_internal_handle_t *) info_handle->input )->io_handle = NULL;

	result = info_handle_signal_abort(
	          info_handle,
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

	( (libmodi_internal_handle_t *) info_handle->input )->io_handle = io_handle;
	io_handle                                                       = NULL;

#endif /* defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT ) */

	/* The image information is printed to a file
	 */
	log_stream = file_stream_open(
	              _SYSTEM_STRING( "modi_test_tools_info_handle.log" ),
	              FILE_STREAM_OPEN_WRITE );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "log_stream",
	 log_stream );

	info_handle->notify_stream = log_stream;

#if defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H )
	modi_test_pthread_rwlock_rdlock_attempts_before_fail = 0;

	result = info_handle_image_fprint(
	          info_handle,
	          &error );

	if( modi_test_pthread_rwlock_rdlock_attempts_before_fail != -1 )
	{
		modi_test_pthread_rwlock_rdlock_attempts_before_fail = -1;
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

#if defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_LOCALE_H )
	/* The media size is printed without human readable size if that cannot be created.
	 * The file IO handle is not used to retrieve the media size
	 */
	( (libmodi_internal_handle_t *) info_handle->input )->io_handle->media_size = 1536;
	( (libmodi_internal_handle_t *) info_handle->input )->file_io_handle        = (libbfio_handle_t *) 0x12345678UL;

	modi_test_localeconv_attempts_before_fail = 0;

	result = info_handle_image_fprint(
	          info_handle,
	          &error );

	modi_test_localeconv_attempts_before_fail = -1;

	( (libmodi_internal_handle_t *) info_handle->input )->file_io_handle = NULL;

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_LOCALE_H ) */

	info_handle->notify_stream = stdout;

	result = file_stream_close(
	          log_stream );

	log_stream = NULL;

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_LOCALE_H )
	log_stream = file_stream_open(
	              "modi_test_tools_info_handle.log",
	              FILE_STREAM_OPEN_READ );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "log_stream",
	 log_stream );

	read_count = file_stream_read(
	              log_stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	buffer[ read_count ] = 0;

	file_stream_close(
	 log_stream );

	log_stream = NULL;

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "buffer",
	 narrow_string_search_string(
	  buffer,
	  "\t1536 bytes\n",
	  read_count ) );

#endif /* defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_LOCALE_H ) */

#if defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H )
	modi_test_pthread_rwlock_destroy_attempts_before_fail = 0;

	result = info_handle_free(
	          &info_handle,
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
	result = info_handle_free(
	          &info_handle,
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
#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )
	if( io_handle != NULL )
	{
		( (libmodi_internal_handle_t *) info_handle->input )->io_handle = io_handle;
	}
#endif
	if( log_stream != NULL )
	{
		info_handle->notify_stream = stdout;

		file_stream_close(
		 log_stream );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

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
	 "info_handle_initialize",
	 modi_test_tools_info_handle_initialize );

	MODI_TEST_RUN(
	 "info_handle_free",
	 modi_test_tools_info_handle_free );

	MODI_TEST_RUN(
	 "info_handle_signal_abort",
	 modi_test_tools_info_handle_signal_abort );

	MODI_TEST_RUN(
	 "info_handle_open_close_fprint",
	 modi_test_tools_info_handle_open_close_fprint );

	MODI_TEST_RUN(
	 "info_handle_unexpected_values",
	 modi_test_tools_info_handle_unexpected_values );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
