/*
 * Tools modiinfo functions test program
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

#if !defined( WINAPI )
#include <unistd.h>
#endif

#include "modi_test_function_hooks.h"
#include "modi_test_functions.h"
#include "modi_test_libcerror.h"
#include "modi_test_libmodi.h"
#include "modi_test_macros.h"
#include "modi_test_memory.h"
#include "modi_test_unused.h"

#include "../libmodi/libmodi_handle.h"

#include "../moditools/info_handle.h"
#include "../moditools/moditools_signal.h"

/* The main program of modiinfo is compiled as modiinfo_main
 */
#undef main
#undef wmain

#if !defined( WINAPI )
#define MODI_TEST_TOOLS_MODIINFO	1
#endif

extern info_handle_t *modiinfo_info_handle;
extern int modiinfo_abort;

extern \
void modiinfo_signal_handler(
      moditools_signal_t signal );

extern \
int modiinfo_main(
     int argc,
     char * const argv[] );

#if defined( MODI_TEST_TOOLS_MODIINFO )

#define MODI_TEST_TOOLS_MODIINFO_IMAGE	"modi_test_tools_modiinfo.raw"
#define MODI_TEST_TOOLS_MODIINFO_LOG	"modi_test_tools_modiinfo.output"

/* Runs modiinfo with up to 2 arguments and reads its output
 * Returns the exit status of modiinfo or -1 on error
 */
int modi_test_tools_modiinfo_run(
     const char *argument1,
     const char *argument2,
     char *output,
     size_t output_size )
{
	char *arguments[ 4 ];

	int saved_descriptors[ 2 ];

	int number_of_arguments = 1;
	int result              = 0;

	arguments[ 0 ] = "modiinfo";

	if( argument1 != NULL )
	{
		arguments[ number_of_arguments++ ] = (char *) argument1;
	}
	if( argument2 != NULL )
	{
		arguments[ number_of_arguments++ ] = (char *) argument2;
	}
	arguments[ number_of_arguments ] = NULL;

	/* Restart the parsing of the arguments
	 */
	optind = 1;

	if( modi_test_redirect_output(
	     MODI_TEST_TOOLS_MODIINFO_LOG,
	     saved_descriptors ) != 1 )
	{
		return( -1 );
	}
	result = modiinfo_main(
	          number_of_arguments,
	          arguments );

	if( modi_test_restore_output(
	     saved_descriptors,
	     MODI_TEST_TOOLS_MODIINFO_LOG,
	     output,
	     output_size ) != 1 )
	{
		return( -1 );
	}
	return( result );
}

/* Creates the raw image used by the tests
 * Returns 1 if successful or -1 on error
 */
int modi_test_tools_modiinfo_create_image(
     void )
{
	uint8_t data[ 1024 ];

	if( memory_set(
	     data,
	     0,
	     1024 ) == NULL )
	{
		return( -1 );
	}
	return( modi_test_write_file(
	         MODI_TEST_TOOLS_MODIINFO_IMAGE,
	         data,
	         1024 ) );
}

/* Tests the modiinfo main function
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_modiinfo_main(
     void )
{
	const char *arguments[ 7 ][ 2 ] = {
		{ "-h", NULL },
		{ "-V", NULL },
		{ "-Z", NULL },
		{ NULL, NULL },
		{ "modi_test_missing_image", NULL },
		{ MODI_TEST_TOOLS_MODIINFO_IMAGE, NULL },
		{ "-v", MODI_TEST_TOOLS_MODIINFO_IMAGE } };

	const char *expected_output[ 7 ] = {
		"Use modiinfo",
		"Copyright",
		"Invalid argument: ",
		"Missing source image.",
		"Unable to open source image.",
		"(1024 bytes)",
		"(1024 bytes)" };

	int expected_results[ 7 ] = {
		EXIT_SUCCESS, EXIT_SUCCESS, EXIT_FAILURE, EXIT_FAILURE, EXIT_FAILURE, EXIT_SUCCESS, EXIT_SUCCESS };

	char output[ 8192 ];

	int result     = 0;
	int test_index = 0;

	result = modi_test_tools_modiinfo_create_image();

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_index = 0;
	     test_index < 7;
	     test_index++ )
	{
		result = modi_test_tools_modiinfo_run(
		          arguments[ test_index ][ 0 ],
		          arguments[ test_index ][ 1 ],
		          output,
		          sizeof( output ) );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 expected_results[ test_index ] );

		result = modi_test_output_contains(
		          output,
		          expected_output[ test_index ] );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* The info handle is freed by the program
		 */
		MODI_TEST_ASSERT_IS_NULL(
		 "modiinfo_info_handle",
		 modiinfo_info_handle );
	}
	remove(
	 MODI_TEST_TOOLS_MODIINFO_IMAGE );

	return( 1 );

on_error:
	remove(
	 MODI_TEST_TOOLS_MODIINFO_IMAGE );

	return( 0 );
}

#if defined( HAVE_MODI_TEST_MEMORY ) && defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H )

/* Tests the modiinfo main function with failing functions
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_modiinfo_main_function_failures(
     void )
{
	int *attempts_before_fail[ 4 ] = {
		&modi_test_setvbuf_attempts_before_fail,
		&modi_test_malloc_attempts_before_fail,
		&modi_test_pthread_rwlock_rdlock_attempts_before_fail,
		&modi_test_pthread_rwlock_destroy_attempts_before_fail };

	char output[ 8192 ];

	int has_failed  = 0;
	int hook_index  = 0;
	int result      = 0;
	int test_number = 0;

	result = modi_test_tools_modiinfo_create_image();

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
			*( attempts_before_fail[ hook_index ] ) = test_number;

			result = modi_test_tools_modiinfo_run(
			          MODI_TEST_TOOLS_MODIINFO_IMAGE,
			          NULL,
			          output,
			          sizeof( output ) );

			has_failed = (int) ( *( attempts_before_fail[ hook_index ] ) == -1 );

			*( attempts_before_fail[ hook_index ] ) = -1;

			MODI_TEST_ASSERT_NOT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			if( ( has_failed == 0 )
			 || ( result == EXIT_SUCCESS ) )
			{
				/* A successful run must print the media size
				 */
				MODI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 EXIT_SUCCESS );

				result = modi_test_output_contains(
				          output,
				          "Media size:" );

				MODI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
			else
			{
				/* A failure is reported
				 */
				result = modi_test_output_contains(
				          output,
				          "Unable to " );

				MODI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
			MODI_TEST_ASSERT_IS_NULL(
			 "modiinfo_info_handle",
			 modiinfo_info_handle );

			if( has_failed == 0 )
			{
				break;
			}
		}
	}
	remove(
	 MODI_TEST_TOOLS_MODIINFO_IMAGE );

	return( 1 );

on_error:
	for( hook_index = 0;
	     hook_index < 4;
	     hook_index++ )
	{
		*( attempts_before_fail[ hook_index ] ) = -1;
	}
	remove(
	 MODI_TEST_TOOLS_MODIINFO_IMAGE );

	return( 0 );
}

#endif /* defined( HAVE_MODI_TEST_MEMORY ) && defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H ) */

/* Tests the modiinfo_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_modiinfo_signal_handler(
     void )
{
	char output[ 8192 ];

	int saved_descriptors[ 2 ];

	libcerror_error_t *error       = NULL;
	libmodi_io_handle_t *io_handle = NULL;
	int result                     = 0;
	int saved_stdin                = -1;
	int test_index                 = 0;

	saved_stdin = dup(
	               0 );

	/* Test without and with an info handle, with an info handle that fails to abort
	 * and with stdin already closed
	 */
	for( test_index = 0;
	     test_index < 4;
	     test_index++ )
	{
		if( test_index == 1 )
		{
			result = info_handle_initialize(
			          &modiinfo_info_handle,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )
		if( test_index == 2 )
		{
			io_handle = ( (libmodi_internal_handle_t *) modiinfo_info_handle->input )->io_handle;

			( (libmodi_internal_handle_t *) modiinfo_info_handle->input )->io_handle = NULL;
		}
#endif
		modiinfo_abort = 0;

		result = modi_test_redirect_output(
		          MODI_TEST_TOOLS_MODIINFO_LOG,
		          saved_descriptors );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( test_index == 3 )
		{
			close(
			 0 );
		}
		modiinfo_signal_handler(
		 0 );

		result = modi_test_restore_output(
		          saved_descriptors,
		          MODI_TEST_TOOLS_MODIINFO_LOG,
		          output,
		          sizeof( output ) );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "modiinfo_abort",
		 modiinfo_abort,
		 1 );

#if defined( __GNUC__ ) && !defined( LIBMODI_DLL_IMPORT )
		result = modi_test_output_contains(
		          output,
		          "unable to signal info handle to abort." );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 ( ( test_index == 2 ) ? 1 : 0 ) );

		if( io_handle != NULL )
		{
			( (libmodi_internal_handle_t *) modiinfo_info_handle->input )->io_handle = io_handle;

			io_handle = NULL;
		}
#endif
		result = modi_test_output_contains(
		          output,
		          "unable to close stdin." );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 ( ( ( test_index == 3 ) || ( saved_stdin == -1 ) ) ? 1 : 0 ) );

		if( saved_stdin != -1 )
		{
			dup2(
			 saved_stdin,
			 0 );
		}
	}
	result = info_handle_free(
	          &modiinfo_info_handle,
	          &error );

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( saved_stdin != -1 )
	{
		close(
		 saved_stdin );
	}
	return( 1 );

on_error:
	if( saved_stdin != -1 )
	{
		dup2(
		 saved_stdin,
		 0 );
		close(
		 saved_stdin );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		( (libmodi_internal_handle_t *) modiinfo_info_handle->input )->io_handle = io_handle;
	}
	if( modiinfo_info_handle != NULL )
	{
		info_handle_free(
		 &modiinfo_info_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( MODI_TEST_TOOLS_MODIINFO ) */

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

#if defined( MODI_TEST_TOOLS_MODIINFO )

	MODI_TEST_RUN(
	 "modiinfo_main",
	 modi_test_tools_modiinfo_main );

#if defined( HAVE_MODI_TEST_MEMORY ) && defined( MODI_TEST_FUNCTION_HOOKS ) && defined( HAVE_PTHREAD_H )

	MODI_TEST_RUN(
	 "modiinfo_main",
	 modi_test_tools_modiinfo_main_function_failures );

#endif

	MODI_TEST_RUN(
	 "modiinfo_signal_handler",
	 modi_test_tools_modiinfo_signal_handler );

#endif /* defined( MODI_TEST_TOOLS_MODIINFO ) */

	return( EXIT_SUCCESS );

#if defined( MODI_TEST_TOOLS_MODIINFO )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( MODI_TEST_TOOLS_MODIINFO ) */
}

