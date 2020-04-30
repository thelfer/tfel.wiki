/*!
 * \file   include/TFEL/Material/Gurson1975StressCriterion.hxx
 * \brief
 * \author Thomas Helfer, Jérémy Hure, Mohamed Shokeir
 * \date   24/03/2020
 * \copyright Copyright (C) 2006-2018 CEA/DEN, EDF R&D. All rights
 * reserved.
 * This project is publicly released under either the GNU GPL Licence
 * or the CECILL-A licence. A copy of thoses licences are delivered
 * with the sources of TFEL. CEA or EDF may also distribute this
 * project under specific licensing conditions.
 */

#ifndef LIB_TFEL_MATERIAL_GURSON_1975_HXX
#define LIB_TFEL_MATERIAL_GURSON_1975_HXX

#include <iosfwd>
#include "TFEL/Math/stensor.hxx"
#include "TFEL/Math/st2tost2.hxx"

namespace tfel {

  namespace material {

    //! a simple alias
    template <typename StressStensor>
    using Gurson1975StressType = tfel::math::StensorNumType<StressStensor>;
    //! a simple alias
    template <typename StressStensor>
    using Gurson1975BaseType =
        tfel::typetraits::base_type<tfel::math::StensorNumType<StressStensor>>;
    //! a simple alias
    template <typename StressStensor>
    using Gurson1975PorosityType = Gurson1975BaseType<StressStensor>;
    //! a simple alias
    template <typename StressStensor>
    using Gurson1975InvertStressType =
        tfel::math::result_type<Gurson1975BaseType<StressStensor>,
                                Gurson1975StressType<StressStensor>,
                                tfel::math::OpDiv>;
    //! a simple alias
    template <typename StressStensor>
    using Gurson1975StressNormalType =
        tfel::math::stensor<tfel::math::StensorTraits<StressStensor>::dime,
                            Gurson1975BaseType<StressStensor>>;
    //! a simple alias
    template <typename StressStensor>
    using Gurson1975StressDerivativeWithRespectToPorosityType =
        Gurson1975StressType<StressStensor>;
    //! a simple alias
    template <typename StressStensor>
    using Gurson1975StressEigenTensorType =
        tfel::math::stensor<tfel::math::StensorTraits<StressStensor>::dime,
                            Gurson1975BaseType<StressStensor>>;
    //! a simple alias
    template <typename StressStensor>
    using Gurson1975StressSecondDerivativeType =
        tfel::math::st2tost2<tfel::math::StensorTraits<StressStensor>::dime,
                             Gurson1975InvertStressType<StressStensor>>;
    //! a simple alias
    template <typename StressStensor>
    using Gurson1975NormalDerivativeWithRespectToPorosityType =
        Gurson1975StressNormalType<StressStensor>;

    /*!
     * \brief parameters of the Gurson1975 criterion
     */
    template <typename StressStensor>
    struct Gurson1975StressCriterionParameters {
    };  // end of struct Gurson1975StressCriterionParameters

    /*!
     * \brief output operator
     * \param[out] os: output stream
     * \param[in] p: parameters
     */
    template <typename StressStensor>
    std::ostream& operator<<(
        std::ostream&, const Gurson1975StressCriterionParameters<StressStensor>&);

    /*!
     * \brief compute the Gurson1975 yield stress
     * \tparam StressStensor: type of the stress tensor
     * \param[in] sig: stress tensor
     * \param[in] f: porosity
     * \param[in] p: parameters
     * \param[in] seps: threshold for the equivalent stress.
     */
    template <typename StressStensor>
    Gurson1975StressType<StressStensor> computeGurson1975Stress(
        const StressStensor&,
        const Gurson1975PorosityType<StressStensor>,
        const Gurson1975StressCriterionParameters<StressStensor>&,
        const Gurson1975StressType<StressStensor>);
    /*!
     * \brief compute the Gurson1975 yield stress and the its first derivative
     * \tparam StressStensor: type of the stress tensor
     * \param[in] sig: stress tensor
     * \param[in] f: porosity
     * \param[in] p: parameters
     * \param[in] seps: threshold for the equivalent stress.
     */
    template <typename StressStensor>
    std::tuple<Gurson1975StressType<StressStensor>,
               Gurson1975StressNormalType<StressStensor>,
               Gurson1975StressDerivativeWithRespectToPorosityType<StressStensor>>
    computeGurson1975StressNormal(
        const StressStensor&,
        const Gurson1975PorosityType<StressStensor>,
        const Gurson1975StressCriterionParameters<StressStensor>&,
        const Gurson1975StressType<StressStensor>);
    /*!
     * \brief compute the Gurson1975 yield stress and its first and second
     * derivatives
     * \tparam StressStensor: type of the stress tensor
     * \param[in] sig: stress tensor
     * \param[in] f: porosity
     * \param[in] p: parameters
     * \param[in] seps: threshold for the equivalent stress.
     */
    template <typename StressStensor>
    std::tuple<Gurson1975StressType<StressStensor>,
               Gurson1975StressNormalType<StressStensor>,
               Gurson1975StressDerivativeWithRespectToPorosityType<StressStensor>,
               Gurson1975StressSecondDerivativeType<StressStensor>,
               Gurson1975NormalDerivativeWithRespectToPorosityType<StressStensor>>
    computeGurson1975StressSecondDerivative(
        const StressStensor&,
        const Gurson1975PorosityType<StressStensor>,
        const Gurson1975StressCriterionParameters<StressStensor>&,
        const Gurson1975StressType<StressStensor>);

  }  // end of namespace material

}  // end of namespace tfel

#include "TFEL/Material/Gurson1975StressCriterion.ixx"

#endif /* LIB_TFEL_MATERIAL_GURSON_1975_HXX */
