/*
 * Tools modimount functions test program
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

#include "../moditools/moditools_signal.h"
#include "../moditools/mount_file_system.h"
#include "../moditools/mount_fuse.h"
#include "../moditools/mount_handle.h"

/* The main program of modimount is compiled as modimount_main
 */
#undef main
#undef wmain

/* The libfuse functions are replaced by the functions in this program, so that
 * no file system is mounted. This is not possible with libfuse 3.17 and later,
 * where fuse_new is an inline function
 */
#if defined( HAVE_LIBFUSE3 ) && !defined( HAVE_LIBFUSE ) && !defined( WINAPI ) && !defined( __APPLE__ )
#if ( FUSE_MAJOR_VERSION == 3 ) && ( FUSE_MINOR_VERSION < 17 )
#define MODI_TEST_TOOLS_MODIMOUNT	1
#endif
#endif

extern mount_handle_t *modimount_mount_handle;
extern int modimount_abort;

extern \
void modimount_signal_handler(
      moditools_signal_t signal );

extern \
int modimount_main(
     int argc,
     char * const argv[] );

#if defined( MODI_TEST_TOOLS_MODIMOUNT )

#define MODI_TEST_TOOLS_MODIMOUNT_IMAGE	"modi_test_tools_modimount.raw"
#define MODI_TEST_TOOLS_MODIMOUNT_LOG	"modi_test_tools_modimount.output"

int modi_test_fuse_number_of_arguments     = 0;
int modi_test_fuse_number_of_unmount_calls = 0;
int modi_test_fuse_operations_are_set      = 0;
char modi_test_fuse_mount_point[ 32 ];
char modi_test_fuse_extended_options[ 32 ];

/* Counts the arguments and stores the extended options
 * Returns 0
 */
int fuse_opt_add_arg(
     struct fuse_args *arguments MODI_TEST_ATTRIBUTE_UNUSED,
     const char *argument )
{
	MODI_TEST_UNREFERENCED_PARAMETER( arguments )

	/* The third argument contains the extended options
	 */
	if( modi_test_fuse_number_of_arguments == 2 )
	{
		narrow_string_snprintf(
		 modi_test_fuse_extended_options,
		 32,
		 "%s",
		 argument );
	}
	modi_test_fuse_number_of_arguments++;

	return( 0 );
}

/* Does nothing since the arguments are not stored
 */
void fuse_opt_free_args(
      struct fuse_args *arguments MODI_TEST_ATTRIBUTE_UNUSED )
{
	MODI_TEST_UNREFERENCED_PARAMETER( arguments )
}

/* Determines if all the operations are set
 * Returns a value that represents the fuse handle
 */
struct fuse *fuse_new(
              struct fuse_args *arguments MODI_TEST_ATTRIBUTE_UNUSED,
              const struct fuse_operations *operations,
              size_t operations_size MODI_TEST_ATTRIBUTE_UNUSED,
              void *private_data MODI_TEST_ATTRIBUTE_UNUSED )
{
	MODI_TEST_UNREFERENCED_PARAMETER( arguments )
	MODI_TEST_UNREFERENCED_PARAMETER( operations_size )
	MODI_TEST_UNREFERENCED_PARAMETER( private_data )

	modi_test_fuse_operations_are_set = (int) ( ( operations->open == &mount_fuse_open )
	                                  && ( operations->read == &mount_fuse_read )
	                                  && ( operations->release == &mount_fuse_release )
	                                  && ( operations->opendir == &mount_fuse_opendir )
	                                  && ( operations->readdir == &mount_fuse_readdir )
	                                  && ( operations->releasedir == &mount_fuse_releasedir )
	                                  && ( operations->getattr == &mount_fuse_getattr )
	                                  && ( operations->destroy == &mount_fuse_destroy ) );

	return( (struct fuse *) &modi_test_fuse_number_of_arguments );
}

/* Stores the mount point
 * Returns 0
 */
int fuse_mount(
     struct fuse *fuse_handle MODI_TEST_ATTRIBUTE_UNUSED,
     const char *mount_point )
{
	MODI_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	narrow_string_snprintf(
	 modi_test_fuse_mount_point,
	 32,
	 "%s",
	 mount_point );

	return( 0 );
}

/* Keeps the program in the foreground
 * Returns 0
 */
int fuse_daemonize(
     int foreground MODI_TEST_ATTRIBUTE_UNUSED )
{
	MODI_TEST_UNREFERENCED_PARAMETER( foreground )

	return( 0 );
}

/* Ends the loop without handling requests
 * Returns 0
 */
int fuse_loop(
     struct fuse *fuse_handle MODI_TEST_ATTRIBUTE_UNUSED )
{
	MODI_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	return( 0 );
}

/* Counts the number of calls
 */
void fuse_unmount(
      struct fuse *fuse_handle MODI_TEST_ATTRIBUTE_UNUSED )
{
	MODI_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	modi_test_fuse_number_of_unmount_calls++;
}

/* Does nothing since the fuse handle is not allocated
 */
void fuse_destroy(
      struct fuse *fuse_handle MODI_TEST_ATTRIBUTE_UNUSED )
{
	MODI_TEST_UNREFERENCED_PARAMETER( fuse_handle )
}

/* Closes and frees the mount handle that modimount leaves for the fuse destroy function
 */
void modi_test_tools_modimount_free_mount_handle(
      void )
{
	if( modimount_mount_handle != NULL )
	{
		mount_handle_close(
		 modimount_mount_handle,
		 NULL );
		mount_handle_free(
		 &modimount_mount_handle,
		 NULL );
	}
}

/* Runs modimount with up to 4 arguments and reads its output
 * Returns the exit status of modimount or -1 on error
 */
int modi_test_tools_modimount_run(
     const char *test_arguments[ 4 ],
     char *output,
     size_t output_size )
{
	char *arguments[ 6 ];

	int saved_descriptors[ 2 ];

	int argument_index      = 0;
	int number_of_arguments = 1;
	int result              = 0;

	arguments[ 0 ] = "modimount";

	for( argument_index = 0;
	     argument_index < 4;
	     argument_index++ )
	{
		if( test_arguments[ argument_index ] != NULL )
		{
			arguments[ number_of_arguments++ ] = (char *) test_arguments[ argument_index ];
		}
	}
	arguments[ number_of_arguments ] = NULL;

	modi_test_fuse_number_of_arguments     = 0;
	modi_test_fuse_number_of_unmount_calls = 0;

	/* Restart the parsing of the arguments
	 */
	optind = 1;

	if( modi_test_redirect_output(
	     MODI_TEST_TOOLS_MODIMOUNT_LOG,
	     saved_descriptors ) != 1 )
	{
		return( -1 );
	}
	result = modimount_main(
	          number_of_arguments,
	          arguments );

	if( modi_test_restore_output(
	     saved_descriptors,
	     MODI_TEST_TOOLS_MODIMOUNT_LOG,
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
int modi_test_tools_modimount_create_image(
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
	         MODI_TEST_TOOLS_MODIMOUNT_IMAGE,
	         data,
	         1024 ) );
}

/* Tests the modimount main function
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_modimount_main(
     void )
{
	const char *arguments[ 8 ][ 4 ] = {
		{ "-h", NULL, NULL, NULL },
		{ "-V", NULL, NULL, NULL },
		{ "-Z", NULL, NULL, NULL },
		{ NULL, NULL, NULL, NULL },
		{ MODI_TEST_TOOLS_MODIMOUNT_IMAGE, NULL, NULL, NULL },
		{ "modi_test_missing_image", "mount", NULL, NULL },
		{ MODI_TEST_TOOLS_MODIMOUNT_IMAGE, "mount", NULL, NULL },
		{ "-v", "-Xallow_other", MODI_TEST_TOOLS_MODIMOUNT_IMAGE, "mount" } };

	const char *expected_output[ 8 ] = {
		"Use modimount",
		"Copyright",
		"Invalid argument: ",
		"Missing source image.",
		"Missing mount point.",
		"Unable to open source image",
		"modimount ",
		"modimount " };

	int expected_results[ 8 ] = {
		EXIT_SUCCESS,
		EXIT_SUCCESS,
		EXIT_FAILURE,
		EXIT_FAILURE,
		EXIT_FAILURE,
		EXIT_FAILURE,
		EXIT_SUCCESS,
		EXIT_SUCCESS };

	char output[ 8192 ];

	int result     = 0;
	int test_index = 0;

	result = modi_test_tools_modimount_create_image();

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_index = 0;
	     test_index < 8;
	     test_index++ )
	{
		result = modi_test_tools_modimount_run(
		          arguments[ test_index ],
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

		if( test_index >= 6 )
		{
			MODI_TEST_ASSERT_IS_NOT_NULL(
			 "modimount_mount_handle",
			 modimount_mount_handle );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "modi_test_fuse_operations_are_set",
			 modi_test_fuse_operations_are_set,
			 1 );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "modi_test_fuse_mount_point",
			 narrow_string_compare(
			  modi_test_fuse_mount_point,
			  "mount",
			  6 ),
			 0 );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "modi_test_fuse_number_of_unmount_calls",
			 modi_test_fuse_number_of_unmount_calls,
			 1 );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "modi_test_fuse_number_of_arguments",
			 modi_test_fuse_number_of_arguments,
			 ( ( test_index == 7 ) ? 3 : 0 ) );

			modi_test_tools_modimount_free_mount_handle();
		}
		if( test_index == 7 )
		{
			MODI_TEST_ASSERT_EQUAL_INT(
			 "modi_test_fuse_extended_options",
			 narrow_string_compare(
			  modi_test_fuse_extended_options,
			  "allow_other",
			  12 ),
			 0 );
		}
		MODI_TEST_ASSERT_IS_NULL(
		 "modimount_mount_handle",
		 modimount_mount_handle );
	}
	remove(
	 MODI_TEST_TOOLS_MODIMOUNT_IMAGE );

	return( 1 );

on_error:
	modi_test_tools_modimount_free_mount_handle();

	remove(
	 MODI_TEST_TOOLS_MODIMOUNT_IMAGE );

	return( 0 );
}

#if defined( HAVE_MODI_TEST_MEMORY ) && defined( MODI_TEST_FUNCTION_HOOKS )

/* Tests the modimount main function with failing functions
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_modimount_main_function_failures(
     void )
{
	const char *arguments[ 4 ] = {
		MODI_TEST_TOOLS_MODIMOUNT_IMAGE, "mount", NULL, NULL };

	int *attempts_before_fail[ 2 ] = {
		&modi_test_setvbuf_attempts_before_fail,
		&modi_test_malloc_attempts_before_fail };

	char output[ 8192 ];

	int has_failed  = 0;
	int hook_index  = 0;
	int result      = 0;
	int test_number = 0;

	result = modi_test_tools_modimount_create_image();

	MODI_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( hook_index = 0;
	     hook_index < 2;
	     hook_index++ )
	{
		for( test_number = 0;
		     test_number < 2000;
		     test_number++ )
		{
			*( attempts_before_fail[ hook_index ] ) = test_number;

			result = modi_test_tools_modimount_run(
			          arguments,
			          output,
			          sizeof( output ) );

			has_failed = (int) ( *( attempts_before_fail[ hook_index ] ) == -1 );

			*( attempts_before_fail[ hook_index ] ) = -1;

			modi_test_tools_modimount_free_mount_handle();

			if( has_failed == 0 )
			{
				MODI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 EXIT_SUCCESS );

				break;
			}
			if( result != EXIT_SUCCESS )
			{
				MODI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 EXIT_FAILURE );

				result = modi_test_output_contains(
				          output,
				          "Unable to " );

				MODI_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
		}
	}
	remove(
	 MODI_TEST_TOOLS_MODIMOUNT_IMAGE );

	return( 1 );

on_error:
	for( hook_index = 0;
	     hook_index < 2;
	     hook_index++ )
	{
		*( attempts_before_fail[ hook_index ] ) = -1;
	}
	modi_test_tools_modimount_free_mount_handle();

	remove(
	 MODI_TEST_TOOLS_MODIMOUNT_IMAGE );

	return( 0 );
}

#endif /* defined( HAVE_MODI_TEST_MEMORY ) && defined( MODI_TEST_FUNCTION_HOOKS ) */

/* Tests the modimount_signal_handler function
 * Returns 1 if successful or 0 if not
 */
int modi_test_tools_modimount_signal_handler(
     void )
{
	char output[ 8192 ];

	int saved_descriptors[ 2 ];

	libcdata_array_t *handles_array = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;
	int saved_stdin                 = -1;
	int test_index                  = 0;

	saved_stdin = dup(
	               0 );

	/* Test without and with a mount handle, with a mount handle that fails to abort
	 * and with stdin already closed
	 */
	for( test_index = 0;
	     test_index < 4;
	     test_index++ )
	{
		if( test_index == 1 )
		{
			result = mount_handle_initialize(
			          &modimount_mount_handle,
			          &error );

			MODI_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		if( test_index == 2 )
		{
			handles_array = modimount_mount_handle->file_system->handles_array;

			modimount_mount_handle->file_system->handles_array = NULL;
		}
		modimount_abort = 0;

		result = modi_test_redirect_output(
		          MODI_TEST_TOOLS_MODIMOUNT_LOG,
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
		modimount_signal_handler(
		 0 );

		result = modi_test_restore_output(
		          saved_descriptors,
		          MODI_TEST_TOOLS_MODIMOUNT_LOG,
		          output,
		          sizeof( output ) );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "modimount_abort",
		 modimount_abort,
		 1 );

		result = modi_test_output_contains(
		          output,
		          "unable to signal mount handle to abort." );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 ( ( test_index == 2 ) ? 1 : 0 ) );

		result = modi_test_output_contains(
		          output,
		          "unable to close stdin." );

		MODI_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 ( ( ( test_index == 3 ) || ( saved_stdin == -1 ) ) ? 1 : 0 ) );

		if( test_index == 2 )
		{
			modimount_mount_handle->file_system->handles_array = handles_array;
			handles_array                                      = NULL;
		}
		if( saved_stdin != -1 )
		{
			dup2(
			 saved_stdin,
			 0 );
		}
	}
	result = mount_handle_free(
	          &modimount_mount_handle,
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
	if( handles_array != NULL )
	{
		modimount_mount_handle->file_system->handles_array = handles_array;
	}
	modi_test_tools_modimount_free_mount_handle();

	return( 0 );
}

#endif /* defined( MODI_TEST_TOOLS_MODIMOUNT ) */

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

#if defined( MODI_TEST_TOOLS_MODIMOUNT )

	MODI_TEST_RUN(
	 "modimount_main",
	 modi_test_tools_modimount_main );

#if defined( HAVE_MODI_TEST_MEMORY ) && defined( MODI_TEST_FUNCTION_HOOKS )

	MODI_TEST_RUN(
	 "modimount_main",
	 modi_test_tools_modimount_main_function_failures );

#endif

	MODI_TEST_RUN(
	 "modimount_signal_handler",
	 modi_test_tools_modimount_signal_handler );

#endif /* defined( MODI_TEST_TOOLS_MODIMOUNT ) */

	return( EXIT_SUCCESS );

#if defined( MODI_TEST_TOOLS_MODIMOUNT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( MODI_TEST_TOOLS_MODIMOUNT ) */
}

