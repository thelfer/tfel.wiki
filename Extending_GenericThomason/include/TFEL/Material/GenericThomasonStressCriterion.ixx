/*!
 * \file   include/TFEL/Material/GenericThomasonStressCriterion.ixx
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

#ifndef LIB_TFEL_MATERIAL_GENERIC_THOMASON_IXX
#define LIB_TFEL_MATERIAL_GENERIC_THOMASON_IXX

#include <cmath>
#include <ostream>
#include <algorithm>
#include "TFEL/Math/tmatrix.hxx"
#include "TFEL/Math/tvector.hxx"

namespace tfel {

  namespace material {

    template <typename StressStensor>
    std::ostream& operator<<(std::ostream& os,
                             const GenericThomasonStressCriterionParameters<StressStensor>& p) {
      os << "{A: " << p.A << "}";
      return os;
    }  // end of operator <<

    template <typename StressStensor>
    GenericThomasonStressType<StressStensor> computeGenericThomasonStress(
        const StressStensor& sig,
        const GenericThomasonPorosityType<StressStensor> f,
        const GenericThomasonStressCriterionParameters<StressStensor>& p,
        const GenericThomasonStressType<StressStensor> seps) {
      using real = GenericThomasonBaseType<StressStensor>;
      tfel::math::tvector<3u, real> vp;
      sig.computeEigenValues(vp);
      const auto indmax = [&vp]() -> unsigned short {
        if ((vp(1) >= vp(0)) && (vp(1) >= vp(2))) {
          return 1;
        }
        if ((vp(2) >= vp(0)) && (vp(2) >= vp(1))) {
          return 2;
        }
        return 0;
      }();
      const auto ss = p.A * std::max(vp(indmax), seps);
      return ss;
    }  // end of computeGenericThomasonYieldStress

    template <typename StressStensor>
    std::tuple<GenericThomasonStressType<StressStensor>,
               GenericThomasonStressNormalType<StressStensor>,
               GenericThomasonStressDerivativeWithRespectToPorosityType<StressStensor>>
    computeGenericThomasonStressNormal(
        const StressStensor& sig,
        const GenericThomasonPorosityType<StressStensor> f,
        const GenericThomasonStressCriterionParameters<StressStensor>& p,
        const GenericThomasonStressType<StressStensor> seps) {
      using real = GenericThomasonBaseType<StressStensor>;
      tfel::math::tmatrix<3u, 3u, real> mp;
      tfel::math::tvector<3u, real> vp;
      sig.computeEigenVectors(vp,mp);
      const auto indmax = [&vp]() -> unsigned short {
        if ((vp(1) >= vp(0)) && (vp(1) >= vp(2))) {
          return 1;
        }
        if ((vp(2) >= vp(0)) && (vp(2) >= vp(1))) {
          return 2;
        }
        return 0;
      }();
      GenericThomasonStressNormalType<StressStensor> ds[3];
      std::tie(ds[0], ds[1], ds[2]) = sig.computeEigenTensors(mp);
      const auto ss = p.A * std::max(vp(indmax), seps);
      const auto dss_dsig = p.A * ds[indmax];
      const auto dss_df = GenericThomasonStressDerivativeWithRespectToPorosityType<StressStensor>{};
      return {ss, dss_dsig, dss_df};
    }  // end of computeGenericThomasonStressNormal

    template <typename StressStensor>
    std::tuple<GenericThomasonStressType<StressStensor>,
               GenericThomasonStressNormalType<StressStensor>,
               GenericThomasonStressDerivativeWithRespectToPorosityType<StressStensor>,
               GenericThomasonStressSecondDerivativeType<StressStensor>,
               GenericThomasonNormalDerivativeWithRespectToPorosityType<StressStensor>>
    computeGenericThomasonStressSecondDerivative(
        const StressStensor& sig,
        const GenericThomasonPorosityType<StressStensor> f,
        const GenericThomasonStressCriterionParameters<StressStensor>& p,
        const GenericThomasonStressType<StressStensor> seps) {
      constexpr const auto N = tfel::math::StensorTraits<StressStensor>::dime;
      using stress = GenericThomasonStressType<StressStensor>;
      using real = GenericThomasonBaseType<StressStensor>;

      tfel::math::tmatrix<3u, 3u, real> mp;
      tfel::math::tvector<3u, stress> vp;
      sig.computeEigenVectors(vp,mp);
      const auto indmax = [&vp]() -> unsigned short {
        if ((vp(1) >= vp(0)) && (vp(1) >= vp(2))) {
          return 1;
        }
        if ((vp(2) >= vp(0)) && (vp(2) >= vp(1))) {
          return 2;
        }
        return 0;
      }();
      GenericThomasonStressNormalType<StressStensor> ds[3];
      std::tie(ds[0], ds[1], ds[2]) = sig.computeEigenTensors(mp);
      GenericThomasonStressSecondDerivativeType<StressStensor> dn[3];
      tfel::math::stensor<N, real>::computeEigenTensorsDerivatives(dn[0], dn[1], dn[2], vp, mp,
                                                                   1.e-7);
      const auto ss = p.A * std::max(vp(indmax), seps);
      const auto dss_dsig = p.A * ds[indmax];
      const auto dss_df = GenericThomasonStressDerivativeWithRespectToPorosityType<StressStensor>{};
      const auto d2ss_dsig2 = p.A * dn[indmax];
      const auto d2ss_dsigdf =
          GenericThomasonNormalDerivativeWithRespectToPorosityType<StressStensor>{};
      return {ss, dss_dsig, dss_df, d2ss_dsig2, d2ss_dsigdf};
    }  // end of computeGenericThomasonSecondDerivative

  }  // end of namespace material

}  // end of namespace tfel

#endif /* LIB_TFEL_MATERIAL_GENERIC_THOMASON_IXX */
