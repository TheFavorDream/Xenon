/*

	Use this file to change the behaviors of Xenon,  you can overwrite:
	Xenon Data structures with your own implementation
	New/Delete operators with your own implementation
	Asserations and logging behavior
	Vectors & Matrices

*/


#pragma once

/*
	use this macro to interface Xenon's logging with your engines logging
	Define XE_LOG_ASSERT_IMPL  "Your implementation of assertion"
	Define XE_LOG_ERROR_IMPL   "Your implementation of error logging"
	Define XE_LOG_WARNS_IMPL   "Your implementation of warnings logging"
	Define XE_LOG_INFO_IMPL    "Your implementation of Info logging"

*/

//#define XE_LOG_ASSERT_IMPL(x, a)
//#define XE_LOG_ERROR_IMPL(x)
//#define XE_LOG_WARNS_IMPL(x)
//#define XE_LOG_INFO_IMPL(x)


/*
	Use this macro to overwrite Xenon's Default internal vector with your own vectors.
	you can overwrite each vector type seperatly
*/

//#define XE_VEC2_IMPL
//#define XE_VEC3_IMPL
//#define XE_VEC4_IMPL


/*
	Use this macro to change the behavior of new and malloc.
	this overwrite will be valid in all Xenon and will not have any effect to other units.
*/

//#define XE_NEW_IMPL(size)
//#define XE_DELETE_IMPL(pointer)
