/*
 * Library handle type test program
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

#if defined( HAVE_SYS_STAT_H )
#include <sys/stat.h>
#endif

#if defined( HAVE_SYS_TIME_H )
#include <sys/time.h>
#endif

#include <time.h>

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "modi_test_function_hooks.h"
#include "modi_test_functions.h"
#include "modi_test_getopt.h"
#include "modi_test_libbfio.h"
#include "modi_test_libcdirectory.h"
#include "modi_test_libcerror.h"
#include "modi_test_libcpath.h"
#include "modi_test_libmodi.h"
#include "modi_test_macros.h"
#include "modi_test_memory.h"
#include "modi_test_unused.h"

#include "../libmodi/libmodi_handle.h"

#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )
#include "../libmodi/libmodi_libfcache.h"
#endif

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make modi_test_handle generate verbose output
#define MODI_TEST_HANDLE_VERBOSE
 */

#define MODI_TEST_HANDLE_READ_BUFFER_SIZE	4096

#if !defined( LIBMODI_HAVE_BFIO )

LIBMODI_EXTERN \
int libmodi_handle_open_file_io_handle(
     libmodi_handle_t *handle,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libmodi_error_t **error );

LIBMODI_EXTERN \
int libmodi_handle_open_band_data_files_file_io_pool(
     libmodi_handle_t *handle,
     libbfio_pool_t *file_io_pool,
     libmodi_error_t **error );

#endif /* !defined( LIBMODI_HAVE_BFIO ) */

/* Creates and opens a source handle
 * Returns 1 if successful or -1 on error
 */
int modi_test_handle_open_source(
     libmodi_handle_t **handle,
     const system_character_t *source,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "modi_test_handle_open_source";
	size_t string_length  = 0;
	int result            = 0;

	if( handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid handle.",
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
	if( libmodi_handle_initialize(
	     handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize handle.",
		 function );

		goto on_error;
	}
	result = libmodi_handle_open_file_io_handle(
	          *handle,
	          file_io_handle,
	          LIBMODI_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open handle.",
		 function );

		goto on_error;
	}
	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libmodi_handle_set_band_data_files_path_wide(
	          *handle,
	          source,
	          string_length,
	          error );
#else
	result = libmodi_handle_set_band_data_files_path(
	          *handle,
	          source,
	          string_length,
	          error );
#endif
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set band data files path.",
		 function );

		goto on_error;
	}
	if( libmodi_handle_open_band_data_files(
	     *handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open band data files.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *handle != NULL )
	{
		libmodi_handle_free(
		 handle,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source handle
 * Returns 1 if successful or -1 on error
 */
int modi_test_handle_close_source(
     libmodi_handle_t **handle,
     libcerror_error_t **error )
{
	static char *function = "modi_test_handle_close_source";
	int result            = 0;

	if( handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid handle.",
		 function );

		return( -1 );
	}
	if( libmodi_handle_close(
	     *handle,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close handle.",
		 function );

		result = -1;
	}
	if( libmodi_handle_free(
	     handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free handle.",
		 function );

		result = -1;
	}
	return( result );
}

#if defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBINTL_H )

/* Tests the libmodi_handle_initialize function with the initialization of the
 * internationalization failing. This must be the first handle that is created
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_initialize_i18n_failure(
     void )
{
	libcerror_error_t *error = NULL;
	libmodi_handle_t *handle = NULL;
	int result               = 0;

	modi_test_bindtextdomain_attempts_before_fail = 0;

	result = libmodi_handle_initialize(
	          &handle,
	          &error );

	if( modi_test_bindtextdomain_attempts_before_fail != -1 )
	{
		modi_test_bindtextdomain_attempts_before_fail = -1;

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libmodi_handle_free(
		          &handle,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	else
	{
		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MODI_TEST_ASSERT_IS_NULL(
		 "handle",
		 handle );

		MODI_TEST_ASSERT_IS_NOT_NULL(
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
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBINTL_H ) */

/* Tests the libmodi_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libmodi_handle_t *handle        = NULL;
	int result                      = 0;

#if defined( HAVE_MODI_TEST_MEMORY )
	int number_of_malloc_fail_tests = 4;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libmodi_handle_initialize(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_free(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libmodi_handle_initialize(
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

	handle = (libmodi_handle_t *) 0x12345678UL;

	result = libmodi_handle_initialize(
	          &handle,
	          &error );

	handle = NULL;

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
		/* Test libmodi_handle_initialize with malloc failing
		 */
		modi_test_malloc_attempts_before_fail = test_number;

		result = libmodi_handle_initialize(
		          &handle,
		          &error );

		if( modi_test_malloc_attempts_before_fail != -1 )
		{
			modi_test_malloc_attempts_before_fail = -1;

			if( handle != NULL )
			{
				libmodi_handle_free(
				 &handle,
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
			 "handle",
			 handle );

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
		/* Test libmodi_handle_initialize with memset failing
		 */
		modi_test_memset_attempts_before_fail = test_number;

		result = libmodi_handle_initialize(
		          &handle,
		          &error );

		if( modi_test_memset_attempts_before_fail != -1 )
		{
			modi_test_memset_attempts_before_fail = -1;

			if( handle != NULL )
			{
				libmodi_handle_free(
				 &handle,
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
			 "handle",
			 handle );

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
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmodi_handle_free function
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libmodi_handle_free(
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

/* Tests the libmodi_handle_open function
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error        = NULL;
	libmodi_handle_t *handle        = NULL;
	int result                      = 0;

#if defined( HAVE_MODI_TEST_MEMORY )
	int number_of_malloc_fail_tests = 4;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Initialize test
	 */
	result = modi_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_initialize(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libmodi_handle_open(
	          handle,
	          narrow_source,
	          LIBMODI_OPEN_READ,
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
	result = libmodi_handle_open(
	          NULL,
	          narrow_source,
	          LIBMODI_OPEN_READ,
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

	result = libmodi_handle_open(
	          handle,
	          NULL,
	          LIBMODI_OPEN_READ,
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

	result = libmodi_handle_open(
	          handle,
	          narrow_source,
	          -1,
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

	/* Test open when already opened
	 */
	result = libmodi_handle_open(
	          handle,
	          narrow_source,
	          LIBMODI_OPEN_READ,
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

#if defined( HAVE_MODI_TEST_MEMORY )

	/* Test open with malloc failing
	 * Note that the handle needs to be closed first to allow opening again
	 */
	result = libmodi_handle_close(
	          handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libmodi_handle_open with malloc failing
		 */
		modi_test_malloc_attempts_before_fail = test_number;

		result = libmodi_handle_open(
		          handle,
		          narrow_source,
		          LIBMODI_OPEN_READ,
		          &error );

		if( modi_test_malloc_attempts_before_fail != -1 )
		{
			modi_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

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
		/* Test libmodi_handle_open with memset failing
		 */
		modi_test_memset_attempts_before_fail = test_number;

		result = libmodi_handle_open(
		          handle,
		          narrow_source,
		          LIBMODI_OPEN_READ,
		          &error );

		if( modi_test_memset_attempts_before_fail != -1 )
		{
			modi_test_memset_attempts_before_fail = -1;
		}
		else
		{
			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			MODI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_MODI_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libmodi_handle_free(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libmodi_handle_open_wide function
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	libmodi_handle_t *handle = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = modi_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_initialize(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libmodi_handle_open_wide(
	          handle,
	          wide_source,
	          LIBMODI_OPEN_READ,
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
	result = libmodi_handle_open_wide(
	          NULL,
	          wide_source,
	          LIBMODI_OPEN_READ,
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

	result = libmodi_handle_open_wide(
	          handle,
	          NULL,
	          LIBMODI_OPEN_READ,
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

	result = libmodi_handle_open_wide(
	          handle,
	          wide_source,
	          -1,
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

	/* Test open when already opened
	 */
	result = libmodi_handle_open_wide(
	          handle,
	          wide_source,
	          LIBMODI_OPEN_READ,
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

	/* Clean up
	 */
	result = libmodi_handle_free(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libmodi_handle_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_open_file_io_handle(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle     = NULL;
	libcdirectory_directory_t *directory = NULL;
	libcerror_error_t *error             = NULL;
	libmodi_handle_t *handle             = NULL;
	system_character_t *info_plist_path  = NULL;
	size_t info_plist_path_size          = 0;
	size_t string_length                 = 0;
	int is_directory                     = 0;
	int result                           = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

        MODI_TEST_ASSERT_IS_NOT_NULL(
         "file_io_handle",
         file_io_handle );

        MODI_TEST_ASSERT_IS_NULL(
         "error",
         error );

	result = libcdirectory_directory_initialize(
	          &directory,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

        MODI_TEST_ASSERT_IS_NOT_NULL(
         "directory",
         directory );

        MODI_TEST_ASSERT_IS_NULL(
         "error",
         error );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	is_directory = libcdirectory_directory_open_wide(
	                directory,
	                source,
	                NULL );
#else
	is_directory = libcdirectory_directory_open(
	                directory,
	                source,
	                NULL );
#endif

	result = libcdirectory_directory_free(
	          &directory,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
         "directory",
         directory );

        MODI_TEST_ASSERT_IS_NULL(
         "error",
         error );

	string_length = system_string_length(
	                 source );

	if( is_directory == 1 )
	{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libcpath_path_join_wide(
		          &info_plist_path,
		          &info_plist_path_size,
		          source,
		          string_length,
		          L"Info.plist",
		          10,
		          &error );
#else
		result = libcpath_path_join(
		          &info_plist_path,
		          &info_plist_path_size,
		          source,
		          string_length,
		          "Info.plist",
		          10,
		          &error );
#endif

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        MODI_TEST_ASSERT_IS_NOT_NULL(
	         "info_plist_path",
	         info_plist_path );

	        MODI_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          info_plist_path,
		          info_plist_path_size - 1,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          info_plist_path,
		          info_plist_path_size - 1,
		          &error );
#endif
	}
	else
	{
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
	}
	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

        MODI_TEST_ASSERT_IS_NULL(
         "error",
         error );

	if( info_plist_path != NULL )
	{
		memory_free(
		 info_plist_path );

		info_plist_path = NULL;
	}
	result = libmodi_handle_initialize(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libmodi_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBMODI_OPEN_READ,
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
	result = libmodi_handle_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBMODI_OPEN_READ,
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

	result = libmodi_handle_open_file_io_handle(
	          handle,
	          NULL,
	          LIBMODI_OPEN_READ,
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

	result = libmodi_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          -1,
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

	/* Test open when already opened
	 */
	result = libmodi_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBMODI_OPEN_READ,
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

	/* Clean up
	 */
	result = libmodi_handle_free(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
         "file_io_handle",
         file_io_handle );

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
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( info_plist_path != NULL )
	{
		memory_free(
		 info_plist_path );
	}
	if( directory != NULL )
	{
		libcdirectory_directory_free(
		 &directory,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmodi_handle_close function
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_close(
     void )
{
	libcerror_error_t *error = NULL;
	libmodi_handle_t *handle = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libmodi_handle_close(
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

	/* Test close with a handle that has not been opened
	 */
	result = libmodi_handle_initialize(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_close(
	          handle,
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

	result = libmodi_handle_free(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	return( 0 );
}

/* Tests the libmodi_handle_open and libmodi_handle_close functions
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error = NULL;
	libmodi_handle_t *handle = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libmodi_handle_initialize(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libmodi_handle_open_wide(
	          handle,
	          source,
	          LIBMODI_OPEN_READ,
	          &error );
#else
	result = libmodi_handle_open(
	          handle,
	          source,
	          LIBMODI_OPEN_READ,
	          &error );
#endif

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_close(
	          handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libmodi_handle_open_wide(
	          handle,
	          source,
	          LIBMODI_OPEN_READ,
	          &error );
#else
	result = libmodi_handle_open(
	          handle,
	          source,
	          LIBMODI_OPEN_READ,
	          &error );
#endif

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_close(
	          handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libmodi_handle_free(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmodi_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_signal_abort(
     libmodi_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmodi_handle_signal_abort(
	          handle,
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
	result = libmodi_handle_signal_abort(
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

/* Tests the libmodi_handle_read_buffer function
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_read_buffer(
     libmodi_handle_t *handle )
{
	uint8_t buffer[ MODI_TEST_HANDLE_READ_BUFFER_SIZE ];

	libcerror_error_t *error      = NULL;
	time_t timestamp              = 0;
	size64_t media_size           = 0;
	size64_t remaining_media_size = 0;
	size_t read_size              = 0;
	ssize_t read_count            = 0;
	off64_t media_offset          = 0;
	off64_t offset                = 0;
	int number_of_tests           = 1024;
	int random_number             = 0;
	int result                    = 0;
	int test_number               = 0;

	/* Determine size
	 */
	result = libmodi_handle_get_media_size(
	          handle,
	          &media_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libmodi_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_size = MODI_TEST_HANDLE_READ_BUFFER_SIZE;

	if( media_size < MODI_TEST_HANDLE_READ_BUFFER_SIZE )
	{
		read_size = (size_t) media_size;
	}
	read_count = libmodi_handle_read_buffer(
	              handle,
	              buffer,
	              MODI_TEST_HANDLE_READ_BUFFER_SIZE,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( media_size > 8 )
	{
		/* Set offset to media_size - 8
		 */
		offset = libmodi_handle_seek_offset(
		          handle,
		          -8,
		          SEEK_END,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 (int64_t) media_size - 8 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer on media_size boundary
		 */
		read_count = libmodi_handle_read_buffer(
		              handle,
		              buffer,
		              MODI_TEST_HANDLE_READ_BUFFER_SIZE,
		              &error );

		MODI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond media_size boundary
		 */
		read_count = libmodi_handle_read_buffer(
		              handle,
		              buffer,
		              MODI_TEST_HANDLE_READ_BUFFER_SIZE,
		              &error );

		MODI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Stress test read buffer
	 */
	timestamp = time(
	             NULL );

	srand(
	 (unsigned int) timestamp );

	offset = libmodi_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remaining_media_size = media_size;

	for( test_number = 0;
	     test_number < number_of_tests;
	     test_number++ )
	{
		random_number = rand();

		MODI_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		read_size = (size_t) random_number % MODI_TEST_HANDLE_READ_BUFFER_SIZE;

#if defined( MODI_TEST_HANDLE_VERBOSE )
		fprintf(
		 stdout,
		 "libmodi_handle_read_buffer: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 media_offset,
		 media_offset,
		 read_size );
#endif
		read_count = libmodi_handle_read_buffer(
		              handle,
		              buffer,
		              read_size,
		              &error );

		if( read_size > remaining_media_size )
		{
			read_size = (size_t) remaining_media_size;
		}
		MODI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		media_offset += read_count;

		result = libmodi_handle_get_offset(
		          handle,
		          &offset,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 media_offset );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		remaining_media_size -= read_count;

		if( remaining_media_size == 0 )
		{
			offset = libmodi_handle_seek_offset(
			          handle,
			          0,
			          SEEK_SET,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT64(
			 "offset",
			 offset,
			 (int64_t) 0 );

			MODI_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			media_offset = 0;

			remaining_media_size = media_size;
		}
	}
	/* Test error cases
	 */
	read_count = libmodi_handle_read_buffer(
	              NULL,
	              buffer,
	              MODI_TEST_HANDLE_READ_BUFFER_SIZE,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libmodi_handle_read_buffer(
	              handle,
	              NULL,
	              MODI_TEST_HANDLE_READ_BUFFER_SIZE,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libmodi_handle_read_buffer(
	              handle,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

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

/* Tests the libmodi_handle_read_buffer_at_offset function
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_read_buffer_at_offset(
     libmodi_handle_t *handle )
{
	uint8_t buffer[ MODI_TEST_HANDLE_READ_BUFFER_SIZE ];

	libcerror_error_t *error      = NULL;
	time_t timestamp              = 0;
	size64_t media_size           = 0;
	size64_t remaining_media_size = 0;
	size_t read_size              = 0;
	ssize_t read_count            = 0;
	off64_t media_offset          = 0;
	off64_t offset                = 0;
	int number_of_tests           = 1024;
	int random_number             = 0;
	int result                    = 0;
	int test_number               = 0;

	/* Determine size
	 */
	result = libmodi_handle_get_media_size(
	          handle,
	          &media_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_size = MODI_TEST_HANDLE_READ_BUFFER_SIZE;

	if( media_size < MODI_TEST_HANDLE_READ_BUFFER_SIZE )
	{
		read_size = (size_t) media_size;
	}
	read_count = libmodi_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              MODI_TEST_HANDLE_READ_BUFFER_SIZE,
	              0,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( media_size > 8 )
	{
		/* Read buffer on media_size boundary
		 */
		read_count = libmodi_handle_read_buffer_at_offset(
		              handle,
		              buffer,
		              MODI_TEST_HANDLE_READ_BUFFER_SIZE,
		              media_size - 8,
		              &error );

		MODI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond media_size boundary
		 */
		read_count = libmodi_handle_read_buffer_at_offset(
		              handle,
		              buffer,
		              MODI_TEST_HANDLE_READ_BUFFER_SIZE,
		              media_size + 8,
		              &error );

		MODI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		MODI_TEST_ASSERT_IS_NULL(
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

		MODI_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		if( media_size > 0 )
		{
			media_offset = (off64_t) random_number % media_size;
		}
		read_size = (size_t) random_number % MODI_TEST_HANDLE_READ_BUFFER_SIZE;

#if defined( MODI_TEST_HANDLE_VERBOSE )
		fprintf(
		 stdout,
		 "libmodi_handle_read_buffer_at_offset: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 media_offset,
		 media_offset,
		 read_size );
#endif
		read_count = libmodi_handle_read_buffer_at_offset(
		              handle,
		              buffer,
		              read_size,
		              media_offset,
		              &error );

		remaining_media_size = media_size - media_offset;

		if( read_size > remaining_media_size )
		{
			read_size = (size_t) remaining_media_size;
		}
		MODI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		media_offset += read_count;

		result = libmodi_handle_get_offset(
		          handle,
		          &offset,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 media_offset );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	read_count = libmodi_handle_read_buffer_at_offset(
	              NULL,
	              buffer,
	              MODI_TEST_HANDLE_READ_BUFFER_SIZE,
	              0,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libmodi_handle_read_buffer_at_offset(
	              handle,
	              NULL,
	              MODI_TEST_HANDLE_READ_BUFFER_SIZE,
	              0,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libmodi_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              0,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libmodi_handle_read_buffer_at_offset(
	              handle,
	              buffer,
	              MODI_TEST_HANDLE_READ_BUFFER_SIZE,
	              -1,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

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

/* Tests the libmodi_handle_seek_offset function
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_seek_offset(
     libmodi_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	off64_t offset           = 0;

	/* Test regular cases
	 */
	offset = libmodi_handle_seek_offset(
	          handle,
	          0,
	          SEEK_END,
	          &error );

	MODI_TEST_ASSERT_NOT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	size = (size64_t) offset;

	offset = libmodi_handle_seek_offset(
	          handle,
	          1024,
	          SEEK_SET,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 1024 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libmodi_handle_seek_offset(
	          handle,
	          -512,
	          SEEK_CUR,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 512 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libmodi_handle_seek_offset(
	          handle,
	          (off64_t) ( size + 512 ),
	          SEEK_SET,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) ( size + 512 ) );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libmodi_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libmodi_handle_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libmodi_handle_seek_offset(
	          handle,
	          -1,
	          SEEK_SET,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libmodi_handle_seek_offset(
	          handle,
	          -1,
	          SEEK_CUR,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	offset = libmodi_handle_seek_offset(
	          handle,
	          (off64_t) ( -1 * ( size + 1 ) ),
	          SEEK_END,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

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

/* Tests the libmodi_handle_get_offset function
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_get_offset(
     libmodi_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	off64_t offset           = 0;
	int offset_is_set        = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmodi_handle_get_offset(
	          handle,
	          &offset,
	          &error );

	MODI_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset_is_set = result;

	/* Test error cases
	 */
	result = libmodi_handle_get_offset(
	          NULL,
	          &offset,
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

	if( offset_is_set != 0 )
	{
		result = libmodi_handle_get_offset(
		          handle,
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

/* Tests the libmodi_handle_get_media_size function
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_get_media_size(
     libmodi_handle_t *handle )
{
	libcerror_error_t *error = NULL;
	size64_t media_size      = 0;
	int media_size_is_set    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libmodi_handle_get_media_size(
	          handle,
	          &media_size,
	          &error );

	MODI_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	media_size_is_set = result;

	/* Test error cases
	 */
	result = libmodi_handle_get_media_size(
	          NULL,
	          &media_size,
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

	if( media_size_is_set != 0 )
	{
		result = libmodi_handle_get_media_size(
		          handle,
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

/* Helper to base64-encode binary data into an output buffer
 * Returns the encoded length
 */
size_t modi_test_handle_base64_encode(
        const uint8_t *input,
        size_t input_size,
        char *output )
{
	const char *base64_table = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
	size_t in_index          = 0;
	size_t out_index         = 0;
	uint32_t octet_a         = 0;
	uint32_t octet_b         = 0;
	uint32_t octet_c         = 0;
	uint32_t triple          = 0;

	while( in_index < input_size )
	{
		octet_a = input[ in_index++ ];

		if( in_index < input_size )
		{
			octet_b = input[ in_index++ ];
		}
		else
		{
			octet_b = 0;
		}
		if( in_index < input_size )
		{
			octet_c = input[ in_index++ ];
		}
		else
		{
			octet_c = 0;
		}
		triple = ( octet_a << 16 ) | ( octet_b << 8 ) | octet_c;

		output[ out_index++ ] = base64_table[ ( triple >> 18 ) & 0x3f ];
		output[ out_index++ ] = base64_table[ ( triple >> 12 ) & 0x3f ];
		output[ out_index++ ] = base64_table[ ( triple >> 6 ) & 0x3f ];
		output[ out_index++ ] = base64_table[ triple & 0x3f ];
	}
	if( ( input_size % 3 ) == 1 )
	{
		output[ out_index - 2 ] = '=';
		output[ out_index - 1 ] = '=';
	}
	else if( ( input_size % 3 ) == 2 )
	{
		output[ out_index - 1 ] = '=';
	}
	output[ out_index ] = 0;

	return( out_index );
}

/* Tests libmodi_handle with a synthetic raw image (in-memory and on-disk)
 * including seek offset overflow checks
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_synthetic_raw(
     void )
{
	uint8_t image_data[ 4096 ];
	uint8_t read_buffer[ 1024 ];

#if defined( HAVE_UNISTD_H )
	char temp_file[ 128 ];
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	wchar_t wide_file[ 128 ];
#endif

	FILE *file_stream                = NULL;
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	size_t char_index                = 0;
#endif
#endif
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libmodi_handle_t *handle         = NULL;
	size64_t media_size              = 0;
	off64_t offset                   = 0;
	ssize_t read_count               = 0;
	size_t byte_index                = 0;
	int image_type                   = 0;
	int result                       = 0;

	for( byte_index = 0;
	     byte_index < 4096;
	     byte_index++ )
	{
		image_data[ byte_index ] = (uint8_t) ( ( byte_index * 13 + 7 ) & 0xff );
	}
	result = libmodi_handle_initialize(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases on unopened handle
	 */
	result = libmodi_handle_get_image_type(
	          handle,
	          &image_type,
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

	result = libmodi_handle_get_image_type(
	          NULL,
	          &image_type,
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

	result = libmodi_handle_get_media_size(
	          handle,
	          &media_size,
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

	result = libmodi_handle_get_offset(
	          handle,
	          &offset,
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

	offset = libmodi_handle_seek_offset(
	          handle,
	          0,
	          SEEK_SET,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libmodi_handle_read_buffer(
	              handle,
	              read_buffer,
	              16,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libmodi_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              16,
	              0,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmodi_handle_set_maximum_number_of_open_handles(
	          NULL,
	          4,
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

	result = libmodi_handle_set_maximum_number_of_open_handles(
	          handle,
	          8,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_open_band_data_files(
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

	result = libmodi_handle_open_band_data_files_file_io_pool(
	          NULL,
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

	/* Open raw image via file_io_handle
	 */
	result = modi_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          4096,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test access_flags == 0, nonexistent file open, and un-opened band open error cases
	 */
	result = libmodi_handle_open(
	          handle,
	          "nonexistent_modi_test_file.dmg",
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

	result = libmodi_handle_open(
	          handle,
	          "nonexistent_modi_test_file.dmg",
	          LIBMODI_OPEN_READ,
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

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libmodi_handle_open_wide(
	          handle,
	          L"nonexistent_modi_test_file.dmg",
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

	result = libmodi_handle_open_wide(
	          handle,
	          L"nonexistent_modi_test_file.dmg",
	          LIBMODI_OPEN_READ,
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
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	result = libmodi_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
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

	result = libmodi_handle_open_band_data_files(
	          handle,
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

	result = libmodi_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBMODI_OPEN_READ,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_get_image_type(
	          handle,
	          &image_type,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "image_type",
	 image_type,
	 LIBMODI_IMAGE_TYPE_RAW );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_get_image_type(
	          handle,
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

	result = libmodi_handle_get_media_size(
	          handle,
	          &media_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT64(
	 "media_size",
	 media_size,
	 (uint64_t) 4096 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Calling open_band_data_files on non-sparse-bundle succeeds as a no-op
	 */
	result = libmodi_handle_open_band_data_files(
	          handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test reading and seeking
	 */
	read_count = libmodi_handle_read_buffer(
	              handle,
	              read_buffer,
	              1024,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 1024 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          read_buffer,
	          image_data,
	          1024 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	read_count = libmodi_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              512,
	              1536,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 512 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          read_buffer,
	          &( image_data[ 1536 ] ),
	          512 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libmodi_handle_get_offset(
	          handle,
	          &offset,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 2048 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test SEEK_CUR and SEEK_END signed integer overflow protection
	 */
	offset = libmodi_handle_seek_offset(
	          handle,
	          (off64_t) INT64_MAX,
	          SEEK_SET,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) INT64_MAX );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libmodi_handle_seek_offset(
	          handle,
	          512,
	          SEEK_CUR,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libmodi_handle_seek_offset(
	          handle,
	          (off64_t) INT64_MAX,
	          SEEK_END,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test normal SEEK_END and SEEK_CUR
	 */
	offset = libmodi_handle_seek_offset(
	          handle,
	          -512,
	          SEEK_END,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 3584 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libmodi_handle_seek_offset(
	          handle,
	          -512,
	          SEEK_CUR,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 3072 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_signal_abort(
	          handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_close(
	          handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = modi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_UNISTD_H )
	/* Test opening on-disk raw file via narrow and wide open functions
	 */
	narrow_string_snprintf(
	 temp_file,
	 sizeof( temp_file ),
	 "tmp_modi_handle_raw_%d.dmg",
	 (int) getpid() );

	file_stream = file_stream_open(
	               temp_file,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream != NULL )
	{
		file_stream_write(
		 file_stream,
		 image_data,
		 4096 );

		file_stream_close(
		 file_stream );

		result = libmodi_handle_open(
		          handle,
		          temp_file,
		          LIBMODI_OPEN_READ,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libmodi_handle_close(
		          handle,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
		for( char_index = 0;
		     temp_file[ char_index ] != 0;
		     char_index++ )
		{
			wide_file[ char_index ] = (wchar_t) temp_file[ char_index ];
		}
		wide_file[ char_index ] = 0;

		result = libmodi_handle_open_wide(
		          handle,
		          wide_file,
		          LIBMODI_OPEN_READ,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libmodi_handle_close(
		          handle,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		unlink(
		 temp_file );
	}
#endif /* defined( HAVE_UNISTD_H ) */

	/* Clean up
	 */
	result = libmodi_handle_free(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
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

/* Tests libmodi_handle with a synthetic sparse image (.sparseimage)
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_synthetic_sparse_image(
     void )
{
	/* 4096-byte header + 1024-byte band 0 (band 1 is sparse)
	 */
	uint8_t image_data[ 5120 ];
	uint8_t read_buffer[ 2048 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libmodi_handle_t *handle         = NULL;
	void *memset_result              = NULL;
	size64_t media_size              = 0;
	ssize_t read_count               = 0;
	size_t byte_index                = 0;
	int image_type                   = 0;
	int result                       = 0;

	memset_result = memory_set(
	                 image_data,
	                 0,
	                 sizeof( image_data ) );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Signature 'sprs'
	 */
	image_data[ 0 ] = 's';
	image_data[ 1 ] = 'p';
	image_data[ 2 ] = 'r';
	image_data[ 3 ] = 's';

	/* sectors_per_band = 2 (1024 bytes per band) at offset 8
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( image_data[ 8 ] ),
	 2 );

	/* number_of_sectors = 4 (2048 bytes total, 2 bands) at offset 16
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( image_data[ 16 ] ),
	 4 );

	/* bands table starts at offset 64: entry 0 = 1 (band 0 is at physical slot 0)
	 * entry 1 = 0 (band 1 is sparse / unallocated)
	 */
	byte_stream_copy_from_uint32_big_endian(
	 &( image_data[ 64 ] ),
	 1 );

	for( byte_index = 0;
	     byte_index < 1024;
	     byte_index++ )
	{
		image_data[ 4096 + byte_index ] = (uint8_t) ( ( byte_index + 0x21 ) & 0xff );
	}
	result = libmodi_handle_initialize(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = modi_test_open_file_io_handle(
	          &file_io_handle,
	          image_data,
	          sizeof( image_data ),
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBMODI_OPEN_READ,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_get_image_type(
	          handle,
	          &image_type,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "image_type",
	 image_type,
	 LIBMODI_IMAGE_TYPE_SPARSE_IMAGE );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_get_media_size(
	          handle,
	          &media_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT64(
	 "media_size",
	 media_size,
	 (uint64_t) 2048 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libmodi_handle_read_buffer(
	              handle,
	              read_buffer,
	              2048,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 2048 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          read_buffer,
	          &( image_data[ 4096 ] ),
	          1024 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 1024 ]",
	 read_buffer[ 1024 ],
	 0 );

	MODI_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 2047 ]",
	 read_buffer[ 2047 ],
	 0 );

	/* Clean up
	 */
	result = libmodi_handle_close(
	          handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = modi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_free(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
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

/* Tests libmodi_handle with a synthetic sparse bundle (.sparsebundle)
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_synthetic_sparse_bundle(
     void )
{
	uint8_t band0_data[ 1024 ];
	uint8_t band2_data[ 512 ];
	uint8_t oversized_band[ 2048 ];
	uint8_t read_buffer[ 2560 ];

#if defined( HAVE_UNISTD_H ) && defined( HAVE_SYS_STAT_H ) && !defined( __MINGW32__ ) && !defined( _WIN32 )
	char temp_dir[ 64 ]               = "tmp_modi_bundle_XXXXXX";
	char bands_dir[ 128 ];
	char plist_path[ 128 ];
	char band0_path[ 128 ];
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	wchar_t wide_dir[ 64 ];
#endif

	FILE *file_stream                 = NULL;
	size_t string_length              = 0;
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	size_t char_index                 = 0;
#endif
#endif
	const char *info_plist =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
		"<plist version=\"1.0\"><dict>"
		"<key>CFBundleInfoDictionaryVersion</key><string>6.0</string>"
		"<key>band-size</key><integer>1024</integer>"
		"<key>diskimage-bundle-type</key><string>com.apple.diskimage.sparsebundle</string>"
		"<key>size</key><integer>2560</integer>"
		"</dict></plist>\n";

	libbfio_handle_t *plist_io_handle = NULL;
	libbfio_handle_t *band_io_handle  = NULL;
	libbfio_pool_t *band_io_pool      = NULL;
	libbfio_pool_t *bad_pool          = NULL;
	libcerror_error_t *error          = NULL;
	libmodi_handle_t *handle          = NULL;
	void *memset_result               = NULL;
	size64_t media_size               = 0;
	ssize_t read_count                = 0;
	size_t byte_index                 = 0;
	size_t plist_length               = 0;
	int image_type                    = 0;
	int result                        = 0;

	plist_length = narrow_string_length(
	                info_plist );

	for( byte_index = 0;
	     byte_index < 1024;
	     byte_index++ )
	{
		band0_data[ byte_index ] = (uint8_t) ( ( byte_index + 0x10 ) & 0xff );
	}
	for( byte_index = 0;
	     byte_index < 512;
	     byte_index++ )
	{
		band2_data[ byte_index ] = (uint8_t) ( ( byte_index + 0x80 ) & 0xff );
	}
	memset_result = memory_set(
	                 oversized_band,
	                 0x55,
	                 sizeof( oversized_band ) );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libmodi_handle_initialize(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = modi_test_open_file_io_handle(
	          &plist_io_handle,
	          (uint8_t *) info_plist,
	          plist_length,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "plist_io_handle",
	 plist_io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_open_file_io_handle(
	          handle,
	          plist_io_handle,
	          LIBMODI_OPEN_READ,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_get_image_type(
	          handle,
	          &image_type,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "image_type",
	 image_type,
	 LIBMODI_IMAGE_TYPE_SPARSE_BUNDLE );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_get_media_size(
	          handle,
	          &media_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT64(
	 "media_size",
	 media_size,
	 (uint64_t) 2560 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reading before opening band data files must fail
	 */
	read_count = libmodi_handle_read_buffer(
	              handle,
	              read_buffer,
	              16,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libmodi_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              16,
	              0,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open_band_data_files_file_io_pool with mismatched handle count
	 */
	result = libbfio_pool_initialize(
	          &bad_pool,
	          1,
	          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "bad_pool",
	 bad_pool );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_open_band_data_files_file_io_pool(
	          handle,
	          bad_pool,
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

	result = libbfio_pool_free(
	          &bad_pool,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "bad_pool",
	 bad_pool );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open_band_data_files_file_io_pool with oversized band file
	 */
	result = libbfio_pool_initialize(
	          &bad_pool,
	          3,
	          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "bad_pool",
	 bad_pool );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = modi_test_open_file_io_handle(
	          &band_io_handle,
	          oversized_band,
	          sizeof( oversized_band ),
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "band_io_handle",
	 band_io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_pool_set_handle(
	          bad_pool,
	          0,
	          band_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	band_io_handle = NULL;

	result = libmodi_handle_open_band_data_files_file_io_pool(
	          handle,
	          bad_pool,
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

	result = libbfio_pool_free(
	          &bad_pool,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "bad_pool",
	 bad_pool );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Build valid 3-band pool: band 0 (1024 bytes), band 1 (NULL = sparse), band 2 (512 bytes)
	 */
	result = libbfio_pool_initialize(
	          &band_io_pool,
	          3,
	          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "band_io_pool",
	 band_io_pool );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = modi_test_open_file_io_handle(
	          &band_io_handle,
	          band0_data,
	          sizeof( band0_data ),
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "band_io_handle",
	 band_io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_pool_set_handle(
	          band_io_pool,
	          0,
	          band_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	band_io_handle = NULL;

	result = modi_test_open_file_io_handle(
	          &band_io_handle,
	          band2_data,
	          sizeof( band2_data ),
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "band_io_handle",
	 band_io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_pool_set_handle(
	          band_io_pool,
	          2,
	          band_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	band_io_handle = NULL;

	result = libmodi_handle_open_band_data_files_file_io_pool(
	          handle,
	          band_io_pool,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test set_maximum_number_of_open_handles while band pool is open
	 */
	result = libmodi_handle_set_maximum_number_of_open_handles(
	          handle,
	          -2,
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

	result = libmodi_handle_set_maximum_number_of_open_handles(
	          handle,
	          4,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Read entire 2560-byte sparse bundle
	 */
	read_count = libmodi_handle_read_buffer(
	              handle,
	              read_buffer,
	              2560,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 2560 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          read_buffer,
	          band0_data,
	          1024 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 1024 ]",
	 read_buffer[ 1024 ],
	 0 );

	MODI_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 2047 ]",
	 read_buffer[ 2047 ],
	 0 );

	result = memory_compare(
	          &( read_buffer[ 2048 ] ),
	          band2_data,
	          512 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test read_buffer_at_offset on sparse bundle
	 */
	read_count = libmodi_handle_read_buffer_at_offset(
	              handle,
	              read_buffer,
	              512,
	              2048,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 512 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          read_buffer,
	          band2_data,
	          512 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libmodi_handle_close(
	          handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_pool_free(
	          &band_io_pool,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "band_io_pool",
	 band_io_pool );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = modi_test_close_file_io_handle(
	          &plist_io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "plist_io_handle",
	 plist_io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_UNISTD_H ) && defined( HAVE_SYS_STAT_H ) && !defined( __MINGW32__ ) && !defined( _WIN32 )
	/* Test on-disk sparsebundle directory with narrow and wide APIs
	 */
	if( mkdtemp(
	     temp_dir ) != NULL )
	{
		narrow_string_snprintf(
		 bands_dir,
		 sizeof( bands_dir ),
		 "%s/bands",
		 temp_dir );

		narrow_string_snprintf(
		 plist_path,
		 sizeof( plist_path ),
		 "%s/Info.plist",
		 temp_dir );

		narrow_string_snprintf(
		 band0_path,
		 sizeof( band0_path ),
		 "%s/bands/0",
		 temp_dir );

		if( mkdir(
		     bands_dir,
		     0700 ) == 0 )
		{
			file_stream = file_stream_open(
			               plist_path,
			               FILE_STREAM_BINARY_OPEN_WRITE );

			if( file_stream != NULL )
			{
				file_stream_write(
				 file_stream,
				 info_plist,
				 plist_length );

				file_stream_close(
				 file_stream );
			}
			file_stream = file_stream_open(
			               band0_path,
			               FILE_STREAM_BINARY_OPEN_WRITE );

			if( file_stream != NULL )
			{
				file_stream_write(
				 file_stream,
				 band0_data,
				 1024 );

				file_stream_close(
				 file_stream );
			}
			/* Test libmodi_handle_open + open_band_data_files (narrow)
			 */
			result = libmodi_handle_open(
			          handle,
			          temp_dir,
			          LIBMODI_OPEN_READ,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			MODI_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libmodi_handle_open_band_data_files(
			          handle,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			MODI_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			/* Test open_band_data_files when the band data file IO pool already exists
			 */
			result = libmodi_handle_open_band_data_files(
			          handle,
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

			read_count = libmodi_handle_read_buffer(
			              handle,
			              read_buffer,
			              1024,
			              &error );

			MODI_TEST_ASSERT_EQUAL_SSIZE(
			 "read_count",
			 read_count,
			 (ssize_t) 1024 );

			MODI_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = memory_compare(
			          read_buffer,
			          band0_data,
			          1024 );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			/* Test set_band_data_files_path (narrow) error and regular cases
			 */
			string_length = narrow_string_length(
			                 temp_dir );

			result = libmodi_handle_set_band_data_files_path(
			          NULL,
			          temp_dir,
			          string_length,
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

			result = libmodi_handle_set_band_data_files_path(
			          handle,
			          NULL,
			          10,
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

			result = libmodi_handle_set_band_data_files_path(
			          handle,
			          temp_dir,
			          (size_t) SSIZE_MAX,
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

			result = libmodi_handle_set_band_data_files_path(
			          handle,
			          temp_dir,
			          string_length,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			MODI_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libmodi_handle_close(
			          handle,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			MODI_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
			for( char_index = 0;
			     temp_dir[ char_index ] != 0;
			     char_index++ )
			{
				wide_dir[ char_index ] = (wchar_t) temp_dir[ char_index ];
			}
			wide_dir[ char_index ] = 0;

			result = libmodi_handle_open_wide(
			          handle,
			          wide_dir,
			          LIBMODI_OPEN_READ,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			MODI_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libmodi_handle_set_band_data_files_path_wide(
			          NULL,
			          wide_dir,
			          char_index,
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

			result = libmodi_handle_set_band_data_files_path_wide(
			          handle,
			          NULL,
			          char_index,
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

			result = libmodi_handle_set_band_data_files_path_wide(
			          handle,
			          wide_dir,
			          (size_t) SSIZE_MAX,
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

			result = libmodi_handle_set_band_data_files_path_wide(
			          handle,
			          wide_dir,
			          char_index,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			MODI_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = libmodi_handle_open_band_data_files(
			          handle,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			MODI_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			read_count = libmodi_handle_read_buffer(
			              handle,
			              read_buffer,
			              1024,
			              &error );

			MODI_TEST_ASSERT_EQUAL_SSIZE(
			 "read_count",
			 read_count,
			 (ssize_t) 1024 );

			MODI_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			result = memory_compare(
			          read_buffer,
			          band0_data,
			          1024 );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			result = libmodi_handle_close(
			          handle,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			MODI_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

			unlink(
			 band0_path );

			unlink(
			 plist_path );

			rmdir(
			 bands_dir );
		}
		rmdir(
		 temp_dir );
	}
#endif /* defined( HAVE_UNISTD_H ) && defined( HAVE_SYS_STAT_H ) && !defined( __MINGW32__ ) && !defined( _WIN32 ) */

	/* Clean up
	 */
	result = libmodi_handle_free(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
		 NULL );
	}
	if( band_io_handle != NULL )
	{
		libbfio_handle_free(
		 &band_io_handle,
		 NULL );
	}
	if( band_io_pool != NULL )
	{
		libbfio_pool_free(
		 &band_io_pool,
		 NULL );
	}
	if( bad_pool != NULL )
	{
		libbfio_pool_free(
		 &bad_pool,
		 NULL );
	}
	if( plist_io_handle != NULL )
	{
		libbfio_handle_free(
		 &plist_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Helper to write a 40-byte UDIF block table entry
 */
void modi_test_handle_write_udif_entry(
      uint8_t *entry,
      uint32_t type,
      uint64_t start_sector,
      uint64_t number_of_sectors,
      uint64_t data_offset,
      uint64_t data_size )
{
	if( memory_set(
	     entry,
	     0,
	     40 ) == NULL )
	{
		return;
	}

	byte_stream_copy_from_uint32_big_endian(
	 &( entry[ 0 ] ),
	 type );
	byte_stream_copy_from_uint64_big_endian(
	 &( entry[ 8 ] ),
	 start_sector );
	byte_stream_copy_from_uint64_big_endian(
	 &( entry[ 16 ] ),
	 number_of_sectors );
	byte_stream_copy_from_uint64_big_endian(
	 &( entry[ 24 ] ),
	 data_offset );
	byte_stream_copy_from_uint64_big_endian(
	 &( entry[ 32 ] ),
	 data_size );
}

/* Helper to build a synthetic UDIF image buffer [data_fork][xml_plist][512-byte koly]
 * Returns total image size
 */
size_t modi_test_handle_build_udif_image(
        uint8_t *image_buffer,
        const uint8_t *data_fork,
        size_t data_fork_size,
        const uint8_t *mish_table,
        size_t mish_table_size )
{
	char base64_data[ 2048 ];
	char xml_plist[ 3072 ];

	uint8_t *koly         = NULL;
	size_t total_size     = 0;
	size_t xml_plist_size = 0;

	if( data_fork_size > 0 )
	{
		if( memory_copy(
		     image_buffer,
		     data_fork,
		     data_fork_size ) == NULL )
		{
			return( 0 );
		}
	}
	if( ( mish_table != NULL )
	 && ( mish_table_size > 0 ) )
	{
		modi_test_handle_base64_encode(
		 mish_table,
		 mish_table_size,
		 base64_data );

		narrow_string_snprintf(
		 xml_plist,
		 sizeof( xml_plist ),
		 "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
		 "<plist version=\"1.0\"><dict>"
		 "<key>resource-fork</key><dict>"
		 "<key>blkx</key><array><dict>"
		 "<key>Data</key><data>%s</data>"
		 "</dict></array></dict></dict></plist>\n",
		 base64_data );

		xml_plist_size = narrow_string_length(
		                  xml_plist );

		if( memory_copy(
		     &( image_buffer[ data_fork_size ] ),
		     xml_plist,
		     xml_plist_size ) == NULL )
		{
			return( 0 );
		}
	}
	koly = &( image_buffer[ data_fork_size + xml_plist_size ] );

	if( memory_set(
	     koly,
	     0,
	     512 ) == NULL )
	{
		return( 0 );
	}

	koly[ 0 ] = 'k';
	koly[ 1 ] = 'o';
	koly[ 2 ] = 'l';
	koly[ 3 ] = 'y';

	byte_stream_copy_from_uint32_big_endian(
	 &( koly[ 4 ] ),
	 4 );
	byte_stream_copy_from_uint32_big_endian(
	 &( koly[ 8 ] ),
	 512 );
	byte_stream_copy_from_uint64_big_endian(
	 &( koly[ 32 ] ),
	 (uint64_t) data_fork_size );

	if( xml_plist_size > 0 )
	{
		byte_stream_copy_from_uint64_big_endian(
		 &( koly[ 216 ] ),
		 (uint64_t) data_fork_size );
		byte_stream_copy_from_uint64_big_endian(
		 &( koly[ 224 ] ),
		 (uint64_t) xml_plist_size );
	}
	total_size = data_fork_size + xml_plist_size + 512;

	return( total_size );
}

/* Tests libmodi_handle with synthetic UDIF images (uncompressed, ADC, zlib, bzip2, LZFSE, and error cases)
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_synthetic_udif(
     void )
{
	/* BZIP2 compressed 512-byte EFI PART sector
	 */
	uint8_t bzip2_sector[ 122 ] = {
		0x42, 0x5a, 0x68, 0x31, 0x31, 0x41, 0x59, 0x26, 0x53, 0x59, 0xef, 0x2d, 0xfa, 0x16, 0x00, 0x00,
		0x21, 0xfe, 0x57, 0xf8, 0x00, 0x00, 0xc2, 0xda, 0x00, 0x00, 0x30, 0x23, 0x30, 0x54, 0x04, 0x49,
		0x89, 0x68, 0x40, 0x05, 0x00, 0x01, 0x01, 0x00, 0x40, 0x00, 0x09, 0xa0, 0x00, 0x54, 0x61, 0xa1,
		0xa3, 0x26, 0x20, 0xc2, 0x1a, 0x06, 0x20, 0xf2, 0x83, 0x45, 0x06, 0x80, 0x1a, 0x00, 0xd1, 0xa1,
		0x90, 0xc8, 0x20, 0xe4, 0x11, 0x4d, 0x1b, 0xf8, 0x40, 0x2d, 0x15, 0x01, 0x98, 0x51, 0x82, 0x01,
		0x06, 0x0b, 0x63, 0x21, 0xd1, 0xad, 0xa9, 0xf9, 0xeb, 0x4b, 0xb3, 0xc9, 0xac, 0xf1, 0xcc, 0x68,
		0xf3, 0x2f, 0x19, 0x0a, 0x3e, 0x96, 0x3e, 0x82, 0x0a, 0x03, 0xa8, 0x0a, 0x0b, 0x35, 0x44, 0xfc,
		0x5d, 0xc9, 0x14, 0xe1, 0x42, 0x43, 0xbc, 0xb7, 0xe8, 0x58 };

	/* zlib/DEFLATE compressed 512-byte buffer of 0x41 ('A')
	 */
	uint8_t zlib_sector[ 14 ] = {
		0x78, 0x9c, 0x73, 0x74, 0x1c, 0x05, 0x23, 0x19, 0x00, 0x00, 0x4a, 0x9e, 0x82, 0x01 };

	uint8_t dummy_lzma[ 16 ] = {
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

	uint32_t compressed_entry_types[ 4 ] = {
		0x80000004UL, 0x80000005UL, 0x80000006UL, 0x80000007UL };

	uint8_t expected_first_bytes[ 4 ] = {
		0x42, 0x41, 0x45, 0x43 };

	const uint8_t *compressed_data_entries[ 4 ];
	size_t compressed_data_sizes[ 4 ];
	uint8_t adc_sector[ 516 ];
	uint8_t lzfse_sector[ 524 ];
	uint8_t raw_sector[ 512 ];
	uint8_t mish_table[ 204 + 6 * 40 ];
	uint8_t image_buffer[ 8192 ];
	uint8_t read_buffer[ 2048 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libmodi_handle_t *handle         = NULL;
	void *memset_result              = NULL;
	size64_t media_size              = 0;
	uint64_t max_sectors             = 0;
	ssize_t read_count               = 0;
	size_t byte_index                = 0;
	size_t image_size                = 0;
	size_t table_size                = 0;
	int case_index                   = 0;
	int error_case                   = 0;
	int image_type                   = 0;
	int result                       = 0;

	/* Prepare 512-byte raw sector
	 */
	for( byte_index = 0;
	     byte_index < 512;
	     byte_index++ )
	{
		raw_sector[ byte_index ] = (uint8_t) ( ( byte_index * 3 + 5 ) & 0xff );
	}
	/* Prepare 512-byte ADC sector (4 x 128-byte literals: 0xff + 128 bytes of 0x42)
	 */
	for( byte_index = 0;
	     byte_index < 4;
	     byte_index++ )
	{
		adc_sector[ byte_index * 129 ] = 0xff;

		memset_result = memory_set(
		                 &( adc_sector[ byte_index * 129 + 1 ] ),
		                 0x42,
		                 128 );

		MODI_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );
	}
	/* Prepare 512-byte LZFSE uncompressed block ('bvx-' + 512 LE + 512 bytes of 0x43 + 'bvx$')
	 */
	lzfse_sector[ 0 ] = 'b';
	lzfse_sector[ 1 ] = 'v';
	lzfse_sector[ 2 ] = 'x';
	lzfse_sector[ 3 ] = '-';

	byte_stream_copy_from_uint32_little_endian(
	 &( lzfse_sector[ 4 ] ),
	 512 );

	memset_result = memory_set(
	                 &( lzfse_sector[ 8 ] ),
	                 0x43,
	                 512 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	lzfse_sector[ 520 ] = 'b';
	lzfse_sector[ 521 ] = 'v';
	lzfse_sector[ 522 ] = 'x';
	lzfse_sector[ 523 ] = '$';

	compressed_data_entries[ 0 ] = adc_sector;
	compressed_data_sizes[ 0 ]   = sizeof( adc_sector );
	compressed_data_entries[ 1 ] = zlib_sector;
	compressed_data_sizes[ 1 ]   = sizeof( zlib_sector );
	compressed_data_entries[ 2 ] = bzip2_sector;
	compressed_data_sizes[ 2 ]   = sizeof( bzip2_sector );
	compressed_data_entries[ 3 ] = lzfse_sector;
	compressed_data_sizes[ 3 ]   = sizeof( lzfse_sector );

	result = libmodi_handle_initialize(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Case 1: UDIF without XML plist (xml_plist_size == 0)
	 */
	image_size = modi_test_handle_build_udif_image(
	              image_buffer,
	              raw_sector,
	              512,
	              NULL,
	              0 );

	result = modi_test_open_file_io_handle(
	          &file_io_handle,
	          image_buffer,
	          image_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBMODI_OPEN_READ,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_get_image_type(
	          handle,
	          &image_type,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "image_type",
	 image_type,
	 LIBMODI_IMAGE_TYPE_UDIF_UNCOMPRESSED );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_get_media_size(
	          handle,
	          &media_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT64(
	 "media_size",
	 media_size,
	 (uint64_t) 512 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_close(
	          handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = modi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Case 2: UDIF with data_fork_size == UINT64_MAX must fail
	 */
	byte_stream_copy_from_uint64_big_endian(
	 &( image_buffer[ 512 + 32 ] ),
	 UINT64_MAX );

	result = modi_test_open_file_io_handle(
	          &file_io_handle,
	          image_buffer,
	          image_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBMODI_OPEN_READ,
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

	result = modi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Case 3: UDIF with XML plist: raw + sparse(0) + sparse(2) + comment + terminator
	 */
	memset_result = memory_set(
	                 mish_table,
	                 0,
	                 sizeof( mish_table ) );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	mish_table[ 0 ] = 'm';
	mish_table[ 1 ] = 'i';
	mish_table[ 2 ] = 's';
	mish_table[ 3 ] = 'h';

	byte_stream_copy_from_uint32_big_endian(
	 &( mish_table[ 4 ] ),
	 1 );
	byte_stream_copy_from_uint64_big_endian(
	 &( mish_table[ 16 ] ),
	 (uint64_t) 3 );
	byte_stream_copy_from_uint32_big_endian(
	 &( mish_table[ 200 ] ),
	 5 );

	modi_test_handle_write_udif_entry(
	 &( mish_table[ 204 + 0 * 40 ] ),
	 0x00000001UL,
	 0,
	 1,
	 0,
	 512 );

	modi_test_handle_write_udif_entry(
	 &( mish_table[ 204 + 1 * 40 ] ),
	 0x00000000UL,
	 1,
	 1,
	 0,
	 0 );

	modi_test_handle_write_udif_entry(
	 &( mish_table[ 204 + 2 * 40 ] ),
	 0x00000002UL,
	 2,
	 1,
	 0,
	 0 );

	modi_test_handle_write_udif_entry(
	 &( mish_table[ 204 + 3 * 40 ] ),
	 0x7ffffffeUL,
	 3,
	 0,
	 0,
	 0 );

	modi_test_handle_write_udif_entry(
	 &( mish_table[ 204 + 4 * 40 ] ),
	 0xffffffffUL,
	 3,
	 0,
	 0,
	 0 );

	image_size = modi_test_handle_build_udif_image(
	              image_buffer,
	              raw_sector,
	              512,
	              mish_table,
	              204 + 5 * 40 );

	result = modi_test_open_file_io_handle(
	          &file_io_handle,
	          image_buffer,
	          image_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBMODI_OPEN_READ,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_get_image_type(
	          handle,
	          &image_type,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "image_type",
	 image_type,
	 LIBMODI_IMAGE_TYPE_UDIF_UNCOMPRESSED );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_get_media_size(
	          handle,
	          &media_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_UINT64(
	 "media_size",
	 media_size,
	 (uint64_t) 1536 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libmodi_handle_read_buffer(
	              handle,
	              read_buffer,
	              1536,
	              &error );

	MODI_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 1536 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          read_buffer,
	          raw_sector,
	          512 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 512 ]",
	 read_buffer[ 512 ],
	 0 );

	MODI_TEST_ASSERT_EQUAL_UINT8(
	 "read_buffer[ 1535 ]",
	 read_buffer[ 1535 ],
	 0 );

	result = libmodi_handle_close(
	          handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = modi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Case 4: UDIF compressed types: ADC, ZLIB, BZIP2, LZFSE
	 */
	for( case_index = 0;
	     case_index < 4;
	     case_index++ )
	{
		memset_result = memory_set(
		                 mish_table,
		                 0,
		                 sizeof( mish_table ) );

		MODI_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );

		mish_table[ 0 ] = 'm';
		mish_table[ 1 ] = 'i';
		mish_table[ 2 ] = 's';
		mish_table[ 3 ] = 'h';

		byte_stream_copy_from_uint32_big_endian(
		 &( mish_table[ 4 ] ),
		 1 );
		byte_stream_copy_from_uint64_big_endian(
		 &( mish_table[ 16 ] ),
		 (uint64_t) 1 );
		byte_stream_copy_from_uint32_big_endian(
		 &( mish_table[ 200 ] ),
		 2 );

		modi_test_handle_write_udif_entry(
		 &( mish_table[ 204 ] ),
		 compressed_entry_types[ case_index ],
		 0,
		 1,
		 0,
		 (uint64_t) compressed_data_sizes[ case_index ] );

		modi_test_handle_write_udif_entry(
		 &( mish_table[ 244 ] ),
		 0xffffffffUL,
		 1,
		 0,
		 0,
		 0 );

		image_size = modi_test_handle_build_udif_image(
		              image_buffer,
		              compressed_data_entries[ case_index ],
		              compressed_data_sizes[ case_index ],
		              mish_table,
		              204 + 2 * 40 );

		result = modi_test_open_file_io_handle(
		          &file_io_handle,
		          image_buffer,
		          image_size,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libmodi_handle_open_file_io_handle(
		          handle,
		          file_io_handle,
		          LIBMODI_OPEN_READ,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libmodi_handle_get_image_type(
		          handle,
		          &image_type,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "image_type",
		 image_type,
		 LIBMODI_IMAGE_TYPE_UDIF_COMPRESSED );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_count = libmodi_handle_read_buffer(
		              handle,
		              read_buffer,
		              512,
		              &error );

		MODI_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 512 );

		MODI_TEST_ASSERT_EQUAL_UINT8(
		 "read_buffer[ 0 ]",
		 read_buffer[ 0 ],
		 expected_first_bytes[ case_index ] );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libmodi_handle_close(
		          handle,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = modi_test_close_file_io_handle(
		          &file_io_handle,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		MODI_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Also test LZMA compressed UDIF entry type (0x80000008UL) and freeing open handle
	 */
	memset_result = memory_set(
	                 mish_table,
	                 0,
	                 sizeof( mish_table ) );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	mish_table[ 0 ] = 'm';
	mish_table[ 1 ] = 'i';
	mish_table[ 2 ] = 's';
	mish_table[ 3 ] = 'h';

	byte_stream_copy_from_uint32_big_endian(
	 &( mish_table[ 4 ] ),
	 1 );
	byte_stream_copy_from_uint64_big_endian(
	 &( mish_table[ 16 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint32_big_endian(
	 &( mish_table[ 200 ] ),
	 2 );

	modi_test_handle_write_udif_entry(
	 &( mish_table[ 204 ] ),
	 0x80000008UL,
	 0,
	 1,
	 0,
	 (uint64_t) sizeof( dummy_lzma ) );

	modi_test_handle_write_udif_entry(
	 &( mish_table[ 244 ] ),
	 0xffffffffUL,
	 1,
	 0,
	 0,
	 0 );

	image_size = modi_test_handle_build_udif_image(
	              image_buffer,
	              dummy_lzma,
	              sizeof( dummy_lzma ),
	              mish_table,
	              204 + 2 * 40 );

	result = modi_test_open_file_io_handle(
	          &file_io_handle,
	          image_buffer,
	          image_size,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBMODI_OPEN_READ,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_get_image_type(
	          handle,
	          &image_type,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "image_type",
	 image_type,
	 LIBMODI_IMAGE_TYPE_UDIF_COMPRESSED );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Free open handle directly to test auto-close in libmodi_handle_free
	 */
	result = libmodi_handle_free(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = modi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_initialize(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Case 5: UDIF block table validation error cases
	 */
	for( error_case = 0;
	     error_case < 7;
	     error_case++ )
	{
		table_size = 204 + 2 * 40;

		memset_result = memory_set(
		                 mish_table,
		                 0,
		                 sizeof( mish_table ) );

		MODI_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );

		mish_table[ 0 ] = 'm';
		mish_table[ 1 ] = 'i';
		mish_table[ 2 ] = 's';
		mish_table[ 3 ] = 'h';

		byte_stream_copy_from_uint32_big_endian(
		 &( mish_table[ 4 ] ),
		 1 );
		byte_stream_copy_from_uint64_big_endian(
		 &( mish_table[ 16 ] ),
		 (uint64_t) 1 );
		byte_stream_copy_from_uint32_big_endian(
		 &( mish_table[ 200 ] ),
		 2 );

		if( error_case == 0 )
		{
			/* Mixed compressed types (ADC + ZLIB)
			 */
			table_size = 204 + 3 * 40;

			byte_stream_copy_from_uint64_big_endian(
			 &( mish_table[ 16 ] ),
			 (uint64_t) 2 );
			byte_stream_copy_from_uint32_big_endian(
			 &( mish_table[ 200 ] ),
			 3 );

			modi_test_handle_write_udif_entry(
			 &( mish_table[ 204 ] ),
			 0x80000004UL,
			 0,
			 1,
			 0,
			 14 );

			modi_test_handle_write_udif_entry(
			 &( mish_table[ 244 ] ),
			 0x80000005UL,
			 1,
			 1,
			 0,
			 14 );

			modi_test_handle_write_udif_entry(
			 &( mish_table[ 284 ] ),
			 0xffffffffUL,
			 2,
			 0,
			 0,
			 0 );
		}
		else if( error_case == 1 )
		{
			/* Unsupported entry type
			 */
			modi_test_handle_write_udif_entry(
			 &( mish_table[ 204 ] ),
			 0x12345678UL,
			 0,
			 1,
			 0,
			 512 );

			modi_test_handle_write_udif_entry(
			 &( mish_table[ 244 ] ),
			 0xffffffffUL,
			 1,
			 0,
			 0,
			 0 );
		}
		else if( error_case == 2 )
		{
			/* number_of_sectors == 0 on raw entry
			 */
			byte_stream_copy_from_uint64_big_endian(
			 &( mish_table[ 16 ] ),
			 (uint64_t) 0 );

			modi_test_handle_write_udif_entry(
			 &( mish_table[ 204 ] ),
			 0x00000001UL,
			 0,
			 0,
			 0,
			 512 );

			modi_test_handle_write_udif_entry(
			 &( mish_table[ 244 ] ),
			 0xffffffffUL,
			 0,
			 0,
			 0,
			 0 );
		}
		else if( error_case == 3 )
		{
			/* Compressed number_of_sectors > 2048
			 */
			byte_stream_copy_from_uint64_big_endian(
			 &( mish_table[ 16 ] ),
			 (uint64_t) 2049 );

			modi_test_handle_write_udif_entry(
			 &( mish_table[ 204 ] ),
			 0x80000005UL,
			 0,
			 2049,
			 0,
			 14 );

			modi_test_handle_write_udif_entry(
			 &( mish_table[ 244 ] ),
			 0xffffffffUL,
			 2049,
			 0,
			 0,
			 0 );
		}
		else if( error_case == 4 )
		{
			/* data_offset > INT64_MAX
			 */
			modi_test_handle_write_udif_entry(
			 &( mish_table[ 204 ] ),
			 0x00000001UL,
			 0,
			 1,
			 UINT64_MAX,
			 512 );

			modi_test_handle_write_udif_entry(
			 &( mish_table[ 244 ] ),
			 0xffffffffUL,
			 1,
			 0,
			 0,
			 0 );
		}
		else if( error_case == 5 )
		{
			/* Cumulative number_of_sectors * 512 > INT64_MAX across 2 entries
			 */
			max_sectors = (uint64_t) INT64_MAX / 512;
			table_size  = 204 + 3 * 40;

			byte_stream_copy_from_uint64_big_endian(
			 &( mish_table[ 16 ] ),
			 max_sectors + 1 );
			byte_stream_copy_from_uint32_big_endian(
			 &( mish_table[ 200 ] ),
			 3 );

			modi_test_handle_write_udif_entry(
			 &( mish_table[ 204 ] ),
			 0x00000000UL,
			 0,
			 max_sectors,
			 0,
			 0 );

			modi_test_handle_write_udif_entry(
			 &( mish_table[ 244 ] ),
			 0x00000000UL,
			 max_sectors,
			 1,
			 0,
			 0 );

			modi_test_handle_write_udif_entry(
			 &( mish_table[ 284 ] ),
			 0xffffffffUL,
			 max_sectors + 1,
			 0,
			 0,
			 0 );
		}
		else
		{
			/* block_table->start_sector != 0
			 */
			byte_stream_copy_from_uint64_big_endian(
			 &( mish_table[ 8 ] ),
			 (uint64_t) 1 );

			modi_test_handle_write_udif_entry(
			 &( mish_table[ 204 ] ),
			 0x00000001UL,
			 0,
			 1,
			 0,
			 512 );

			modi_test_handle_write_udif_entry(
			 &( mish_table[ 244 ] ),
			 0xffffffffUL,
			 1,
			 0,
			 0,
			 0 );
		}
		image_size = modi_test_handle_build_udif_image(
		              image_buffer,
		              zlib_sector,
		              sizeof( zlib_sector ),
		              mish_table,
		              table_size );

		result = modi_test_open_file_io_handle(
		          &file_io_handle,
		          image_buffer,
		          image_size,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libmodi_handle_open_file_io_handle(
		          handle,
		          file_io_handle,
		          LIBMODI_OPEN_READ,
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

		result = modi_test_close_file_io_handle(
		          &file_io_handle,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		MODI_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Clean up
	 */
	result = libmodi_handle_free(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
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

#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )

/* Tests the libmodi_handle functions with a missing IO handle or unexpected internal values
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_unexpected_internal_values(
     void )
{
	uint8_t buffer[ 16 ];

	libbfio_pool_t *file_io_pool               = NULL;
	libcerror_error_t *error                   = NULL;
	libmodi_handle_t *handle                   = NULL;
	libmodi_internal_handle_t *internal_handle = NULL;
	libmodi_io_handle_t *io_handle             = NULL;
	ssize_t result                             = 0;
	int test_index                             = 0;

	/* Initialize test
	 */
	result = libmodi_handle_initialize(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	internal_handle = (libmodi_internal_handle_t *) handle;

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          0,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	/* Test error cases: missing IO handle
	 */
	io_handle                  = internal_handle->io_handle;
	internal_handle->io_handle = NULL;

	result = libmodi_handle_signal_abort(
	          handle,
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

	result = libmodi_handle_open(
	          handle,
	          "missing_file",
	          LIBMODI_OPEN_READ,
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

	result = libmodi_handle_open_band_data_files_file_io_pool(
	          handle,
	          file_io_pool,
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

	result = libmodi_internal_handle_open_band_data_files_file_io_pool(
	          internal_handle,
	          file_io_pool,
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

	result = libmodi_internal_handle_open_read(
	          internal_handle,
	          (libbfio_handle_t *) 0x12345678UL,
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

	result = libmodi_handle_read_buffer(
	          handle,
	          buffer,
	          16,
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

	result = libmodi_handle_read_buffer_at_offset(
	          handle,
	          buffer,
	          16,
	          0,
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

	result = libmodi_handle_set_band_data_files_path(
	          handle,
	          "bands",
	          5,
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

	internal_handle->access_flags = LIBMODI_ACCESS_FLAG_READ;

	result = libmodi_handle_open_band_data_files(
	          handle,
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

	result = libmodi_handle_open_band_data_files_file_io_pool(
	          handle,
	          file_io_pool,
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

	internal_handle->access_flags = 0;

	internal_handle->io_handle = io_handle;
	io_handle                  = NULL;

	/* Test error cases: write access
	 */
	internal_handle->access_flags = LIBMODI_ACCESS_FLAG_WRITE;

	result = libmodi_handle_open_band_data_files_file_io_pool(
	          handle,
	          file_io_pool,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	result = libcerror_error_matches(
	          error,
	          LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
	          LIBCERROR_ARGUMENT_ERROR_UNSUPPORTED_VALUE );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	libcerror_error_free(
	 &error );

	internal_handle->access_flags = LIBMODI_ACCESS_FLAG_READ;

	/* Test error cases: band data file IO pool already set
	 */
	for( test_index = 0;
	     test_index < 3;
	     test_index++ )
	{
		internal_handle->band_data_file_io_pool = file_io_pool;

		if( test_index == 0 )
		{
			result = libmodi_handle_open_band_data_files(
			          handle,
			          &error );
		}
		else if( test_index == 1 )
		{
			result = libmodi_handle_open_band_data_files_file_io_pool(
			          handle,
			          file_io_pool,
			          &error );
		}
		else
		{
			result = libmodi_internal_handle_open_band_data_files_file_io_pool(
			          internal_handle,
			          file_io_pool,
			          &error );
		}
		internal_handle->band_data_file_io_pool = NULL;

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 (int) result,
		 -1 );

		MODI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		result = libcerror_error_matches(
		          error,
		          LIBCERROR_ERROR_DOMAIN_RUNTIME,
		          LIBCERROR_RUNTIME_ERROR_VALUE_ALREADY_SET );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 (int) result,
		 1 );

		libcerror_error_free(
		 &error );
	}
	/* Test error cases: block chunks data handle already set
	 */
	internal_handle->block_chunks_data_handle = (libmodi_block_chunks_data_handle_t *) 0x12345678UL;

	result = libmodi_internal_handle_open_read_udif_image(
	          internal_handle,
	          (libbfio_handle_t *) 0x12345678UL,
	          1024,
	          &error );

	internal_handle->block_chunks_data_handle = NULL;

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	result = libmodi_handle_free(
	          &handle,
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
	if( io_handle != NULL )
	{
		internal_handle->io_handle = io_handle;
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT ) */

#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )

/* Refuses to free a cache value
 * Returns -1
 */
int modi_test_handle_failing_value_free(
     intptr_t **value,
     libcerror_error_t **error )
{
	*value = NULL;

	libcerror_error_set(
	 error,
	 LIBCERROR_ERROR_DOMAIN_RUNTIME,
	 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
	 "%s: unable to free value.",
	 "modi_test_handle_failing_value_free" );

	return( -1 );
}

/* Tests libmodi_handle_close with a data handle that fails to be freed
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_close_data_handle_failure(
     void )
{
	uint8_t image_data[ 1024 ];
	uint8_t udif_image_data[ 2048 ];
	int value                        = 0;

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libfcache_cache_t *cache         = NULL;
	libmodi_handle_t *handle         = NULL;
	size_t udif_image_size           = 0;
	int result                       = 0;
	int test_index                   = 0;

	/* Initialize test
	 */
	if( memory_set(
	     image_data,
	     0,
	     sizeof( image_data ) ) == NULL )
	{
		goto on_error;
	}
	udif_image_size = modi_test_handle_build_udif_image(
	                   udif_image_data,
	                   image_data,
	                   sizeof( image_data ),
	                   NULL,
	                   0 );

	/* A raw image uses a bands data handle (test index 0) and an UDIF image
	 * a block chunks data handle (test index 1)
	 */
	for( test_index = 0;
	     test_index < 2;
	     test_index++ )
	{
		result = modi_test_open_file_io_handle(
		          &file_io_handle,
		          ( test_index == 0 ) ? image_data : udif_image_data,
		          ( test_index == 0 ) ? sizeof( image_data ) : udif_image_size,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libmodi_handle_initialize(
		          &handle,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libmodi_handle_open_file_io_handle(
		          handle,
		          file_io_handle,
		          LIBMODI_OPEN_READ,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( test_index == 0 )
		{
			cache = ( (libmodi_internal_handle_t *) handle )->bands_data_handle->bands_cache;
		}
		else
		{
			cache = ( (libmodi_internal_handle_t *) handle )->block_chunks_data_handle->block_chunks_cache;
		}
		result = libfcache_cache_set_value_by_index(
		          cache,
		          0,
		          0,
		          0,
		          1,
		          (intptr_t *) &value,
		          &modi_test_handle_failing_value_free,
		          LIBFCACHE_CACHE_VALUE_FLAG_MANAGED,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libmodi_handle_close(
		          handle,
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

		result = libmodi_handle_free(
		          &handle,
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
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

/* Tests the libmodi_handle functions with a file IO handle of which the functions fail
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_failing_file_io_handle(
     void )
{
	modi_test_failing_io_handle_t io_handle;

	libbfio_handle_t *file_io_handle           = NULL;
	libbfio_pool_t *file_io_pool               = NULL;
	libcerror_error_t *error                   = NULL;
	libfdata_stream_t *data_stream             = NULL;
	libmodi_handle_t *handle                   = NULL;
	libmodi_internal_handle_t *internal_handle = NULL;
	off64_t result                             = 0;

	/* Initialize test
	 */
	io_handle.failing_function = 0;
	io_handle.offset           = 0;
	io_handle.size             = 1024;
	io_handle.is_open          = 0;

	result = libmodi_handle_initialize(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	internal_handle = (libmodi_internal_handle_t *) handle;

	result = modi_test_failing_file_io_handle_initialize(
	          &file_io_handle,
	          &io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	/* Test error cases: open state of the file IO handle cannot be determined
	 */
	io_handle.failing_function = MODI_TEST_FAILING_FUNCTION_IS_OPEN;

	result = libmodi_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBMODI_OPEN_READ,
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

	/* Test error cases: close of a file IO handle that was opened by the handle fails
	 */
	io_handle.failing_function = 0;

	result = libmodi_handle_open_file_io_handle(
	          handle,
	          file_io_handle,
	          LIBMODI_OPEN_READ,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	/* Test error cases: missing data stream
	 */
	data_stream                  = internal_handle->data_stream;
	internal_handle->data_stream = NULL;

	result = libmodi_handle_seek_offset(
	          handle,
	          0,
	          SEEK_CUR,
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

	result = libmodi_handle_seek_offset(
	          handle,
	          0,
	          SEEK_END,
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

	internal_handle->data_stream = data_stream;
	data_stream                  = NULL;

	io_handle.failing_function = MODI_TEST_FAILING_FUNCTION_CLOSE;

	result = libmodi_handle_close(
	          handle,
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

	io_handle.failing_function = 0;
	io_handle.is_open          = 0;

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	/* Test error cases: size of a band data file cannot be determined
	 */
	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          0,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	result = modi_test_failing_file_io_handle_initialize(
	          &file_io_handle,
	          &io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	result = libbfio_pool_set_handle(
	          file_io_pool,
	          0,
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	file_io_handle = NULL;

	internal_handle->io_handle->image_type      = LIBMODI_IMAGE_TYPE_SPARSE_BUNDLE;
	internal_handle->io_handle->number_of_bands = 1;
	internal_handle->io_handle->band_data_size  = 1024;
	internal_handle->io_handle->media_size      = 1024;

	result = libmodi_bands_data_handle_initialize(
	          &( internal_handle->bands_data_handle ),
	          internal_handle->io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	io_handle.failing_function = MODI_TEST_FAILING_FUNCTION_GET_SIZE;

	result = libmodi_internal_handle_open_band_data_files_file_io_pool(
	          internal_handle,
	          file_io_pool,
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

	io_handle.failing_function = 0;

	/* Test error cases: missing file IO pool
	 */
	result = libmodi_internal_handle_open_band_data_files_file_io_pool(
	          internal_handle,
	          NULL,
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

	result = libmodi_bands_data_handle_free(
	          &( internal_handle->bands_data_handle ),
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	result = libmodi_handle_free(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	return( 1 );

on_error:
	io_handle.failing_function = 0;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( data_stream != NULL )
	{
		internal_handle->data_stream = data_stream;
	}
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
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

#endif /* defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT ) */

#if defined( HAVE_MODI_TEST_MEMORY ) && defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI )

#define MODI_TEST_HANDLE_NUMBER_OF_HOOKS	9

int *modi_test_handle_hooks[ MODI_TEST_HANDLE_NUMBER_OF_HOOKS ] = {
	&modi_test_malloc_attempts_before_fail,
	&modi_test_memcpy_attempts_before_fail,
	&modi_test_memset_attempts_before_fail,
	&modi_test_realloc_attempts_before_fail,
	&modi_test_pthread_rwlock_destroy_attempts_before_fail,
	&modi_test_pthread_rwlock_rdlock_attempts_before_fail,
	&modi_test_pthread_rwlock_unlock_attempts_before_fail,
	&modi_test_pthread_rwlock_wrlock_attempts_before_fail,
	&modi_test_closedir_attempts_before_fail };

/* Sets the number of attempts before a hooked function fails
 */
void modi_test_handle_set_attempts_before_fail(
      int hook_index,
      int number_of_attempts )
{
#if defined( __OPTIMIZE__ )
	/* With optimization the compiler can remove the check of the return value of
	 * the memcpy and memset functions, therefore these are not made to fail
	 */
	if( ( hook_index == 1 )
	 || ( hook_index == 2 ) )
	{
		return;
	}
#endif
	*( modi_test_handle_hooks[ hook_index ] ) = number_of_attempts;
}

/* Determines if the hooked function has failed
 * Returns 1 if the function has failed or 0 if not
 */
int modi_test_handle_has_failed(
     int hook_index )
{
#if defined( __OPTIMIZE__ )
	if( ( hook_index == 1 )
	 || ( hook_index == 2 ) )
	{
		return( 0 );
	}
#endif
	return( *( modi_test_handle_hooks[ hook_index ] ) == -1 );
}

/* Opens, reads and closes an image
 * The band data file IO pool is only used for sparse bundle images
 * Returns 1 if successful or -1 on error
 */
int modi_test_handle_open_read_close(
     libmodi_handle_t *handle,
     libbfio_handle_t *file_io_handle,
     libbfio_pool_t *file_io_pool,
     const uint8_t *expected_data,
     size_t expected_data_size,
     int hook_index_after_open,
     int number_of_attempts,
     libcerror_error_t **error )
{
	uint8_t read_buffer[ 2560 ];

	static char *function = "modi_test_handle_open_read_close";
	size64_t media_size   = 0;
	off64_t offset        = 0;
	ssize_t read_count    = 0;
	int image_type        = 0;

	if( libmodi_handle_open_file_io_handle(
	     handle,
	     file_io_handle,
	     LIBMODI_OPEN_READ,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( hook_index_after_open != -1 )
	{
		modi_test_handle_set_attempts_before_fail(
		 hook_index_after_open,
		 number_of_attempts );
	}
	if( file_io_pool != NULL )
	{
		if( libmodi_handle_open_band_data_files_file_io_pool(
		     handle,
		     file_io_pool,
		     error ) != 1 )
		{
			goto on_error;
		}
	}
	if( libmodi_handle_get_image_type(
	     handle,
	     &image_type,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libmodi_handle_get_media_size(
	     handle,
	     &media_size,
	     error ) != 1 )
	{
		goto on_error;
	}
	read_count = (ssize_t) expected_data_size;

	if( expected_data != NULL )
	{
		read_count = libmodi_handle_read_buffer_at_offset(
		              handle,
		              read_buffer,
		              expected_data_size,
		              0,
		              error );

		if( read_count == -1 )
		{
			goto on_error;
		}
	}
	/* A read that succeeds must return the expected data
	 */
	if( ( media_size != (size64_t) expected_data_size )
	 || ( read_count != (ssize_t) expected_data_size )
	 || ( ( expected_data != NULL )
	  &&  ( memory_compare(
	         read_buffer,
	         expected_data,
	         expected_data_size ) != 0 ) ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: unexpected data.",
		 function );

		return( 0 );
	}
	if( libmodi_handle_seek_offset(
	     handle,
	     0,
	     SEEK_END,
	     error ) == -1 )
	{
		goto on_error;
	}
	if( libmodi_handle_seek_offset(
	     handle,
	     0,
	     SEEK_CUR,
	     error ) == -1 )
	{
		goto on_error;
	}
	if( libmodi_handle_get_offset(
	     handle,
	     &offset,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libmodi_handle_set_maximum_number_of_open_handles(
	     handle,
	     4,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libmodi_handle_signal_abort(
	     handle,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libmodi_handle_close(
	     handle,
	     error ) != 0 )
	{
		goto on_error;
	}
	return( 1 );

on_error:
	return( -1 );
}

/* Creates a band data file IO pool with 3 bands, of which the second one is missing
 * Returns 1 if successful or -1 on error
 */
int modi_test_handle_create_band_pool(
     libbfio_pool_t **file_io_pool,
     uint8_t *data,
     libcerror_error_t **error )
{
	libbfio_handle_t *file_io_handle = NULL;
	int band_index                   = 0;

	if( libbfio_pool_initialize(
	     file_io_pool,
	     3,
	     LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	     error ) != 1 )
	{
		return( -1 );
	}
	for( band_index = 0;
	     band_index < 3;
	     band_index += 2 )
	{
		if( modi_test_open_file_io_handle(
		     &file_io_handle,
		     &( data[ band_index * 1024 ] ),
		     ( band_index == 0 ) ? 1024 : 512,
		     error ) != 1 )
		{
			return( -1 );
		}
		if( libbfio_pool_set_handle(
		     *file_io_pool,
		     band_index,
		     file_io_handle,
		     LIBBFIO_OPEN_READ,
		     error ) != 1 )
		{
			libbfio_handle_free(
			 &file_io_handle,
			 NULL );

			return( -1 );
		}
		file_io_handle = NULL;
	}
	return( 1 );
}

/* Tests libmodi_handle with failing memory and read/write lock functions
 * The calls of the hooked functions fail one at a time for the different image types
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_function_failures(
     void )
{
	/* zlib/DEFLATE compressed 512-byte buffer of 0x41 ('A')
	 */
	uint8_t zlib_sector[ 14 ] = {
		0x78, 0x9c, 0x73, 0x74, 0x1c, 0x05, 0x23, 0x19, 0x00, 0x00, 0x4a, 0x9e, 0x82, 0x01 };

	const char *info_plist =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
		"<plist version=\"1.0\"><dict>"
		"<key>CFBundleInfoDictionaryVersion</key><string>6.0</string>"
		"<key>band-size</key><integer>1024</integer>"
		"<key>diskimage-bundle-type</key><string>com.apple.diskimage.sparsebundle</string>"
		"<key>size</key><integer>2560</integer>"
		"</dict></plist>\n";

	uint8_t band_data[ 2560 ];
	uint8_t raw_data[ 1024 ];
	uint8_t sparse_image_data[ 5120 ];
	uint8_t sparse_image_media[ 2048 ];
	uint8_t udif_media[ 1536 ];
	uint8_t udif_image_data[ 4096 ];
	uint8_t udif_raw_image_data[ 2048 ];
	uint8_t data_fork[ 526 ];
	uint8_t mish_table[ 204 + 4 * 40 ];

	uint8_t *image_data[ 5 ];
	const uint8_t *media_data[ 5 ];
	size_t image_data_size[ 5 ];
	size_t media_data_size[ 5 ];

	libbfio_handle_t *file_io_handle = NULL;
	libbfio_pool_t *file_io_pool     = NULL;
	libcerror_error_t *error         = NULL;
	libmodi_handle_t *handle         = NULL;
	size_t byte_index                = 0;
	int hook_index                   = 0;
	int image_index                  = 0;
	int number_of_hooks              = 0;
	int result                       = 0;
	int test_number                  = 0;

	/* Initialize test
	 */
	for( byte_index = 0;
	     byte_index < 2560;
	     byte_index++ )
	{
		band_data[ byte_index ] = (uint8_t) ( ( byte_index * 7 + 1 ) & 0xff );
	}
	/* The second band of the sparse bundle is missing and reads as 0-byte values
	 */
	if( memory_set(
	     &( band_data[ 1024 ] ),
	     0,
	     1024 ) == NULL )
	{
		goto on_error;
	}
	for( byte_index = 0;
	     byte_index < 1024;
	     byte_index++ )
	{
		raw_data[ byte_index ] = (uint8_t) ( ( byte_index * 3 + 5 ) & 0xff );
	}
	/* Sparse image with 2 bands of 2 sectors, of which the second one is not stored
	 */
	if( ( memory_set(
	       sparse_image_data,
	       0,
	       sizeof( sparse_image_data ) ) == NULL )
	 || ( memory_set(
	       sparse_image_media,
	       0,
	       sizeof( sparse_image_media ) ) == NULL )
	 || ( memory_copy(
	       sparse_image_data,
	       "sprs",
	       4 ) == NULL )
	 || ( memory_copy(
	       &( sparse_image_data[ 4096 ] ),
	       raw_data,
	       1024 ) == NULL )
	 || ( memory_copy(
	       sparse_image_media,
	       raw_data,
	       1024 ) == NULL ) )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_big_endian(
	 &( sparse_image_data[ 8 ] ),
	 2 );
	byte_stream_copy_from_uint32_big_endian(
	 &( sparse_image_data[ 16 ] ),
	 4 );
	byte_stream_copy_from_uint32_big_endian(
	 &( sparse_image_data[ 64 ] ),
	 1 );

	/* UDIF image with a raw, a zlib compressed and a sparse block
	 */
	if( ( memory_copy(
	       data_fork,
	       raw_data,
	       512 ) == NULL )
	 || ( memory_copy(
	       &( data_fork[ 512 ] ),
	       zlib_sector,
	       14 ) == NULL )
	 || ( memory_copy(
	       udif_media,
	       raw_data,
	       512 ) == NULL )
	 || ( memory_set(
	       &( udif_media[ 512 ] ),
	       0x41,
	       512 ) == NULL )
	 || ( memory_set(
	       &( udif_media[ 1024 ] ),
	       0,
	       512 ) == NULL )
	 || ( memory_set(
	       mish_table,
	       0,
	       sizeof( mish_table ) ) == NULL )
	 || ( memory_copy(
	       mish_table,
	       "mish",
	       4 ) == NULL ) )
	{
		goto on_error;
	}
	byte_stream_copy_from_uint32_big_endian(
	 &( mish_table[ 4 ] ),
	 1 );
	byte_stream_copy_from_uint64_big_endian(
	 &( mish_table[ 16 ] ),
	 (uint64_t) 3 );
	byte_stream_copy_from_uint32_big_endian(
	 &( mish_table[ 200 ] ),
	 4 );

	modi_test_handle_write_udif_entry(
	 &( mish_table[ 204 ] ),
	 0x00000001UL,
	 0,
	 1,
	 0,
	 512 );

	modi_test_handle_write_udif_entry(
	 &( mish_table[ 204 + 40 ] ),
	 0x80000005UL,
	 1,
	 1,
	 512,
	 14 );

	modi_test_handle_write_udif_entry(
	 &( mish_table[ 204 + 2 * 40 ] ),
	 0x00000002UL,
	 2,
	 1,
	 0,
	 0 );

	modi_test_handle_write_udif_entry(
	 &( mish_table[ 204 + 3 * 40 ] ),
	 0xffffffffUL,
	 3,
	 0,
	 0,
	 0 );

	image_data[ 0 ]      = raw_data;
	image_data_size[ 0 ] = sizeof( raw_data );
	media_data[ 0 ]      = raw_data;
	media_data_size[ 0 ] = sizeof( raw_data );

	image_data[ 1 ]      = sparse_image_data;
	image_data_size[ 1 ] = sizeof( sparse_image_data );
	media_data[ 1 ]      = sparse_image_media;
	media_data_size[ 1 ] = sizeof( sparse_image_media );

	/* UDIF image without XML plist, which is only opened and not read
	 */
	image_data[ 2 ]      = udif_raw_image_data;
	image_data_size[ 2 ] = modi_test_handle_build_udif_image(
	                        udif_raw_image_data,
	                        raw_data,
	                        sizeof( raw_data ),
	                        NULL,
	                        0 );
	media_data[ 2 ]      = NULL;
	media_data_size[ 2 ] = sizeof( raw_data );

	image_data[ 3 ]      = udif_image_data;
	image_data_size[ 3 ] = modi_test_handle_build_udif_image(
	                        udif_image_data,
	                        data_fork,
	                        sizeof( data_fork ),
	                        mish_table,
	                        sizeof( mish_table ) );
	media_data[ 3 ]      = udif_media;
	media_data_size[ 3 ] = sizeof( udif_media );

	image_data[ 4 ]      = (uint8_t *) info_plist;
	image_data_size[ 4 ] = narrow_string_length(
	                        info_plist );
	media_data[ 4 ]      = band_data;
	media_data_size[ 4 ] = sizeof( band_data );

	/* The functions fail from the creation of the handle onwards for the raw, sparse and
	 * UDIF image without XML plist (0 to 2) and once the image is open for the UDIF image
	 * with XML plist and the sparse bundle (3 and 4), which also use the last hooks
	 */
	for( image_index = 0;
	     image_index < 5;
	     image_index++ )
	{
		number_of_hooks = ( image_index < 3 ) ? 7 : MODI_TEST_HANDLE_NUMBER_OF_HOOKS;

		for( hook_index = 0;
		     hook_index < number_of_hooks;
		     hook_index++ )
		{
			for( test_number = 0;
			     test_number < 2000;
			     test_number++ )
			{
				/* The raw and UDIF images are passed unopened, so that the handle
				 * opens and closes the file IO handle itself
				 */
				if( ( image_index == 0 )
				 || ( image_index == 3 ) )
				{
					result = libbfio_memory_range_initialize(
					          &file_io_handle,
					          &error );

					MODI_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );

					result = libbfio_memory_range_set(
					          file_io_handle,
					          image_data[ image_index ],
					          image_data_size[ image_index ],
					          &error );
				}
				else
				{
					result = modi_test_open_file_io_handle(
					          &file_io_handle,
					          image_data[ image_index ],
					          image_data_size[ image_index ],
					          &error );
				}
				MODI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				if( image_index == 4 )
				{
					result = modi_test_handle_create_band_pool(
					          &file_io_pool,
					          band_data,
					          &error );

					MODI_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				if( image_index < 3 )
				{
					modi_test_handle_set_attempts_before_fail(
					 hook_index,
					 test_number );
				}
				result = libmodi_handle_initialize(
				          &handle,
				          &error );

				if( result == 1 )
				{
					result = modi_test_handle_open_read_close(
					          handle,
					          file_io_handle,
					          file_io_pool,
					          media_data[ image_index ],
					          media_data_size[ image_index ],
					          ( image_index < 3 ) ? -1 : hook_index,
					          test_number,
					          &error );
				}
				if( modi_test_handle_has_failed(
				     hook_index ) == 0 )
				{
					modi_test_handle_set_attempts_before_fail(
					 hook_index,
					 -1 );

					MODI_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				/* The failure is either reported or has no effect on the data
				 */
				MODI_TEST_ASSERT_NOT_EQUAL_INT(
				 "result",
				 result,
				 0 );

				if( result == -1 )
				{
					MODI_TEST_ASSERT_IS_NOT_NULL(
					 "error",
					 error );
				}
				if( error != NULL )
				{
					libcerror_error_free(
					 &error );
				}
				if( handle != NULL )
				{
					result = libmodi_handle_free(
					          &handle,
					          &error );

					MODI_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				if( file_io_pool != NULL )
				{
					result = libbfio_pool_free(
					          &file_io_pool,
					          &error );

					MODI_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				result = libbfio_handle_free(
				          &file_io_handle,
				          &error );

				MODI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				MODI_TEST_ASSERT_IS_NULL(
				 "error",
				 error );

				/* Stop when the number of calls of the hooked function is exceeded
				 */
				if( modi_test_handle_has_failed(
				     hook_index ) == 0 )
				{
					break;
				}
			}
		}
	}
	return( 1 );

on_error:
	for( hook_index = 0;
	     hook_index < MODI_TEST_HANDLE_NUMBER_OF_HOOKS;
	     hook_index++ )
	{
		modi_test_handle_set_attempts_before_fail(
		 hook_index,
		 -1 );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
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

/* Tests libmodi_handle_free of an open handle and opening an image with an unreadable XML plist
 * with failing functions
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_function_failures_free(
     void )
{
	uint8_t image_data[ 1024 ];
	uint8_t udif_image_data[ 2048 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libmodi_handle_t *handle         = NULL;
	size_t image_size                = 0;
	int hook_index                   = 0;
	int result                       = 0;
	int test_number                  = 0;

	/* Initialize test
	 */
	if( memory_set(
	     image_data,
	     0,
	     sizeof( image_data ) ) == NULL )
	{
		goto on_error;
	}
	/* An UDIF image with an XML plist that is stored beyond the end of the image
	 */
	image_size = modi_test_handle_build_udif_image(
	              udif_image_data,
	              image_data,
	              sizeof( image_data ),
	              NULL,
	              0 );

	byte_stream_copy_from_uint64_big_endian(
	 &( udif_image_data[ sizeof( image_data ) + 216 ] ),
	 (uint64_t) 4096 );
	byte_stream_copy_from_uint64_big_endian(
	 &( udif_image_data[ sizeof( image_data ) + 224 ] ),
	 (uint64_t) 64 );

	for( hook_index = 0;
	     hook_index < MODI_TEST_HANDLE_NUMBER_OF_HOOKS;
	     hook_index++ )
	{
		for( test_number = 0;
		     test_number < 2000;
		     test_number++ )
		{
			result = modi_test_open_file_io_handle(
			          &file_io_handle,
			          udif_image_data,
			          image_size,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libmodi_handle_initialize(
			          &handle,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			modi_test_handle_set_attempts_before_fail(
			 hook_index,
			 test_number );

			result = libmodi_handle_open_file_io_handle(
			          handle,
			          file_io_handle,
			          LIBMODI_OPEN_READ,
			          &error );

			if( modi_test_handle_has_failed(
			     hook_index ) == 0 )
			{
				modi_test_handle_set_attempts_before_fail(
				 hook_index,
				 -1 );
			}
			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			MODI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );

			result = libmodi_handle_free(
			          &handle,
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

			if( modi_test_handle_has_failed(
			     hook_index ) == 0 )
			{
				break;
			}
		}
	}
	/* Free a handle that is still open with the read/write lock functions failing
	 */
	for( hook_index = 4;
	     hook_index < 7;
	     hook_index++ )
	{
		for( test_number = 0;
		     test_number < 2000;
		     test_number++ )
		{
			result = modi_test_open_file_io_handle(
			          &file_io_handle,
			          image_data,
			          sizeof( image_data ),
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libmodi_handle_initialize(
			          &handle,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libmodi_handle_open_file_io_handle(
			          handle,
			          file_io_handle,
			          LIBMODI_OPEN_READ,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			modi_test_handle_set_attempts_before_fail(
			 hook_index,
			 test_number );

			result = libmodi_handle_free(
			          &handle,
			          &error );

			if( modi_test_handle_has_failed(
			     hook_index ) == 0 )
			{
				modi_test_handle_set_attempts_before_fail(
				 hook_index,
				 -1 );

				MODI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
			MODI_TEST_ASSERT_IS_NULL(
			 "handle",
			 handle );

			if( result != 1 )
			{
				MODI_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
			result = libbfio_handle_free(
			          &file_io_handle,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			if( modi_test_handle_has_failed(
			     hook_index ) == 0 )
			{
				break;
			}
		}
	}
	return( 1 );

on_error:
	for( hook_index = 0;
	     hook_index < MODI_TEST_HANDLE_NUMBER_OF_HOOKS;
	     hook_index++ )
	{
		modi_test_handle_set_attempts_before_fail(
		 hook_index,
		 -1 );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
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

/* Tests libmodi_handle_read_buffer, libmodi_handle_set_band_data_files_path and opening
 * a directory without Info.plist with failing functions
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_function_failures_other(
     void )
{
	uint8_t data[ 1024 ];
	uint8_t read_buffer[ 16 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libmodi_handle_t *handle         = NULL;
	ssize_t read_count               = 0;
	int call_index                   = 0;
	int hook_index                   = 0;
	int result                       = 0;
	int test_number                  = 0;

#if defined( HAVE_UNISTD_H )
	char temp_directory[ 32 ]        = "tmp_modi_empty_XXXXXX";
	int has_directory                = 0;
#endif

	/* Initialize test
	 */
	if( memory_set(
	     data,
	     0,
	     1024 ) == NULL )
	{
		goto on_error;
	}
#if defined( HAVE_UNISTD_H )
	if( mkdtemp(
	     temp_directory ) == NULL )
	{
		goto on_error;
	}
	has_directory = 1;
#endif

	/* Call 0 is read buffer, 1 is set band data files path and 2 is open of a directory
	 */
	for( call_index = 0;
	     call_index < 3;
	     call_index++ )
	{
#if !defined( HAVE_UNISTD_H )
		if( call_index == 2 )
		{
			continue;
		}
#endif
		for( hook_index = 0;
		     hook_index < MODI_TEST_HANDLE_NUMBER_OF_HOOKS;
		     hook_index++ )
		{
			for( test_number = 0;
			     test_number < 100;
			     test_number++ )
			{
				result = modi_test_open_file_io_handle(
				          &file_io_handle,
				          data,
				          1024,
				          &error );

				MODI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				result = libmodi_handle_initialize(
				          &handle,
				          &error );

				MODI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				if( call_index == 0 )
				{
					result = libmodi_handle_open_file_io_handle(
					          handle,
					          file_io_handle,
					          LIBMODI_OPEN_READ,
					          &error );

					MODI_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				/* The band data files path is only stored for sparse bundle images
				 */
				if( call_index == 1 )
				{
					( (libmodi_internal_handle_t *) handle )->io_handle->image_type = LIBMODI_IMAGE_TYPE_SPARSE_BUNDLE;
				}
				modi_test_handle_set_attempts_before_fail(
				 hook_index,
				 test_number );

				if( call_index == 0 )
				{
					read_count = libmodi_handle_read_buffer(
					              handle,
					              read_buffer,
					              16,
					              &error );

					result = ( read_count == 16 ) ? 1 : -1;
				}
				else if( call_index == 1 )
				{
					result = libmodi_handle_set_band_data_files_path(
					          handle,
					          "bands",
					          5,
					          &error );
				}
#if defined( HAVE_UNISTD_H )
				else
				{
					result = libmodi_handle_open(
					          handle,
					          temp_directory,
					          LIBMODI_OPEN_READ,
					          &error );
				}
#endif
				if( modi_test_handle_has_failed(
				     hook_index ) == 0 )
				{
					modi_test_handle_set_attempts_before_fail(
					 hook_index,
					 -1 );

					/* A directory without Info.plist cannot be opened
					 */
					MODI_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 ( ( call_index == 2 ) ? -1 : 1 ) );

					/* The bands sub directory is added to the path
					 */
					if( call_index == 1 )
					{
						MODI_TEST_ASSERT_IS_NOT_NULL(
						 "bands_directory_path",
						 ( (libmodi_internal_handle_t *) handle )->bands_directory_path );
					}
				}
				if( result != 1 )
				{
					MODI_TEST_ASSERT_IS_NOT_NULL(
					 "error",
					 error );
				}
				if( error != NULL )
				{
					libcerror_error_free(
					 &error );
				}
				result = libmodi_handle_free(
				          &handle,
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

				if( modi_test_handle_has_failed(
				     hook_index ) == 0 )
				{
					break;
				}
			}
		}
	}
#if defined( HAVE_UNISTD_H )
	rmdir(
	 temp_directory );
#endif
	return( 1 );

on_error:
	for( hook_index = 0;
	     hook_index < MODI_TEST_HANDLE_NUMBER_OF_HOOKS;
	     hook_index++ )
	{
		modi_test_handle_set_attempts_before_fail(
		 hook_index,
		 -1 );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
#if defined( HAVE_UNISTD_H )
	if( has_directory != 0 )
	{
		rmdir(
		 temp_directory );
	}
#endif
	return( 0 );
}

#if defined( HAVE_UNISTD_H ) && defined( HAVE_SYS_STAT_H ) && !defined( WINAPI )

/* Tests opening files and band data files by path with failing functions
 * Returns 1 if successful or 0 if not
 */
int modi_test_handle_function_failures_path(
     void )
{
	/* The hooks used for opening a file by path: malloc, memset and read lock
	 */
	int open_hooks[ 3 ] = { 0, 2, 5 };

	const char *info_plist =
		"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
		"<plist version=\"1.0\"><dict>"
		"<key>CFBundleInfoDictionaryVersion</key><string>6.0</string>"
		"<key>band-size</key><integer>1024</integer>"
		"<key>diskimage-bundle-type</key><string>com.apple.diskimage.sparsebundle</string>"
		"<key>size</key><integer>2048</integer>"
		"</dict></plist>\n";

	char temp_directory[ 32 ] = "tmp_modi_failures_XXXXXX";
	char band0_path[ 64 ];
	char band1_path[ 64 ];
	char bands_path[ 64 ];
	char plist_path[ 64 ];
	uint8_t band_data[ 2048 ];
	uint8_t read_buffer[ 2048 ];
	modi_test_failing_io_handle_t io_handle;

	libbfio_handle_t *file_io_handle          = NULL;
	libbfio_handle_t *replaced_file_io_handle = NULL;
	libcerror_error_t *error                  = NULL;
	libmodi_handle_t *handle                  = NULL;
	size_t byte_index                         = 0;
	ssize_t read_count                        = 0;
	int has_directory                         = 0;
	int hook_index                            = 0;
	int open_hook_index                       = 0;
	int result                                = 0;
	int test_number                           = 0;

	/* Initialize test
	 */
	for( byte_index = 0;
	     byte_index < 2048;
	     byte_index++ )
	{
		band_data[ byte_index ] = (uint8_t) ( ( byte_index * 7 + 1 ) & 0xff );
	}
	if( mkdtemp(
	     temp_directory ) == NULL )
	{
		goto on_error;
	}
	has_directory = 1;

	narrow_string_snprintf(
	 bands_path,
	 sizeof( bands_path ),
	 "%s/bands",
	 temp_directory );
	narrow_string_snprintf(
	 plist_path,
	 sizeof( plist_path ),
	 "%s/Info.plist",
	 temp_directory );
	narrow_string_snprintf(
	 band0_path,
	 sizeof( band0_path ),
	 "%s/bands/0",
	 temp_directory );
	narrow_string_snprintf(
	 band1_path,
	 sizeof( band1_path ),
	 "%s/bands/1",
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

	result = modi_test_write_file(
	          band0_path,
	          band_data,
	          1024 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = modi_test_write_file(
	          band1_path,
	          &( band_data[ 1024 ] ),
	          1024 );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Close a sparse bundle of which the band data file IO pool (0 and 2) or the file IO
	 * handle (1) that the library created fails to close or be freed
	 */
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		io_handle.failing_function = 0;
		io_handle.offset           = 0;
		io_handle.size             = 1024;
		io_handle.is_open          = 1;

		result = libmodi_handle_initialize(
		          &handle,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libmodi_handle_open(
		          handle,
		          temp_directory,
		          LIBMODI_OPEN_READ,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libmodi_handle_open_band_data_files(
		          handle,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = modi_test_failing_file_io_handle_initialize(
		          &file_io_handle,
		          &io_handle,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( test_number != 1 )
		{
			result = libbfio_pool_remove_handle(
			          ( (libmodi_internal_handle_t *) handle )->band_data_file_io_pool,
			          0,
			          &replaced_file_io_handle,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libbfio_pool_set_handle(
			          ( (libmodi_internal_handle_t *) handle )->band_data_file_io_pool,
			          0,
			          file_io_handle,
			          LIBBFIO_OPEN_READ,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			io_handle.failing_function = ( test_number == 0 ) ? MODI_TEST_FAILING_FUNCTION_CLOSE : MODI_TEST_FAILING_FUNCTION_FREE;
		}
		else
		{
			replaced_file_io_handle = ( (libmodi_internal_handle_t *) handle )->file_io_handle;

			( (libmodi_internal_handle_t *) handle )->file_io_handle = file_io_handle;

			io_handle.failing_function = MODI_TEST_FAILING_FUNCTION_FREE;
		}
		file_io_handle = NULL;

		result = libmodi_handle_close(
		          handle,
		          &error );

		io_handle.failing_function = 0;

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MODI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libbfio_handle_free(
		          &replaced_file_io_handle,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libmodi_handle_free(
		          &handle,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Open a raw image by path
	 */
	for( open_hook_index = 0;
	     open_hook_index < 3;
	     open_hook_index++ )
	{
		hook_index = open_hooks[ open_hook_index ];

		for( test_number = 0;
		     test_number < 2000;
		     test_number++ )
		{
			result = libmodi_handle_initialize(
			          &handle,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			modi_test_handle_set_attempts_before_fail(
			 hook_index,
			 test_number );

			result = libmodi_handle_open(
			          handle,
			          band0_path,
			          LIBMODI_OPEN_READ,
			          &error );

			if( modi_test_handle_has_failed(
			     hook_index ) == 0 )
			{
				modi_test_handle_set_attempts_before_fail(
				 hook_index,
				 -1 );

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
			result = libmodi_handle_free(
			          &handle,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			if( modi_test_handle_has_failed(
			     hook_index ) == 0 )
			{
				break;
			}
		}
	}
	/* Open the band data files of a sparse bundle
	 */
	for( hook_index = 0;
	     hook_index < MODI_TEST_HANDLE_NUMBER_OF_HOOKS;
	     hook_index++ )
	{
		for( test_number = 0;
		     test_number < 2000;
		     test_number++ )
		{
			result = libmodi_handle_initialize(
			          &handle,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libmodi_handle_open(
			          handle,
			          temp_directory,
			          LIBMODI_OPEN_READ,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			modi_test_handle_set_attempts_before_fail(
			 hook_index,
			 test_number );

			read_count = -1;

			result = libmodi_handle_open_band_data_files(
			          handle,
			          &error );

			if( result == 1 )
			{
				read_count = libmodi_handle_read_buffer_at_offset(
				              handle,
				              read_buffer,
				              2048,
				              0,
				              &error );

				if( read_count == 2048 )
				{
					result = libmodi_handle_close(
					          handle,
					          &error );

					result = ( result == 0 ) ? 1 : -1;
				}
				else
				{
					result = -1;
				}
			}
			if( modi_test_handle_has_failed(
			     hook_index ) == 0 )
			{
				modi_test_handle_set_attempts_before_fail(
				 hook_index,
				 -1 );

				MODI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
			if( read_count == 2048 )
			{
				MODI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 memory_compare(
				  read_buffer,
				  band_data,
				  2048 ),
				 0 );
			}
			if( result != 1 )
			{
				MODI_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
			result = libmodi_handle_free(
			          &handle,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			if( modi_test_handle_has_failed(
			     hook_index ) == 0 )
			{
				break;
			}
		}
	}
	unlink(
	 band1_path );
	unlink(
	 band0_path );
	unlink(
	 plist_path );
	rmdir(
	 bands_path );
	rmdir(
	 temp_directory );

	return( 1 );

on_error:
	for( hook_index = 0;
	     hook_index < MODI_TEST_HANDLE_NUMBER_OF_HOOKS;
	     hook_index++ )
	{
		modi_test_handle_set_attempts_before_fail(
		 hook_index,
		 -1 );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
		 NULL );
	}
	if( replaced_file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &replaced_file_io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( has_directory != 0 )
	{
		unlink(
		 band1_path );
		unlink(
		 band0_path );
		unlink(
		 plist_path );
		rmdir(
		 bands_path );
		rmdir(
		 temp_directory );
	}
	return( 0 );
}

#endif /* defined( HAVE_UNISTD_H ) && defined( HAVE_SYS_STAT_H ) && !defined( WINAPI ) */

#endif /* defined( HAVE_MODI_TEST_MEMORY ) && defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) */

#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )

/* Tests the libmodi_internal_handle_set_bands_directory_path function
 * Returns 1 if successful or 0 if not
 */
int modi_test_internal_handle_set_bands_directory_path(
     void )
{
	libcerror_error_t *error        = NULL;
	libmodi_handle_t *handle        = NULL;
	int result                      = 0;

#if defined( HAVE_MODI_TEST_MEMORY )
	int number_of_malloc_fail_tests = 4;
	int test_number                 = 0;
#endif

	/* Initialize test
	 */
	result = libmodi_handle_initialize(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases (including replacing an already set path)
	 */
	result = libmodi_internal_handle_set_bands_directory_path(
	          (libmodi_internal_handle_t *) handle,
	          "test_bundle",
	          11,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_internal_handle_set_bands_directory_path(
	          (libmodi_internal_handle_t *) handle,
	          "test_bundle_2",
	          13,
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
	result = libmodi_internal_handle_set_bands_directory_path(
	          NULL,
	          "test_bundle",
	          11,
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

	result = libmodi_internal_handle_set_bands_directory_path(
	          (libmodi_internal_handle_t *) handle,
	          NULL,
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

	result = libmodi_internal_handle_set_bands_directory_path(
	          (libmodi_internal_handle_t *) handle,
	          "test_bundle",
	          (size_t) SSIZE_MAX + 1,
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

#if defined( HAVE_MODI_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		modi_test_malloc_attempts_before_fail = test_number;

		result = libmodi_internal_handle_set_bands_directory_path(
		          (libmodi_internal_handle_t *) handle,
		          "test_bundle",
		          11,
		          &error );

		if( modi_test_malloc_attempts_before_fail != -1 )
		{
			modi_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			MODI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_MODI_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libmodi_handle_free(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libmodi_internal_handle_set_bands_directory_path_wide function
 * Returns 1 if successful or 0 if not
 */
int modi_test_internal_handle_set_bands_directory_path_wide(
     void )
{
	libcerror_error_t *error        = NULL;
	libmodi_handle_t *handle        = NULL;
	int result                      = 0;

#if defined( HAVE_MODI_TEST_MEMORY )
	int number_of_malloc_fail_tests = 4;
	int test_number                 = 0;
#endif

	/* Initialize test
	 */
	result = libmodi_handle_initialize(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases (including replacing an already set path)
	 */
	result = libmodi_internal_handle_set_bands_directory_path_wide(
	          (libmodi_internal_handle_t *) handle,
	          L"test_bundle",
	          11,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_internal_handle_set_bands_directory_path_wide(
	          (libmodi_internal_handle_t *) handle,
	          L"test_bundle_2",
	          13,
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
	result = libmodi_internal_handle_set_bands_directory_path_wide(
	          NULL,
	          L"test_bundle",
	          11,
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

	result = libmodi_internal_handle_set_bands_directory_path_wide(
	          (libmodi_internal_handle_t *) handle,
	          NULL,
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

	result = libmodi_internal_handle_set_bands_directory_path_wide(
	          (libmodi_internal_handle_t *) handle,
	          L"test_bundle",
	          (size_t) SSIZE_MAX + 1,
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

#if defined( HAVE_MODI_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		modi_test_malloc_attempts_before_fail = test_number;

		result = libmodi_internal_handle_set_bands_directory_path_wide(
		          (libmodi_internal_handle_t *) handle,
		          L"test_bundle",
		          11,
		          &error );

		if( modi_test_malloc_attempts_before_fail != -1 )
		{
			modi_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			MODI_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_MODI_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libmodi_handle_free(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libmodi_internal_handle_open_band_data_file and wide functions
 * Returns 1 if successful or 0 if not
 */
int modi_test_internal_handle_open_band_data_file(
     void )
{
#if defined( HAVE_UNISTD_H ) && defined( HAVE_SYS_STAT_H ) && !defined( __MINGW32__ ) && !defined( _WIN32 )
	char temp_dir[ 64 ];
	char bands_dir[ 128 ];
	char band_file[ 160 ];
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	wchar_t wide_bands_dir[ 128 ];
	size_t char_index                      = 0;
#endif
	FILE *file_stream                      = NULL;
	int dir_created                        = 0;
#endif
	libbfio_pool_t *file_io_pool           = NULL;
	libcerror_error_t *error               = NULL;
	libmodi_handle_t *handle               = NULL;
	libmodi_internal_handle_t *internal    = NULL;
	system_character_t *saved_bands_path   = NULL;
	size_t saved_bands_path_size           = 0;
	int result                             = 0;

#if defined( HAVE_MODI_TEST_MEMORY )
	int number_of_malloc_fail_tests        = 6;
	int test_number                        = 0;
#endif

	/* Initialize test
	 */
	result = libmodi_handle_initialize(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal = (libmodi_internal_handle_t *) handle;
	internal->access_flags = LIBMODI_ACCESS_FLAG_READ;

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          4,
	          0,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_pool",
	 file_io_pool );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test NULL handle error cases
	 */
	result = libmodi_internal_handle_open_band_data_file(
	          NULL,
	          file_io_pool,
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

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libmodi_internal_handle_open_band_data_file_wide(
	          NULL,
	          file_io_pool,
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
#endif

#if defined( HAVE_UNISTD_H ) && defined( HAVE_SYS_STAT_H ) && !defined( __MINGW32__ ) && !defined( _WIN32 )
	narrow_string_snprintf(
	 temp_dir,
	 sizeof( temp_dir ),
	 "tmp_modi_band_%d",
	 (int) getpid() );

	if( mkdir(
	     temp_dir,
	     0755 ) == 0 )
	{
		dir_created = 1;

		narrow_string_snprintf(
		 bands_dir,
		 sizeof( bands_dir ),
		 "%s/bands",
		 temp_dir );

		mkdir(
		 bands_dir,
		 0755 );

		narrow_string_snprintf(
		 band_file,
		 sizeof( band_file ),
		 "%s/0",
		 bands_dir );

		file_stream = file_stream_open(
		               band_file,
		               FILE_STREAM_BINARY_OPEN_WRITE );

		if( file_stream != NULL )
		{
			file_stream_write(
			 file_stream,
			 "banddata",
			 8 );

			file_stream_close(
			 file_stream );

			file_stream = NULL;
		}
		result = libmodi_internal_handle_set_bands_directory_path(
		          internal,
		          temp_dir,
		          narrow_string_length(
		           temp_dir ),
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test existing band 0 and non-existing band 1 (narrow)
		 */
		result = libmodi_internal_handle_open_band_data_file(
		          internal,
		          file_io_pool,
		          0,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libmodi_internal_handle_open_band_data_file(
		          internal,
		          file_io_pool,
		          1,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test invalid pool error case (narrow)
		 */
		result = libmodi_internal_handle_open_band_data_file(
		          internal,
		          NULL,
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

#if defined( HAVE_MODI_TEST_MEMORY )
		for( test_number = 0;
		     test_number < number_of_malloc_fail_tests;
		     test_number++ )
		{
			modi_test_malloc_attempts_before_fail = test_number;

			result = libmodi_internal_handle_open_band_data_file(
			          internal,
			          file_io_pool,
			          0,
			          &error );

			if( modi_test_malloc_attempts_before_fail != -1 )
			{
				modi_test_malloc_attempts_before_fail = -1;
			}
			else
			{
				MODI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 -1 );

				MODI_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
		}
#endif /* defined( HAVE_MODI_TEST_MEMORY ) */

#if defined( HAVE_WIDE_CHARACTER_TYPE )
		for( char_index = 0;
		     bands_dir[ char_index ] != 0;
		     char_index++ )
		{
			if( bands_dir[ char_index ] == '/' )
			{
				wide_bands_dir[ char_index ] = (wchar_t) LIBCPATH_SEPARATOR;
			}
			else
			{
				wide_bands_dir[ char_index ] = (wchar_t) bands_dir[ char_index ];
			}
		}
		wide_bands_dir[ char_index ] = 0;

		saved_bands_path      = internal->bands_directory_path;
		saved_bands_path_size = internal->bands_directory_path_size;

		internal->bands_directory_path      = (system_character_t *) wide_bands_dir;
		internal->bands_directory_path_size = char_index + 1;

		/* Reset pool for wide tests
		 */
		result = libbfio_pool_free(
		          &file_io_pool,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_pool_initialize(
		          &file_io_pool,
		          4,
		          0,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test existing band 0 and non-existing band 1 (wide)
		 */
		result = libmodi_internal_handle_open_band_data_file_wide(
		          internal,
		          file_io_pool,
		          0,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libmodi_internal_handle_open_band_data_file_wide(
		          internal,
		          file_io_pool,
		          1,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test invalid pool error case (wide)
		 */
		result = libmodi_internal_handle_open_band_data_file_wide(
		          internal,
		          NULL,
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

#if defined( HAVE_MODI_TEST_MEMORY )
		for( test_number = 0;
		     test_number < number_of_malloc_fail_tests;
		     test_number++ )
		{
			modi_test_malloc_attempts_before_fail = test_number;

			result = libmodi_internal_handle_open_band_data_file_wide(
			          internal,
			          file_io_pool,
			          0,
			          &error );

			if( modi_test_malloc_attempts_before_fail != -1 )
			{
				modi_test_malloc_attempts_before_fail = -1;
			}
			else
			{
				MODI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 -1 );

				MODI_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
		}
#endif /* defined( HAVE_MODI_TEST_MEMORY ) */

		internal->bands_directory_path      = saved_bands_path;
		internal->bands_directory_path_size = saved_bands_path_size;
		saved_bands_path                    = NULL;
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		result = libbfio_pool_close_all(
		          file_io_pool,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		unlink(
		 band_file );
		rmdir(
		 bands_dir );
		rmdir(
		 temp_dir );

		dir_created = 0;
	}
#endif /* defined( HAVE_UNISTD_H ) && defined( HAVE_SYS_STAT_H ) && !defined( __MINGW32__ ) && !defined( _WIN32 ) */

	/* Clean up
	 */
	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "file_io_pool",
	 file_io_pool );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_free(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( saved_bands_path != NULL )
	{
		internal->bands_directory_path      = saved_bands_path;
		internal->bands_directory_path_size = saved_bands_path_size;
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
#if defined( HAVE_UNISTD_H ) && defined( HAVE_SYS_STAT_H ) && !defined( __MINGW32__ ) && !defined( _WIN32 )
	if( dir_created != 0 )
	{
		unlink(
		 band_file );
		rmdir(
		 bands_dir );
		rmdir(
		 temp_dir );
	}
#endif
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests internal open_read and band_data_files error paths
 * Returns 1 if successful or 0 if not
 */
int modi_test_internal_handle_open_read_errors(
     void )
{
	uint8_t dummy_data[ 64 ];

	libbfio_handle_t *file_io_handle    = NULL;
	libbfio_pool_t *file_io_pool        = NULL;
	libcerror_error_t *error            = NULL;
	libmodi_handle_t *handle            = NULL;
	libmodi_internal_handle_t *internal = NULL;
	libmodi_io_handle_t *saved_io       = NULL;
	void *memset_result                 = NULL;
	size64_t media_size                 = 0;
	int image_type                      = 0;
	int result                          = 0;

#if defined( HAVE_MODI_TEST_MEMORY )
	int number_of_malloc_fail_tests     = 10;
	int test_number                     = 0;
#endif

	/* Initialize test
	 */
	memset_result = memory_set(
	                 dummy_data,
	                 0,
	                 64 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libmodi_handle_initialize(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NOT_NULL(
	 "handle",
	 handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	internal = (libmodi_internal_handle_t *) handle;

	result = modi_test_open_file_io_handle(
	          &file_io_handle,
	          dummy_data,
	          64,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_pool_initialize(
	          &file_io_pool,
	          1,
	          0,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test NULL handle on internal open_read functions
	 */
	result = libmodi_internal_handle_open_read(
	          NULL,
	          file_io_handle,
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

	result = libmodi_internal_handle_open_read(
	          internal,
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

	result = libmodi_internal_handle_open_read_sparse_bundle(
	          NULL,
	          file_io_handle,
	          64,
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

	result = libmodi_internal_handle_open_read_sparse_bundle(
	          internal,
	          NULL,
	          64,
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

	result = libmodi_internal_handle_open_read_sparse_image(
	          NULL,
	          file_io_handle,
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

	result = libmodi_internal_handle_open_read_sparse_image(
	          internal,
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

	result = libmodi_internal_handle_open_read_udif_image(
	          NULL,
	          file_io_handle,
	          64,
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

	result = libmodi_internal_handle_open_read_udif_image(
	          internal,
	          NULL,
	          64,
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

	/* Test open_band_data_files and file_io_pool error paths
	 */
	result = libmodi_handle_open_band_data_files(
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

	result = libmodi_handle_open_band_data_files(
	          handle,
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

	/* Test write access flag, missing number_of_bands, already-set pool, and malloc failures
	 */
	internal->access_flags = LIBMODI_ACCESS_FLAG_WRITE;

	result = libmodi_handle_open_band_data_files(
	          handle,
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

	internal->access_flags           = LIBMODI_ACCESS_FLAG_READ;
	internal->io_handle->image_type  = LIBMODI_IMAGE_TYPE_SPARSE_BUNDLE;
	internal->io_handle->number_of_bands = 0;

	result = libmodi_handle_open_band_data_files(
	          handle,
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

	result = libmodi_handle_open_band_data_files_file_io_pool(
	          handle,
	          file_io_pool,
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

	internal->io_handle->number_of_bands = 1;
	internal->band_data_file_io_pool     = file_io_pool;

	result = libmodi_handle_open_band_data_files(
	          handle,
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

	result = libmodi_handle_open_band_data_files_file_io_pool(
	          handle,
	          file_io_pool,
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

	internal->band_data_file_io_pool = NULL;

#if defined( HAVE_MODI_TEST_MEMORY )
	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		modi_test_malloc_attempts_before_fail = test_number;

		result = libmodi_handle_open_band_data_files(
		          handle,
		          &error );

		modi_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
#endif
	internal->io_handle->image_type      = LIBMODI_IMAGE_TYPE_UNKNOWN;
	internal->io_handle->number_of_bands = 0;
	internal->access_flags               = 0;

	/* Test missing io_handle error paths
	 */
	saved_io            = internal->io_handle;
	internal->io_handle = NULL;

	result = libmodi_handle_get_media_size(
	          handle,
	          &media_size,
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

	result = libmodi_handle_get_image_type(
	          handle,
	          &image_type,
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

	internal->access_flags = LIBMODI_ACCESS_FLAG_READ;

	result = libmodi_handle_open_band_data_files(
	          handle,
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

	internal->access_flags = 0;
	internal->io_handle    = saved_io;
	saved_io               = NULL;

	/* Test set_band_data_files_path with valid values and malloc failure
	 */
	result = libmodi_handle_set_band_data_files_path(
	          handle,
	          "bands",
	          5,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libmodi_handle_set_band_data_files_path_wide(
	          handle,
	          L"bands",
	          5,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif
#if defined( HAVE_MODI_TEST_MEMORY )
	modi_test_malloc_attempts_before_fail = 0;

	result = libmodi_handle_set_band_data_files_path(
	          handle,
	          "bands",
	          5,
	          &error );

	if( modi_test_malloc_attempts_before_fail != -1 )
	{
		modi_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MODI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	modi_test_malloc_attempts_before_fail = 0;

	result = libmodi_handle_set_band_data_files_path_wide(
	          handle,
	          L"bands",
	          5,
	          &error );

	if( modi_test_malloc_attempts_before_fail != -1 )
	{
		modi_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MODI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

#endif /* defined( HAVE_MODI_TEST_MEMORY ) */

	result = libmodi_handle_open_band_data_files_file_io_pool(
	          NULL,
	          file_io_pool,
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

	result = libmodi_handle_open_band_data_files_file_io_pool(
	          handle,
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

	result = libmodi_handle_open_band_data_files_file_io_pool(
	          handle,
	          file_io_pool,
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

	result = libmodi_internal_handle_open_band_data_files_file_io_pool(
	          NULL,
	          file_io_pool,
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

	result = libmodi_internal_handle_open_band_data_files_file_io_pool(
	          internal,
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

	result = libmodi_internal_handle_open_band_data_files_file_io_pool(
	          internal,
	          file_io_pool,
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

	/* Test set_band_data_files_path error cases
	 */
	result = libmodi_handle_set_band_data_files_path(
	          NULL,
	          "bands",
	          5,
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

	result = libmodi_handle_set_band_data_files_path(
	          handle,
	          NULL,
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

	result = libmodi_handle_set_band_data_files_path(
	          handle,
	          "bands",
	          (size_t) SSIZE_MAX + 1,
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

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libmodi_handle_set_band_data_files_path_wide(
	          NULL,
	          L"bands",
	          5,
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

	result = libmodi_handle_set_band_data_files_path_wide(
	          handle,
	          NULL,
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

	result = libmodi_handle_set_band_data_files_path_wide(
	          handle,
	          L"bands",
	          (size_t) SSIZE_MAX + 1,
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
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Test libmodi_handle_open_wide with non-existing file and malloc fail
	 */
#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libmodi_handle_open_wide(
	          handle,
	          L"non_existing_modi_test_file.dmg",
	          LIBMODI_OPEN_READ,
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

#if defined( HAVE_MODI_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		modi_test_malloc_attempts_before_fail = test_number;

		result = libmodi_handle_open_wide(
		          handle,
		          L"non_existing_modi_test_file.dmg",
		          LIBMODI_OPEN_READ,
		          &error );

		modi_test_malloc_attempts_before_fail = -1;

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		MODI_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		modi_test_malloc_attempts_before_fail = test_number;

		result = libmodi_internal_handle_open_read_sparse_bundle(
		          internal,
		          file_io_handle,
		          64,
		          &error );

		modi_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		modi_test_malloc_attempts_before_fail = test_number;

		result = libmodi_internal_handle_open_read_sparse_image(
		          internal,
		          file_io_handle,
		          &error );

		modi_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < 4;
	     test_number++ )
	{
		modi_test_malloc_attempts_before_fail = test_number;

		result = libmodi_internal_handle_open_read_udif_image(
		          internal,
		          file_io_handle,
		          64,
		          &error );

		modi_test_malloc_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_MODI_TEST_MEMORY ) */
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Clean up
	 */
	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "file_io_pool",
	 file_io_pool );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = modi_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	MODI_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	MODI_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmodi_handle_free(
	          &handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	MODI_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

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
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT ) */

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
	libbfio_handle_t *file_io_handle     = NULL;
	libcdirectory_directory_t *directory = NULL;
	libcerror_error_t *error             = NULL;
	libmodi_handle_t *handle             = NULL;
	system_character_t *info_plist_path  = NULL;
	system_character_t *source           = NULL;
	system_integer_t option              = 0;
	size_t info_plist_path_size          = 0;
	size_t string_length                 = 0;
	int is_directory                     = 0;
	int result                           = 0;

	while( ( option = modi_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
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
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( MODI_TEST_HANDLE_VERBOSE )
	libmodi_notify_set_verbose(
	 1 );
	libmodi_notify_set_stream(
	 stderr,
	 NULL );
#endif

#if defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_LIBINTL_H )

	MODI_TEST_RUN(
	 "libmodi_handle_initialize",
	 modi_test_handle_initialize_i18n_failure );

#endif

	MODI_TEST_RUN(
	 "libmodi_handle_initialize",
	 modi_test_handle_initialize );

	MODI_TEST_RUN(
	 "libmodi_handle_free",
	 modi_test_handle_free );

	MODI_TEST_RUN(
	 "libmodi_handle_synthetic_raw",
	 modi_test_handle_synthetic_raw );

	MODI_TEST_RUN(
	 "libmodi_handle_synthetic_sparse_image",
	 modi_test_handle_synthetic_sparse_image );

	MODI_TEST_RUN(
	 "libmodi_handle_synthetic_sparse_bundle",
	 modi_test_handle_synthetic_sparse_bundle );

	MODI_TEST_RUN(
	 "libmodi_handle_synthetic_udif",
	 modi_test_handle_synthetic_udif );

#if defined( HAVE_MODI_TEST_MEMORY ) && defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) && !defined( WINAPI )

	MODI_TEST_RUN(
	 "libmodi_handle_function_failures",
	 modi_test_handle_function_failures );

	MODI_TEST_RUN(
	 "libmodi_handle_function_failures_free",
	 modi_test_handle_function_failures_free );

	MODI_TEST_RUN(
	 "libmodi_handle_function_failures_other",
	 modi_test_handle_function_failures_other );

#if defined( HAVE_UNISTD_H ) && defined( HAVE_SYS_STAT_H ) && !defined( WINAPI )

	MODI_TEST_RUN(
	 "libmodi_handle_function_failures_path",
	 modi_test_handle_function_failures_path );

#endif

#endif

#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )

	MODI_TEST_RUN(
	 "libmodi_internal_handle_set_bands_directory_path",
	 modi_test_internal_handle_set_bands_directory_path );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	MODI_TEST_RUN(
	 "libmodi_internal_handle_set_bands_directory_path_wide",
	 modi_test_internal_handle_set_bands_directory_path_wide );

#endif

	MODI_TEST_RUN(
	 "libmodi_internal_handle_open_band_data_file",
	 modi_test_internal_handle_open_band_data_file );

	MODI_TEST_RUN(
	 "libmodi_internal_handle_open_read_errors",
	 modi_test_internal_handle_open_read_errors );

	MODI_TEST_RUN(
	 "libmodi_handle_unexpected_internal_values",
	 modi_test_handle_unexpected_internal_values );

	MODI_TEST_RUN(
	 "libmodi_handle_failing_file_io_handle",
	 modi_test_handle_failing_file_io_handle );

	MODI_TEST_RUN(
	 "libmodi_handle_close",
	 modi_test_handle_close_data_handle_failure );

#endif /* defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT ) */

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		result = libcdirectory_directory_initialize(
		          &directory,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        MODI_TEST_ASSERT_IS_NOT_NULL(
	         "directory",
	         directory );

	        MODI_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		is_directory = libcdirectory_directory_open_wide(
		                directory,
		                source,
		                NULL );
#else
		is_directory = libcdirectory_directory_open(
		                directory,
		                source,
		                NULL );
#endif

		result = libcdirectory_directory_free(
		          &directory,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NULL(
	         "directory",
	         directory );

	        MODI_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        MODI_TEST_ASSERT_IS_NOT_NULL(
	         "file_io_handle",
	         file_io_handle );

	        MODI_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		string_length = system_string_length(
		                 source );

		if( is_directory == 1 )
		{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
			result = libcpath_path_join_wide(
			          &info_plist_path,
			          &info_plist_path_size,
			          source,
			          string_length,
			          L"Info.plist",
			          10,
			          &error );
#else
			result = libcpath_path_join(
			          &info_plist_path,
			          &info_plist_path_size,
			          source,
			          string_length,
			          "Info.plist",
			          10,
			          &error );
#endif

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

		        MODI_TEST_ASSERT_IS_NOT_NULL(
		         "info_plist_path",
		         info_plist_path );

		        MODI_TEST_ASSERT_IS_NULL(
		         "error",
		         error );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
			result = libbfio_file_set_name_wide(
			          file_io_handle,
			          info_plist_path,
			          info_plist_path_size - 1,
			          &error );
#else
			result = libbfio_file_set_name(
			          file_io_handle,
			          info_plist_path,
			          info_plist_path_size - 1,
			          &error );
#endif
		}
		else
		{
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
		}
		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	        MODI_TEST_ASSERT_IS_NULL(
	         "error",
	         error );

		if( info_plist_path != NULL )
		{
			memory_free(
			 info_plist_path );

			info_plist_path = NULL;
		}
		MODI_TEST_RUN_WITH_ARGS(
		 "libmodi_handle_open",
		 modi_test_handle_open,
		 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		MODI_TEST_RUN_WITH_ARGS(
		 "libmodi_handle_open_wide",
		 modi_test_handle_open_wide,
		 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		MODI_TEST_RUN_WITH_ARGS(
		 "libmodi_handle_open_file_io_handle",
		 modi_test_handle_open_file_io_handle,
		 source );

		MODI_TEST_RUN(
		 "libmodi_handle_close",
		 modi_test_handle_close );

		MODI_TEST_RUN_WITH_ARGS(
		 "libmodi_handle_open_close",
		 modi_test_handle_open_close,
		 source );

		/* Initialize handle for tests
		 */
		result = modi_test_handle_open_source(
		          &handle,
		          source,
		          file_io_handle,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NOT_NULL(
		 "handle",
		 handle );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		MODI_TEST_RUN_WITH_ARGS(
		 "libmodi_handle_signal_abort",
		 modi_test_handle_signal_abort,
		 handle );

		MODI_TEST_RUN_WITH_ARGS(
		 "libmodi_handle_read_buffer",
		 modi_test_handle_read_buffer,
		 handle );

		MODI_TEST_RUN_WITH_ARGS(
		 "libmodi_handle_read_buffer_at_offset",
		 modi_test_handle_read_buffer_at_offset,
		 handle );

		MODI_TEST_RUN_WITH_ARGS(
		 "libmodi_handle_seek_offset",
		 modi_test_handle_seek_offset,
		 handle );

		MODI_TEST_RUN_WITH_ARGS(
		 "libmodi_handle_get_offset",
		 modi_test_handle_get_offset,
		 handle );

		MODI_TEST_RUN_WITH_ARGS(
		 "libmodi_handle_get_media_size",
		 modi_test_handle_get_media_size,
		 handle );

		/* Clean up
		 */
		result = modi_test_handle_close_source(
		          &handle,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		MODI_TEST_ASSERT_IS_NULL(
		 "handle",
		 handle );

		MODI_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_IS_NULL(
	         "file_io_handle",
	         file_io_handle );

	        MODI_TEST_ASSERT_IS_NULL(
	         "error",
	         error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libmodi_handle_free(
		 &handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( info_plist_path != NULL )
	{
		memory_free(
		 info_plist_path );
	}
	if( directory != NULL )
	{
		libcdirectory_directory_free(
		 &directory,
		 NULL );
	}
	return( EXIT_FAILURE );
}

