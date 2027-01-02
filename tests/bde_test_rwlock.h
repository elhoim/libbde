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

#if !defined( _BDE_TEST_RWLOCK_H )
#define _BDE_TEST_RWLOCK_H

#include <common.h>

#if defined( __cplusplus )
extern "C" {
#endif

#if defined( HAVE_MEMORY_TESTS )

/* Read/write lock tests only support aarch64, x86 or x86-64 architectures
 */
#if defined( __aarch64__ ) || defined( __x86__ ) || defined( __x86_64__ )

/* Read/write lock tests cannot be used in combination with DLLs or CygWin
 */
#if !defined( LIBBDE_DLL_IMPORT ) && !defined( __CYGWIN__ )

/* Read/write lock tests require dlsym, POSIX threads and cannot be used with clang
 */
#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) && !defined( __clang__ )
#if defined( HAVE_PTHREAD_H ) && defined( HAVE_MULTI_THREAD_SUPPORT )

#define HAVE_BDE_TEST_RWLOCK_HOOKS	1

#endif /* defined( HAVE_PTHREAD_H ) && defined( HAVE_MULTI_THREAD_SUPPORT ) */
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) && !defined( __clang__ ) */
#endif /* !defined( LIBBDE_DLL_IMPORT ) && !defined( __CYGWIN__ ) */
#endif /* defined( __aarch64__ ) || defined( __x86__ ) || defined( __x86_64__ ) */
#endif /* defined( HAVE_MEMORY_TESTS ) */

#if defined( HAVE_BDE_TEST_RWLOCK_HOOKS )

extern int bde_test_pthread_rwlock_rdlock_attempts_before_fail;

extern int bde_test_pthread_rwlock_wrlock_attempts_before_fail;

extern int bde_test_pthread_rwlock_unlock_attempts_before_fail;

#endif /* defined( HAVE_BDE_TEST_RWLOCK_HOOKS ) */

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _BDE_TEST_RWLOCK_H ) */
