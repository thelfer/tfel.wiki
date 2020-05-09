/*!
* \file   GursonTvergaardNeedleman1982PerfectPlasticity_NumericalJacobian-generic.hxx
* \brief  This file declares the umat interface for the GursonTvergaardNeedleman1982PerfectPlasticity_NumericalJacobian behaviour law
* \author Thomas Helfer , Jérémy Hure , Mohamed Shokeir
* \date   Thomas Helfer , Jérémy Hure , Mohamed Shokeir
*/

#ifndef LIB_GENERIC_GURSONTVERGAARDNEEDLEMAN1982PERFECTPLASTICITY_NUMERICALJACOBIAN_HXX
#define LIB_GENERIC_GURSONTVERGAARDNEEDLEMAN1982PERFECTPLASTICITY_NUMERICALJACOBIAN_HXX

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
GursonTvergaardNeedleman1982PerfectPlasticity_NumericalJacobian_setOutOfBoundsPolicy(const int);

MFRONT_SHAREDOBJ int
GursonTvergaardNeedleman1982PerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_setParameter(const char *const,const double);

MFRONT_SHAREDOBJ int
GursonTvergaardNeedleman1982PerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_setUnsignedShortParameter(const char *const,const unsigned short);

MFRONT_SHAREDOBJ int
GursonTvergaardNeedleman1982PerfectPlasticity_NumericalJacobian_PlaneStress_setParameter(const char *const,const double);

MFRONT_SHAREDOBJ int
GursonTvergaardNeedleman1982PerfectPlasticity_NumericalJacobian_PlaneStress_setUnsignedShortParameter(const char *const,const unsigned short);

MFRONT_SHAREDOBJ int
GursonTvergaardNeedleman1982PerfectPlasticity_NumericalJacobian_setParameter(const char *const,const double);

MFRONT_SHAREDOBJ int
GursonTvergaardNeedleman1982PerfectPlasticity_NumericalJacobian_setUnsignedShortParameter(const char *const,const unsigned short);

/*!
 * \param[in,out] d: material data
 */
MFRONT_SHAREDOBJ int GursonTvergaardNeedleman1982PerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStrain(mfront_gb_BehaviourData* const);

/*!
 * \param[in,out] d: material data
 */
MFRONT_SHAREDOBJ int GursonTvergaardNeedleman1982PerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress(mfront_gb_BehaviourData* const);

/*!
 * \param[in,out] d: material data
 */
MFRONT_SHAREDOBJ int GursonTvergaardNeedleman1982PerfectPlasticity_NumericalJacobian_Axisymmetrical(mfront_gb_BehaviourData* const);

/*!
 * \param[in,out] d: material data
 */
MFRONT_SHAREDOBJ int GursonTvergaardNeedleman1982PerfectPlasticity_NumericalJacobian_PlaneStress(mfront_gb_BehaviourData* const);

/*!
 * \param[in,out] d: material data
 */
MFRONT_SHAREDOBJ int GursonTvergaardNeedleman1982PerfectPlasticity_NumericalJacobian_PlaneStrain(mfront_gb_BehaviourData* const);

/*!
 * \param[in,out] d: material data
 */
MFRONT_SHAREDOBJ int GursonTvergaardNeedleman1982PerfectPlasticity_NumericalJacobian_GeneralisedPlaneStrain(mfront_gb_BehaviourData* const);

/*!
 * \param[in,out] d: material data
 */
MFRONT_SHAREDOBJ int GursonTvergaardNeedleman1982PerfectPlasticity_NumericalJacobian_Tridimensional(mfront_gb_BehaviourData* const);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* LIB_GENERIC_GURSONTVERGAARDNEEDLEMAN1982PERFECTPLASTICITY_NUMERICALJACOBIAN_HXX */
