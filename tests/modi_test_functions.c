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

#include <common.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if !defined( WINAPI )
#include <fcntl.h>
#include <unistd.h>
#endif

#include "modi_test_functions.h"
#include "modi_test_libbfio.h"
#include "modi_test_libcerror.h"
#include "modi_test_libclocale.h"
#include "modi_test_libuna.h"
#include "modi_test_unused.h"

/* Retrieves source as a narrow string
 * Returns 1 if successful or -1 on error
 */
int modi_test_get_narrow_source(
     const system_character_t *source,
     char *narrow_string,
     size_t narrow_string_size,
     libcerror_error_t **error )
{
	static char *function     = "modi_test_get_narrow_source";
	size_t narrow_source_size = 0;
	size_t source_length      = 0;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result                = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( narrow_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid narrow string.",
		 function );

		return( -1 );
	}
	if( narrow_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid narrow string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          &narrow_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_size_from_utf32(
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_size_from_utf16(
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &narrow_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine narrow string size.",
		 function );

		return( -1 );
	}
#else
	narrow_source_size = source_length + 1;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( narrow_string_size < narrow_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: narrow string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf8_string_copy_from_utf32(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf8_string_copy_from_utf16(
		          (libuna_utf8_character_t *) narrow_string,
		          narrow_string_size,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_byte_stream_copy_from_utf32(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf32_character_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_byte_stream_copy_from_utf16(
		          (uint8_t *) narrow_string,
		          narrow_string_size,
		          libclocale_codepage,
		          (libuna_utf16_character_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
#else
	if( system_string_copy(
	     narrow_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set narrow string.",
		 function );

		return( -1 );
	}
	narrow_string[ source_length ] = 0;

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Retrieves source as a wide string
 * Returns 1 if successful or -1 on error
 */
int modi_test_get_wide_source(
     const system_character_t *source,
     wchar_t *wide_string,
     size_t wide_string_size,
     libcerror_error_t **error )
{
	static char *function   = "modi_test_get_wide_source";
	size_t wide_source_size = 0;
	size_t source_length    = 0;

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int result              = 0;
#endif

	if( source == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid source.",
		 function );

		return( -1 );
	}
	if( wide_string == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid wide string.",
		 function );

		return( -1 );
	}
	if( wide_string_size > (size_t) SSIZE_MAX )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_EXCEEDS_MAXIMUM,
		 "%s: invalid wide string size value exceeds maximum.",
		 function );

		return( -1 );
	}
	source_length = system_string_length(
	                 source );

	if( source_length > (size_t) ( SSIZE_MAX - 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid source length value out of bounds.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	wide_source_size = source_length + 1;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_utf8(
		          (libuna_utf8_character_t *) source,
		          source_length + 1,
		          &wide_source_size,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_size_from_byte_stream(
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          &wide_source_size,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to determine wide string size.",
		 function );

		return( -1 );
	}
#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	if( wide_string_size < wide_source_size )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_VALUE_TOO_SMALL,
		 "%s: wide string too small.",
		 function );

		return( -1 );
	}
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	if( system_string_copy(
	     wide_string,
	     source,
	     source_length ) == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_COPY_FAILED,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}
	wide_string[ source_length ] = 0;
#else
	if( libclocale_codepage == 0 )
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_utf8(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_utf8(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          error );
#endif
	}
	else
	{
#if SIZEOF_WCHAR_T == 4
		result = libuna_utf32_string_copy_from_byte_stream(
		          (libuna_utf32_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#elif SIZEOF_WCHAR_T == 2
		result = libuna_utf16_string_copy_from_byte_stream(
		          (libuna_utf16_character_t *) wide_string,
		          wide_string_size,
		          (uint8_t *) source,
		          source_length + 1,
		          libclocale_codepage,
		          error );
#endif
	}
	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_CONVERSION,
		 LIBCERROR_CONVERSION_ERROR_GENERIC,
		 "%s: unable to set wide string.",
		 function );

		return( -1 );
	}

#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( 1 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Creates a file IO handle for test data
 * Returns 1 if successful or -1 on error
 */
int modi_test_open_file_io_handle(
     libbfio_handle_t **file_io_handle,
     uint8_t *data,
     size_t data_size,
     libcerror_error_t **error )
{
	static char *function = "modi_test_open_file_io_handle";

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
	if( libbfio_memory_range_initialize(
	     file_io_handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to create file IO handle.",
		 function );

		goto on_error;
	}
	if( libbfio_memory_range_set(
	     *file_io_handle,
	     data,
	     data_size,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set memory range of file IO handle.",
		 function );

		goto on_error;
	}
	if( libbfio_handle_open(
	     *file_io_handle,
	     LIBBFIO_OPEN_READ,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file IO handle.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *file_io_handle != NULL )
	{
		libbfio_handle_free(
		 file_io_handle,
		 NULL );
	}
	return( -1 );
}

/* Closes a file IO handle for test data
 * Returns 0 if successful or -1 on error
 */
int modi_test_close_file_io_handle(
     libbfio_handle_t **file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "modi_test_close_file_io_handle";
	int result            = 0;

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
	if( libbfio_handle_close(
	     *file_io_handle,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file IO handle.",
		 function );

		result = -1;
	}
	if( libbfio_handle_free(
	     file_io_handle,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free file IO handle.",
		 function );

		result = -1;
	}
	return( result );
}

/* Opens the file IO handle
 * Returns 1 if successful or -1 on error
 */
int modi_test_failing_io_handle_open(
     modi_test_failing_io_handle_t *io_handle,
     int access_flags MODI_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error MODI_TEST_ATTRIBUTE_UNUSED )
{
	MODI_TEST_UNREFERENCED_PARAMETER( access_flags )
	MODI_TEST_UNREFERENCED_PARAMETER( error )

	if( io_handle->failing_function == MODI_TEST_FAILING_FUNCTION_OPEN )
	{
		return( -1 );
	}
	io_handle->is_open = 1;

	return( 1 );
}

/* Closes the file IO handle
 * Returns 0 if successful or -1 on error
 */
int modi_test_failing_io_handle_close(
     modi_test_failing_io_handle_t *io_handle,
     libcerror_error_t **error MODI_TEST_ATTRIBUTE_UNUSED )
{
	MODI_TEST_UNREFERENCED_PARAMETER( error )

	io_handle->is_open = 0;

	if( io_handle->failing_function == MODI_TEST_FAILING_FUNCTION_CLOSE )
	{
		return( -1 );
	}
	return( 0 );
}

/* Reads from the file IO handle, the data consists of 0-byte values
 * Returns the number of bytes read or -1 on error
 */
ssize_t modi_test_failing_io_handle_read(
         modi_test_failing_io_handle_t *io_handle,
         uint8_t *buffer,
         size_t size,
         libcerror_error_t **error MODI_TEST_ATTRIBUTE_UNUSED )
{
	MODI_TEST_UNREFERENCED_PARAMETER( error )

	if( io_handle->failing_function == MODI_TEST_FAILING_FUNCTION_READ )
	{
		return( -1 );
	}

	if( memory_set(
	     buffer,
	     0,
	     size ) == NULL )
	{
		return( -1 );
	}
	/* Only the read of the 4 byte footer signature returns less data than requested
	 */
	if( ( io_handle->failing_function == MODI_TEST_FAILING_FUNCTION_SHORT_READ )
	 && ( size == 4 ) )
	{
		size = 2;
	}
	io_handle->offset += size;

	return( (ssize_t) size );
}

/* Seeks an offset in the file IO handle
 * Returns the offset if successful or -1 on error
 */
off64_t modi_test_failing_io_handle_seek_offset(
         modi_test_failing_io_handle_t *io_handle,
         off64_t offset,
         int whence,
         libcerror_error_t **error MODI_TEST_ATTRIBUTE_UNUSED )
{
	MODI_TEST_UNREFERENCED_PARAMETER( error )

	if( whence == SEEK_CUR )
	{
		offset += io_handle->offset;
	}
	else if( whence == SEEK_END )
	{
		offset += io_handle->size;
	}
	io_handle->offset = offset;

	return( offset );
}

/* Determines if the file IO handle is open
 * Returns 1 if open, 0 if not or -1 on error
 */
int modi_test_failing_io_handle_is_open(
     modi_test_failing_io_handle_t *io_handle,
     libcerror_error_t **error MODI_TEST_ATTRIBUTE_UNUSED )
{
	MODI_TEST_UNREFERENCED_PARAMETER( error )

	if( io_handle->failing_function == MODI_TEST_FAILING_FUNCTION_IS_OPEN )
	{
		return( -1 );
	}
	return( io_handle->is_open );
}

/* Retrieves the size of the file IO handle
 * Returns 1 if successful or -1 on error
 */
int modi_test_failing_io_handle_get_size(
     modi_test_failing_io_handle_t *io_handle,
     size64_t *size,
     libcerror_error_t **error MODI_TEST_ATTRIBUTE_UNUSED )
{
	MODI_TEST_UNREFERENCED_PARAMETER( error )

	if( io_handle->failing_function == MODI_TEST_FAILING_FUNCTION_GET_SIZE )
	{
		return( -1 );
	}
	*size = io_handle->size;

	return( 1 );
}

/* Frees the file IO handle, which is not allocated
 * Returns 1 if successful or -1 on error
 */
int modi_test_failing_io_handle_free(
     modi_test_failing_io_handle_t **io_handle,
     libcerror_error_t **error MODI_TEST_ATTRIBUTE_UNUSED )
{
	int result = 1;

	MODI_TEST_UNREFERENCED_PARAMETER( error )

	if( ( *io_handle )->failing_function == MODI_TEST_FAILING_FUNCTION_FREE )
	{
		result = -1;
	}
	*io_handle = NULL;

	return( result );
}

/* Creates a file IO handle of which the functions can fail
 * Returns 1 if successful or -1 on error
 */
int modi_test_failing_file_io_handle_initialize(
     libbfio_handle_t **file_io_handle,
     modi_test_failing_io_handle_t *io_handle,
     libcerror_error_t **error )
{
	return( libbfio_handle_initialize(
	         file_io_handle,
	         (intptr_t *) io_handle,
	         (int (*)(intptr_t **, libcerror_error_t **)) &modi_test_failing_io_handle_free,
	         NULL,
	         (int (*)(intptr_t *, int, libcerror_error_t **)) &modi_test_failing_io_handle_open,
	         (int (*)(intptr_t *, libcerror_error_t **)) &modi_test_failing_io_handle_close,
	         (ssize_t (*)(intptr_t *, uint8_t *, size_t, libcerror_error_t **)) &modi_test_failing_io_handle_read,
	         NULL,
	         (off64_t (*)(intptr_t *, off64_t, int, libcerror_error_t **)) &modi_test_failing_io_handle_seek_offset,
	         NULL,
	         (int (*)(intptr_t *, libcerror_error_t **)) &modi_test_failing_io_handle_is_open,
	         (int (*)(intptr_t *, size64_t *, libcerror_error_t **)) &modi_test_failing_io_handle_get_size,
	         LIBBFIO_FLAG_IO_HANDLE_MANAGED,
	         error ) );
}

#if !defined( WINAPI )

/* Redirects stdout and stderr to a file
 * Returns 1 if successful or -1 on error
 */
int modi_test_redirect_output(
     const char *path,
     int saved_descriptors[ 2 ] )
{
	int file_descriptor = 0;

	fflush(
	 stdout );
	fflush(
	 stderr );

	file_descriptor = open(
	                   path,
	                   O_WRONLY | O_CREAT | O_TRUNC,
	                   0600 );

	if( file_descriptor == -1 )
	{
		return( -1 );
	}
	saved_descriptors[ 0 ] = dup(
	                          1 );
	saved_descriptors[ 1 ] = dup(
	                          2 );

	if( ( saved_descriptors[ 0 ] == -1 )
	 || ( saved_descriptors[ 1 ] == -1 )
	 || ( dup2(
	       file_descriptor,
	       1 ) == -1 )
	 || ( dup2(
	       file_descriptor,
	       2 ) == -1 ) )
	{
		goto on_error;
	}
	close(
	 file_descriptor );

	return( 1 );

on_error:
	if( saved_descriptors[ 0 ] != -1 )
	{
		dup2(
		 saved_descriptors[ 0 ],
		 1 );
		close(
		 saved_descriptors[ 0 ] );
	}
	if( saved_descriptors[ 1 ] != -1 )
	{
		dup2(
		 saved_descriptors[ 1 ],
		 2 );
		close(
		 saved_descriptors[ 1 ] );
	}
	close(
	 file_descriptor );

	remove(
	 path );

	return( -1 );
}

/* Restores stdout and stderr and reads the redirected output into a string buffer
 * Returns 1 if successful or -1 on error
 */
int modi_test_restore_output(
     int saved_descriptors[ 2 ],
     const char *path,
     char *buffer,
     size_t buffer_size )
{
	ssize_t read_count  = 0;
	int file_descriptor = 0;
	int result          = 1;

	fflush(
	 stdout );
	fflush(
	 stderr );

	if( dup2(
	     saved_descriptors[ 0 ],
	     1 ) == -1 )
	{
		result = -1;
	}
	if( dup2(
	     saved_descriptors[ 1 ],
	     2 ) == -1 )
	{
		result = -1;
	}
	close(
	 saved_descriptors[ 0 ] );
	close(
	 saved_descriptors[ 1 ] );

	/* The file is read without functions that allocate memory, since a memory
	 * allocation function can still be set to fail
	 */
	file_descriptor = open(
	                   path,
	                   O_RDONLY );

	if( file_descriptor == -1 )
	{
		return( -1 );
	}
	read_count = read(
	              file_descriptor,
	              buffer,
	              buffer_size - 1 );

	close(
	 file_descriptor );

	remove(
	 path );

	if( read_count < 0 )
	{
		return( -1 );
	}
	buffer[ read_count ] = 0;

	return( result );
}

/* Determines if the redirected output contains a string
 * Returns 1 if the output contains the string or 0 if not
 */
int modi_test_output_contains(
     const char *output,
     const char *string )
{
	return( narrow_string_search_string(
	         output,
	         string,
	         narrow_string_length(
	          output ) ) != NULL );
}

/* Writes a file
 * Returns 1 if successful or -1 on error
 */
int modi_test_write_file(
     const char *path,
     const uint8_t *data,
     size_t data_size )
{
	FILE *file_stream = NULL;
	int result        = 1;

	file_stream = file_stream_open(
	               path,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( -1 );
	}
	if( file_stream_write(
	     file_stream,
	     data,
	     data_size ) != data_size )
	{
		result = -1;
	}
	if( file_stream_close(
	     file_stream ) != 0 )
	{
		result = -1;
	}
	return( result );
}

#endif /* !defined( WINAPI ) */
