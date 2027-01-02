/*
 * Function hooks for testing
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
#include <types.h>

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_PTHREAD_H ) && !defined( WINAPI )
#include <pthread.h>
#endif

#if defined( HAVE_DIRENT_H )
#include <dirent.h>
#endif

#if defined( HAVE_LIBINTL_H )
#include <libintl.h>
#endif

#if defined( HAVE_LOCALE_H )
#include <locale.h>
#endif

#if defined( HAVE_SIGNAL_H )
#include <signal.h>
#endif

#if defined( HAVE_STDIO_H )
#include <stdio.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define MODI_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>
#include <stdarg.h>

#if defined( MODI_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef MODI_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "modi_test_function_hooks.h"

#if defined( MODI_TEST_FUNCTION_HOOKS )

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )

static int (*modi_test_real_vfprintf)( FILE *, const char *, va_list ) = NULL;
int modi_test_fprintf_attempts_before_fail                             = -1;

/* Custom fprintf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the number of characters printed or -1 on error
 */
int fprintf(
     FILE *stream,
     const char *format,
     ... )
{
	va_list argument_list;

	int result = 0;

	if( modi_test_real_vfprintf == NULL )
	{
		modi_test_real_vfprintf = dlsym(
		                           RTLD_NEXT,
		                           "vfprintf" );

		if( modi_test_real_vfprintf == NULL )
		{
			return( -1 );
		}
	}
	if( modi_test_fprintf_attempts_before_fail == 0 )
	{
		modi_test_fprintf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( modi_test_fprintf_attempts_before_fail > 0 )
	{
		modi_test_fprintf_attempts_before_fail--;
	}
	va_start(
	 argument_list,
	 format );

	result = modi_test_real_vfprintf(
	          stream,
	          format,
	          argument_list );

	va_end(
	 argument_list );

	return( result );
}

static int (*modi_test_real_fclose)( FILE * ) = NULL;
int modi_test_fclose_attempts_before_fail     = -1;

/* Custom fclose for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or EOF on error
 */
int fclose(
     FILE *stream )
{
	if( modi_test_real_fclose == NULL )
	{
		modi_test_real_fclose = dlsym(
		                         RTLD_NEXT,
		                         "fclose" );

		if( modi_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( modi_test_fclose_attempts_before_fail == 0 )
	{
		modi_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( modi_test_fclose_attempts_before_fail > 0 )
	{
		modi_test_fclose_attempts_before_fail--;
	}
	return( modi_test_real_fclose(
	         stream ) );
}

#if defined( HAVE_PTHREAD_H ) && !defined( WINAPI )

static int (*modi_test_real_pthread_rwlock_destroy)( pthread_rwlock_t * ) = NULL;
int modi_test_pthread_rwlock_destroy_attempts_before_fail = -1;

/* Custom pthread_rwlock_destroy for testing function error cases
 * The real function is called first so that no lock is left behind
 * Returns 0 on success or an error number on error
 */
int pthread_rwlock_destroy(
     pthread_rwlock_t *read_write_lock )
{
	int result = 0;

	if( modi_test_real_pthread_rwlock_destroy == NULL )
	{
		modi_test_real_pthread_rwlock_destroy = dlsym(
		                                        RTLD_NEXT,
		                                        "pthread_rwlock_destroy" );

		if( modi_test_real_pthread_rwlock_destroy == NULL )
		{
			return( EINVAL );
		}
	}
	result = modi_test_real_pthread_rwlock_destroy(
	          read_write_lock );

	if( modi_test_pthread_rwlock_destroy_attempts_before_fail == 0 )
	{
		modi_test_pthread_rwlock_destroy_attempts_before_fail = -1;

		return( EINVAL );
	}
	else if( modi_test_pthread_rwlock_destroy_attempts_before_fail > 0 )
	{
		modi_test_pthread_rwlock_destroy_attempts_before_fail--;
	}
	return( result );
}

static int (*modi_test_real_pthread_rwlock_rdlock)( pthread_rwlock_t * ) = NULL;
int modi_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

/* Custom pthread_rwlock_rdlock for testing function error cases
 * The real function is called first so that no lock is left behind
 * Returns 0 on success or an error number on error
 */
int pthread_rwlock_rdlock(
     pthread_rwlock_t *read_write_lock )
{
	int result = 0;

	if( modi_test_real_pthread_rwlock_rdlock == NULL )
	{
		modi_test_real_pthread_rwlock_rdlock = dlsym(
		                                       RTLD_NEXT,
		                                       "pthread_rwlock_rdlock" );

		if( modi_test_real_pthread_rwlock_rdlock == NULL )
		{
			return( EINVAL );
		}
	}
	result = modi_test_real_pthread_rwlock_rdlock(
	          read_write_lock );

	if( modi_test_pthread_rwlock_rdlock_attempts_before_fail == 0 )
	{
		modi_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		/* Release the lock that was grabbed by the real function
		 */
		if( result == 0 )
		{
			pthread_rwlock_unlock(
			 read_write_lock );
		}
		return( EINVAL );
	}
	else if( modi_test_pthread_rwlock_rdlock_attempts_before_fail > 0 )
	{
		modi_test_pthread_rwlock_rdlock_attempts_before_fail--;
	}
	return( result );
}

static int (*modi_test_real_pthread_rwlock_unlock)( pthread_rwlock_t * ) = NULL;
int modi_test_pthread_rwlock_unlock_attempts_before_fail = -1;

/* Custom pthread_rwlock_unlock for testing function error cases
 * The real function is called first so that no lock is left behind
 * Returns 0 on success or an error number on error
 */
int pthread_rwlock_unlock(
     pthread_rwlock_t *read_write_lock )
{
	int result = 0;

	if( modi_test_real_pthread_rwlock_unlock == NULL )
	{
		modi_test_real_pthread_rwlock_unlock = dlsym(
		                                       RTLD_NEXT,
		                                       "pthread_rwlock_unlock" );

		if( modi_test_real_pthread_rwlock_unlock == NULL )
		{
			return( EINVAL );
		}
	}
	result = modi_test_real_pthread_rwlock_unlock(
	          read_write_lock );

	if( modi_test_pthread_rwlock_unlock_attempts_before_fail == 0 )
	{
		modi_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		return( EINVAL );
	}
	else if( modi_test_pthread_rwlock_unlock_attempts_before_fail > 0 )
	{
		modi_test_pthread_rwlock_unlock_attempts_before_fail--;
	}
	return( result );
}

static int (*modi_test_real_pthread_rwlock_wrlock)( pthread_rwlock_t * ) = NULL;
int modi_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

/* Custom pthread_rwlock_wrlock for testing function error cases
 * The real function is called first so that no lock is left behind
 * Returns 0 on success or an error number on error
 */
int pthread_rwlock_wrlock(
     pthread_rwlock_t *read_write_lock )
{
	int result = 0;

	if( modi_test_real_pthread_rwlock_wrlock == NULL )
	{
		modi_test_real_pthread_rwlock_wrlock = dlsym(
		                                       RTLD_NEXT,
		                                       "pthread_rwlock_wrlock" );

		if( modi_test_real_pthread_rwlock_wrlock == NULL )
		{
			return( EINVAL );
		}
	}
	result = modi_test_real_pthread_rwlock_wrlock(
	          read_write_lock );

	if( modi_test_pthread_rwlock_wrlock_attempts_before_fail == 0 )
	{
		modi_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		/* Release the lock that was grabbed by the real function
		 */
		if( result == 0 )
		{
			pthread_rwlock_unlock(
			 read_write_lock );
		}
		return( EINVAL );
	}
	else if( modi_test_pthread_rwlock_wrlock_attempts_before_fail > 0 )
	{
		modi_test_pthread_rwlock_wrlock_attempts_before_fail--;
	}
	return( result );
}

#endif /* defined( HAVE_PTHREAD_H ) && !defined( WINAPI ) */

#if defined( HAVE_LIBINTL_H )

static char *(*modi_test_real_bindtextdomain)( const char *, const char * ) = NULL;
int modi_test_bindtextdomain_attempts_before_fail = -1;

/* Custom bindtextdomain for testing function error cases
 * Returns the directory name or NULL on error
 */
char *bindtextdomain(
     const char *domain_name,
     const char *directory_name )
{
	char *result = NULL;

	if( modi_test_real_bindtextdomain == NULL )
	{
		modi_test_real_bindtextdomain = dlsym(
		                                RTLD_NEXT,
		                                "bindtextdomain" );

		if( modi_test_real_bindtextdomain == NULL )
		{
			return( NULL );
		}
	}
	if( modi_test_bindtextdomain_attempts_before_fail == 0 )
	{
		modi_test_bindtextdomain_attempts_before_fail = -1;

		return( NULL );
	}
	else if( modi_test_bindtextdomain_attempts_before_fail > 0 )
	{
		modi_test_bindtextdomain_attempts_before_fail--;
	}
	result = modi_test_real_bindtextdomain(
	          domain_name,
	          directory_name );

	return( result );
}

#endif /* defined( HAVE_LIBINTL_H ) */

#if defined( HAVE_DIRENT_H )

static int (*modi_test_real_closedir)( DIR * ) = NULL;
int modi_test_closedir_attempts_before_fail = -1;

/* Custom closedir for testing function error cases
 * Returns 0 if successful or -1 on error
 */
int closedir(
     DIR *directory_stream )
{
	int result = 0;

	if( modi_test_real_closedir == NULL )
	{
		modi_test_real_closedir = dlsym(
		                          RTLD_NEXT,
		                          "closedir" );

		if( modi_test_real_closedir == NULL )
		{
			return( -1 );
		}
	}
	/* The real function is called first so that the directory stream is freed
	 */
	result = modi_test_real_closedir(
	          directory_stream );

	if( modi_test_closedir_attempts_before_fail == 0 )
	{
		modi_test_closedir_attempts_before_fail = -1;

		return( -1 );
	}
	else if( modi_test_closedir_attempts_before_fail > 0 )
	{
		modi_test_closedir_attempts_before_fail--;
	}
	return( result );
}

#endif /* defined( HAVE_DIRENT_H ) */

#if defined( HAVE_LOCALE_H )

static struct lconv *(*modi_test_real_localeconv)( void ) = NULL;
int modi_test_localeconv_attempts_before_fail = -1;

/* Custom localeconv for testing function error cases
 * Returns the locale information or NULL on error
 */
struct lconv *localeconv(
      void )
{
	struct lconv *result = NULL;

	if( modi_test_real_localeconv == NULL )
	{
		modi_test_real_localeconv = dlsym(
		                            RTLD_NEXT,
		                            "localeconv" );

		if( modi_test_real_localeconv == NULL )
		{
			return( NULL );
		}
	}
	if( modi_test_localeconv_attempts_before_fail == 0 )
	{
		modi_test_localeconv_attempts_before_fail = -1;

		return( NULL );
	}
	else if( modi_test_localeconv_attempts_before_fail > 0 )
	{
		modi_test_localeconv_attempts_before_fail--;
	}
	result = modi_test_real_localeconv();

	return( result );
}

#endif /* defined( HAVE_LOCALE_H ) */

#if defined( HAVE_STDIO_H )

static int (*modi_test_real_setvbuf)( FILE *, char *, int, size_t ) = NULL;
int modi_test_setvbuf_attempts_before_fail = -1;

/* Custom setvbuf for testing function error cases
 * Returns 0 if successful or a non-zero value on error
 */
int setvbuf(
     FILE *stream,
     char *buffer,
     int mode,
     size_t size )
{
	int result = 0;

	if( modi_test_real_setvbuf == NULL )
	{
		modi_test_real_setvbuf = dlsym(
		                         RTLD_NEXT,
		                         "setvbuf" );

		if( modi_test_real_setvbuf == NULL )
		{
			return( -1 );
		}
	}
	if( modi_test_setvbuf_attempts_before_fail == 0 )
	{
		modi_test_setvbuf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( modi_test_setvbuf_attempts_before_fail > 0 )
	{
		modi_test_setvbuf_attempts_before_fail--;
	}
	result = modi_test_real_setvbuf(
	          stream,
	          buffer,
	          mode,
	          size );

	return( result );
}

#endif /* defined( HAVE_STDIO_H ) */

#if defined( HAVE_STDIO_H )

static int (*modi_test_real_vsnprintf)( char *, size_t, const char *, va_list ) = NULL;
int modi_test_snprintf_attempts_before_fail                                     = -1;

/* Custom snprintf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the number of characters printed or -1 on error
 */
int snprintf(
     char *string,
     size_t size,
     const char *format,
     ... )
{
	va_list argument_list;

	int result = 0;

	if( modi_test_real_vsnprintf == NULL )
	{
		modi_test_real_vsnprintf = dlsym(
		                            RTLD_NEXT,
		                            "vsnprintf" );

		if( modi_test_real_vsnprintf == NULL )
		{
			return( -1 );
		}
	}
	if( modi_test_snprintf_attempts_before_fail == 0 )
	{
		modi_test_snprintf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( modi_test_snprintf_attempts_before_fail > 0 )
	{
		modi_test_snprintf_attempts_before_fail--;
	}
	va_start(
	 argument_list,
	 format );

	result = modi_test_real_vsnprintf(
	          string,
	          size,
	          format,
	          argument_list );

	va_end(
	 argument_list );

	return( result );
}

#endif /* defined( HAVE_STDIO_H ) */

#if defined( HAVE_SIGNAL_H )

/* The type of a signal handler function
 */
typedef void (*modi_test_sighandler_t)( int );

static modi_test_sighandler_t (*modi_test_real_signal)( int, modi_test_sighandler_t ) = NULL;
int modi_test_signal_attempts_before_fail                                             = -1;

/* Custom signal for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the previous handler on success or SIG_ERR on error
 */
modi_test_sighandler_t signal(
                        int signum,
                        modi_test_sighandler_t handler )
{
	if( modi_test_real_signal == NULL )
	{
		modi_test_real_signal = dlsym(
		                         RTLD_NEXT,
		                         "signal" );

		if( modi_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( modi_test_signal_attempts_before_fail == 0 )
	{
		modi_test_signal_attempts_before_fail = -1;

		return( SIG_ERR );
	}
	else if( modi_test_signal_attempts_before_fail > 0 )
	{
		modi_test_signal_attempts_before_fail--;
	}
	return( modi_test_real_signal(
	         signum,
	         handler ) );
}

#endif /* defined( HAVE_SIGNAL_H ) */
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */
#endif /* defined( MODI_TEST_FUNCTION_HOOKS ) */
