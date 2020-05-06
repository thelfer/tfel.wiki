/*!
 * \file   include/TFEL/Material/GenericThomasonStressCriterion.hxx
 * \brief
 * \author Thomas Helfer, Jérémy Hure, Mohamed Shokeir
 * \date   14/04/2020
 * \copyright Copyright (C) 2006-2018 CEA/DEN, EDF R&D. All rights
 * reserved.
 * This project is publicly released under either the GNU GPL Licence
 * or the CECILL-A licence. A copy of thoses licences are delivered
 * with the sources of TFEL. CEA or EDF may also distribute this
 * project under specific licensing conditions.
 */

#ifndef LIB_TFEL_MATERIAL_GENERIC_THOMASON_HXX
#define LIB_TFEL_MATERIAL_GENERIC_THOMASON_HXX

#include <tuple>
#include <iosfwd>
#include "TFEL/Math/stensor.hxx"
#include "TFEL/Math/st2tost2.hxx"

namespace tfel {

  namespace material {

    //! a simple alias
    template <typename StressStensor>
    using GenericThomasonStressType = tfel::math::StensorNumType<StressStensor>;
    //! a simple alias
    template <typename StressStensor>
    using GenericThomasonBaseType =
        tfel::typetraits::base_type<tfel::math::StensorNumType<StressStensor>>;
    //! a simple alias
    template <typename StressStensor>
    using GenericThomasonPorosityType = GenericThomasonBaseType<StressStensor>;
    //! a simple alias
    template <typename StressStensor>
    using GenericThomasonInvertStressType =
        tfel::math::result_type<GenericThomasonBaseType<StressStensor>,
                                GenericThomasonStressType<StressStensor>,
                                tfel::math::OpDiv>;
    //! a simple alias
    template <typename StressStensor>
    using GenericThomasonStressNormalType =
        tfel::math::stensor<tfel::math::StensorTraits<StressStensor>::dime,
                            GenericThomasonBaseType<StressStensor>>;
    //! a simple alias
    template <typename StressStensor>
    using GenericThomasonStressDerivativeWithRespectToPorosityType =
        GenericThomasonStressType<StressStensor>;
    //! a simple alias
    template <typename StressStensor>
    using GenericThomasonStressEigenTensorType =
        tfel::math::stensor<tfel::math::StensorTraits<StressStensor>::dime,
                            GenericThomasonBaseType<StressStensor>>;
    //! a simple alias
    template <typename StressStensor>
    using GenericThomasonStressSecondDerivativeType =
        tfel::math::st2tost2<tfel::math::StensorTraits<StressStensor>::dime,
                             GenericThomasonInvertStressType<StressStensor>>;
    //! a simple alias
    template <typename StressStensor>
    using GenericThomasonNormalDerivativeWithRespectToPorosityType =
        GenericThomasonStressNormalType<StressStensor>;

    /*!
     * \brief parameters of the GenericThomason criterion
     */
    template <typename StressStensor>
    struct GenericThomasonStressCriterionParameters {
      //! a simple alias
      using stress = GenericThomasonStressType<StressStensor>;
      //! a simple alias
      using real = GenericThomasonBaseType<StressStensor>;
      //! \brief \f$Cf\f$ material property
      real A;
    };  // end of struct GenericThomasonStressCriterionParameters

    /*!
     * \brief output operator
     * \param[out] os: output stream
     * \param[in] p: parameters
     */
    template <typename StressStensor>
    std::ostream& operator<<(
        std::ostream&, const GenericThomasonStressCriterionParameters<StressStensor>&);

    /*!
     * \brief compute the GenericThomason yield stress
     * \tparam StressStensor: type of the stress tensor
     * \param[in] sig: stress tensor
     * \param[in] f: porosity
     * \param[in] p: parameters
     * \param[in] seps: threshold for the equivalent stress.
     */
    template <typename StressStensor>
    GenericThomasonStressType<StressStensor> computeGenericThomasonStress(
        const StressStensor&,
        const GenericThomasonPorosityType<StressStensor>,
        const GenericThomasonStressCriterionParameters<StressStensor>&,
        const GenericThomasonStressType<StressStensor>);
    /*!
     * \brief compute the GenericThomason yield stress and the its first derivative
     * \tparam StressStensor: type of the stress tensor
     * \param[in] sig: stress tensor
     * \param[in] f: porosity
     * \param[in] p: parameters
     * \param[in] seps: threshold for the equivalent stress.
     */
    template <typename StressStensor>
    std::tuple<GenericThomasonStressType<StressStensor>,
               GenericThomasonStressNormalType<StressStensor>,
               GenericThomasonStressDerivativeWithRespectToPorosityType<StressStensor>>
    computeGenericThomasonStressNormal(
        const StressStensor&,
        const GenericThomasonPorosityType<StressStensor>,
        const GenericThomasonStressCriterionParameters<StressStensor>&,
        const GenericThomasonStressType<StressStensor>);
    /*!
     * \brief compute the GenericThomason yield stress and its first and second
     * derivatives
     * \tparam StressStensor: type of the stress tensor
     * \param[in] sig: stress tensor
     * \param[in] f: porosity
     * \param[in] p: parameters
     * \param[in] seps: threshold for the equivalent stress.
     */
    template <typename StressStensor>
    std::tuple<GenericThomasonStressType<StressStensor>,
               GenericThomasonStressNormalType<StressStensor>,
               GenericThomasonStressDerivativeWithRespectToPorosityType<StressStensor>,
               GenericThomasonStressSecondDerivativeType<StressStensor>,
               GenericThomasonNormalDerivativeWithRespectToPorosityType<StressStensor>>
    computeGenericThomasonStressSecondDerivative(
        const StressStensor&,
        const GenericThomasonPorosityType<StressStensor>,
        const GenericThomasonStressCriterionParameters<StressStensor>&,
        const GenericThomasonStressType<StressStensor>);

  }  // end of namespace material

}  // end of namespace tfel

#include "TFEL/Material/GenericThomasonStressCriterion.ixx"

#endif /* LIB_TFEL_MATERIAL_GENERIC_THOMASON_HXX */
