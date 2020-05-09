/*!
* \file   Gurson1975PerfectPlasticity-generic.hxx
* \brief  This file declares the umat interface for the Gurson1975PerfectPlasticity behaviour law
* \author Thomas Helfer , Jérémy Hure , Mohamed Shokeir
* \date   Thomas Helfer , Jérémy Hure , Mohamed Shokeir
*/

#ifndef LIB_GENERIC_GURSON1975PERFECTPLASTICITY_HXX
#define LIB_GENERIC_GURSON1975PERFECTPLASTICITY_HXX

#include"TFEL/Config/TFELConfig.hxx"
#include"MFront/GenericBehaviour/BehaviourData.h"

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif /* NOMINMAX */
#include <windows.h>
#ifdef small
#undef small
#endif /* small */
#endif /* _WIN32 */

#ifndef MFRONT_SHAREDOBJ
#define MFRONT_SHAREDOBJ TFEL_VISIBILITY_EXPORT
#endif /* MFRONT_SHAREDOBJ */

#ifdef __cplusplus
extern "C"{
#endif /* __cplusplus */

MFRONT_SHAREDOBJ void
Gurson1975PerfectPlasticity_setOutOfBoundsPolicy(const int);

MFRONT_SHAREDOBJ int
Gurson1975PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_setParameter(const char *const,const double);

MFRONT_SHAREDOBJ int
Gurson1975PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_setUnsignedShortParameter(const char *const,const unsigned short);

MFRONT_SHAREDOBJ int
Gurson1975PerfectPlasticity_PlaneStress_setParameter(const char *const,const double);

MFRONT_SHAREDOBJ int
Gurson1975PerfectPlasticity_PlaneStress_setUnsignedShortParameter(const char *const,const unsigned short);

MFRONT_SHAREDOBJ int
Gurson1975PerfectPlasticity_setParameter(const char *const,const double);

MFRONT_SHAREDOBJ int
Gurson1975PerfectPlasticity_setUnsignedShortParameter(const char *const,const unsigned short);

/*!
 * \param[in,out] d: material data
 */
MFRONT_SHAREDOBJ int Gurson1975PerfectPlasticity_AxisymmetricalGeneralisedPlaneStrain(mfront_gb_BehaviourData* const);

/*!
 * \param[in,out] d: material data
 */
MFRONT_SHAREDOBJ int Gurson1975PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress(mfront_gb_BehaviourData* const);

/*!
 * \param[in,out] d: material data
 */
MFRONT_SHAREDOBJ int Gurson1975PerfectPlasticity_Axisymmetrical(mfront_gb_BehaviourData* const);

/*!
 * \param[in,out] d: material data
 */
MFRONT_SHAREDOBJ int Gurson1975PerfectPlasticity_PlaneStress(mfront_gb_BehaviourData* const);

/*!
 * \param[in,out] d: material data
 */
MFRONT_SHAREDOBJ int Gurson1975PerfectPlasticity_PlaneStrain(mfront_gb_BehaviourData* const);

/*!
 * \param[in,out] d: material data
 */
MFRONT_SHAREDOBJ int Gurson1975PerfectPlasticity_GeneralisedPlaneStrain(mfront_gb_BehaviourData* const);

/*!
 * \param[in,out] d: material data
 */
MFRONT_SHAREDOBJ int Gurson1975PerfectPlasticity_Tridimensional(mfront_gb_BehaviourData* const);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* LIB_GENERIC_GURSON1975PERFECTPLASTICITY_HXX */
