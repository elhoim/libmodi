/*
 * Functions for testing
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

#if !defined( _MODI_TEST_FUNCTIONS_H )
#define _MODI_TEST_FUNCTIONS_H

#include <common.h>
#include <types.h>

#include "modi_test_libbfio.h"
#include "modi_test_libcerror.h"

#if defined( __cplusplus )
extern "C" {
#endif

int modi_test_get_narrow_source(
     const system_character_t *source,
     char *narrow_string,
     size_t narrow_string_size,
     libcerror_error_t **error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

int modi_test_get_wide_source(
     const system_character_t *source,
     wchar_t *wide_string,
     size_t wide_string_size,
     libcerror_error_t **error );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

int modi_test_open_file_io_handle(
     libbfio_handle_t **file_io_handle,
     uint8_t *data,
     size_t data_size,
     libcerror_error_t **error );

int modi_test_close_file_io_handle(
     libbfio_handle_t **file_io_handle,
     libcerror_error_t **error );

/* The values of a file IO handle of which the functions can fail
 */
typedef struct modi_test_failing_io_handle modi_test_failing_io_handle_t;

struct modi_test_failing_io_handle
{
	/* The function that fails, 0 if none
	 */
	int failing_function;

	/* The current offset
	 */
	off64_t offset;

	/* The size of the data
	 */
	size64_t size;

	/* Value to indicate the file IO handle is open
	 */
	int is_open;
};

#define MODI_TEST_FAILING_FUNCTION_IS_OPEN	1
#define MODI_TEST_FAILING_FUNCTION_OPEN		2
#define MODI_TEST_FAILING_FUNCTION_GET_SIZE	3
#define MODI_TEST_FAILING_FUNCTION_READ		4
#define MODI_TEST_FAILING_FUNCTION_CLOSE	5
#define MODI_TEST_FAILING_FUNCTION_SHORT_READ	6
#define MODI_TEST_FAILING_FUNCTION_FREE		7

int modi_test_failing_file_io_handle_initialize(
     libbfio_handle_t **file_io_handle,
     modi_test_failing_io_handle_t *io_handle,
     libcerror_error_t **error );

#if !defined( WINAPI )

int modi_test_redirect_output(
     const char *path,
     int saved_descriptors[ 2 ] );

int modi_test_restore_output(
     int saved_descriptors[ 2 ],
     const char *path,
     char *buffer,
     size_t buffer_size );

int modi_test_output_contains(
     const char *output,
     const char *string );

int modi_test_write_file(
     const char *path,
     const uint8_t *data,
     size_t data_size );

#endif /* !defined( WINAPI ) */

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _MODI_TEST_FUNCTIONS_H ) */

