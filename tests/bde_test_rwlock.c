/*
 * Read/write lock functions for testing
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

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define BDE_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( BDE_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef BDE_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "bde_test_rwlock.h"

#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )

#include <pthread.h>

static int (*bde_test_real_pthread_rwlock_rdlock)( pthread_rwlock_t * ) = NULL;
int bde_test_pthread_rwlock_rdlock_attempts_before_fail                 = -1;

/* Custom pthread_rwlock_rdlock for testing lock error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_rdlock(
     pthread_rwlock_t *rwlock )
{
	if( bde_test_real_pthread_rwlock_rdlock == NULL )
	{
		bde_test_real_pthread_rwlock_rdlock = dlsym(
		                                      RTLD_NEXT,
		                                      "pthread_rwlock_rdlock" );

		if( bde_test_real_pthread_rwlock_rdlock == NULL )
		{
			return( EBUSY );
		}
	}
	if( bde_test_pthread_rwlock_rdlock_attempts_before_fail == 0 )
	{
		bde_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( bde_test_pthread_rwlock_rdlock_attempts_before_fail > 0 )
	{
		bde_test_pthread_rwlock_rdlock_attempts_before_fail--;
	}
	return( bde_test_real_pthread_rwlock_rdlock(
	         rwlock ) );
}

static int (*bde_test_real_pthread_rwlock_wrlock)( pthread_rwlock_t * ) = NULL;
int bde_test_pthread_rwlock_wrlock_attempts_before_fail                 = -1;

/* Custom pthread_rwlock_wrlock for testing lock error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_wrlock(
     pthread_rwlock_t *rwlock )
{
	if( bde_test_real_pthread_rwlock_wrlock == NULL )
	{
		bde_test_real_pthread_rwlock_wrlock = dlsym(
		                                      RTLD_NEXT,
		                                      "pthread_rwlock_wrlock" );

		if( bde_test_real_pthread_rwlock_wrlock == NULL )
		{
			return( EBUSY );
		}
	}
	if( bde_test_pthread_rwlock_wrlock_attempts_before_fail == 0 )
	{
		bde_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( bde_test_pthread_rwlock_wrlock_attempts_before_fail > 0 )
	{
		bde_test_pthread_rwlock_wrlock_attempts_before_fail--;
	}
	return( bde_test_real_pthread_rwlock_wrlock(
	         rwlock ) );
}

static int (*bde_test_real_pthread_rwlock_unlock)( pthread_rwlock_t * ) = NULL;
int bde_test_pthread_rwlock_unlock_attempts_before_fail                 = -1;

/* Custom pthread_rwlock_unlock for testing lock error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_unlock(
     pthread_rwlock_t *rwlock )
{
	if( bde_test_real_pthread_rwlock_unlock == NULL )
	{
		bde_test_real_pthread_rwlock_unlock = dlsym(
		                                      RTLD_NEXT,
		                                      "pthread_rwlock_unlock" );

		if( bde_test_real_pthread_rwlock_unlock == NULL )
		{
			return( EBUSY );
		}
	}
	if( bde_test_pthread_rwlock_unlock_attempts_before_fail == 0 )
	{
		bde_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		/* Release the lock so that it can be used again
		 */
		bde_test_real_pthread_rwlock_unlock(
		 rwlock );

		return( EBUSY );
	}
	else if( bde_test_pthread_rwlock_unlock_attempts_before_fail > 0 )
	{
		bde_test_pthread_rwlock_unlock_attempts_before_fail--;
	}
	return( bde_test_real_pthread_rwlock_unlock(
	         rwlock ) );
}

#endif /* defined( HAVE_BDE_TEST_RWLOCK_HOOKS ) */
