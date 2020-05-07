/*!
 * \file   include/TFEL/Material/Gurson1975StressCriterion.ixx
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

#ifndef LIB_TFEL_MATERIAL_GURSON_1975_IXX
#define LIB_TFEL_MATERIAL_GURSON_1975_IXX

#include <algorithm>
#include <cmath>
#include <ostream>
#include <tuple>
#include "TFEL/Math/power.hxx"
#include "TFEL/Math/General/IEEE754.hxx"
#include "TFEL/Math/ScalarNewtonRaphson.hxx"
#include "TFEL/Material/MaterialException.hxx"

namespace tfel {

namespace material {

template <typename StressStensor>
std::ostream &
operator<<(std::ostream &os,
           const Gurson1975StressCriterionParameters<StressStensor> &p) {
  return os;
} // end of operator <<

template <typename StressStensor>
Gurson1975StressType<StressStensor> computeGurson1975Stress(
    const StressStensor &sig, const Gurson1975PorosityType<StressStensor> f,
    const Gurson1975StressCriterionParameters<StressStensor> &,
    const Gurson1975StressType<StressStensor> seps) {
  using istress = Gurson1975InvertStressType<StressStensor>;
  using real = Gurson1975BaseType<StressStensor>;
  using size_type = unsigned short;
  /*
   * The Gurson equivalent $\sigma^{\star}$ stress satisfies:
   *
   * \[
   * S\left(\sigma^{\star}\right) = 0
   * \]
   *
   * with:
   *
   * \[
   * S\left(\sigma^{\star}\right) =
   *     \left(\frac{\sigma_{vM}}{\sigma^{\star}} \right)^2
   *     + 2 f \cosh\left( \frac{3\,\sigma_m}{2\,\sigma^{\star}}\right)
   *     - 1 - f^2
   * \]
   *
   * Here we use a Newton-Raphson algorithm to find the value of
   * $1/\sigma^{\star}$.
   */
  const auto seq = sigmaeq(sig);
  const auto pr = trace(sig) / 3;
  // square of the positive value
  const auto f2 = f * f;
  const auto seq2 = seq * seq;
  const auto pr2 = pr * pr;
  // special cases
  if (std::abs(pr) < seps) {
    const auto iomf = 1 / std::max(1 - f, real(1.e-12));
    return seq * iomf;
  }
  if (seq < seps) {
    const auto ifp = 1 / std::max(f, real(1.e-12));
    return std::abs(3 * pr / (2 * std::log(ifp)));
  }
  // Second order approximation (development of the hyperbolic cosine to the
  // second order)
  const auto x0 = std::sqrt(4 * (1 - f) * (1 - f) / (4 * seq2 + 9 * f * pr2));
  //
  const auto SdS = [seq2, pr, f, f2](const istress x) {
    const auto e = std::exp(3 * pr * x / 2);
    const auto ch = (e + 1 / e) / 2;
    const auto sh = (e - 1 / e) / 2;
    const auto S = seq2 * x * x + 2 * f * ch - 1 - f2;
    const auto dS = 2 * seq2 * x + 3 * f * pr * sh;
    return std::make_tuple(S, dS);
  };
  const auto c = [seps](const real, const istress dx, const istress x,
                        const size_type) {
    // d(1/y) = -dy/(y*y) => y*y*d(1/y) = -dy
    // so if I want |dy|<eps, |y*y*d(1/y)| must be lower than eps
    // Here, x is the inverse of the equivalent stress, so
    return 10 * std::abs(dx) < seps * std::abs(x * x);
  };
  const auto r = tfel::math::scalarNewtonRaphson(SdS, c, x0, size_type{100});
  if (!std::get<0>(r)) {
    throw(DivergenceException());
  }
  return 1 / std::get<1>(r);
} // end of computeGurson1975Stress

template <typename StressStensor>
std::tuple<Gurson1975StressType<StressStensor>,
           Gurson1975StressNormalType<StressStensor>,
           Gurson1975StressDerivativeWithRespectToPorosityType<StressStensor>>
computeGurson1975StressNormal(
    const StressStensor &sig, const Gurson1975PorosityType<StressStensor> f,
    const Gurson1975StressCriterionParameters<StressStensor> &p,
    const Gurson1975StressType<StressStensor> seps) {
  using normal = Gurson1975StressNormalType<StressStensor>;
  using namespace tfel::math;
  constexpr const auto id = normal::Id();
  const auto ss = computeGurson1975Stress(sig, f, p, seps);
  const auto iss = 1 / std::max(ss, seps);
  const auto seq = sigmaeq(sig);
  const auto pr = trace(sig) / 3;
  const auto e = exp(3 * pr * (iss / 2));
  const auto ch = (e + 1 / e) / 2;
  const auto sh = (e - 1 / e) / 2;
  // normal
  const auto dS_dss =
      (-2 * power<2>(seq) * iss - 3 * f * pr * sh) * power<2>(iss);
  const auto sgn = (dS_dss < 0) ? -1 : 1;
  const auto idS_dss =
      sgn * ((tfel::math::ieee754::fpclassify(dS_dss) == FP_ZERO)
                 ? 1 / seps
                 : 1 / std::abs(dS_dss));
  const auto dS_dsig = 3 * power<2>(iss) * deviator(sig) + //
                       f * iss * sh * id;
  const auto n = eval(-dS_dsig * idS_dss);

  // derivative of \(\sigma^{\star}\) with respect to \(f\)
  const auto dS_df = 2 * ch - 2 * f;
  const auto dss_df = -dS_df * idS_dss;
  // result
  return {ss, n, dss_df};
} // end of computeGurson1975StressNormal

template <typename StressStensor>
std::tuple<Gurson1975StressType<StressStensor>,
           Gurson1975StressNormalType<StressStensor>,
           Gurson1975StressDerivativeWithRespectToPorosityType<StressStensor>,
           Gurson1975StressSecondDerivativeType<StressStensor>,
           Gurson1975NormalDerivativeWithRespectToPorosityType<StressStensor>>
computeGurson1975StressSecondDerivative(
    const StressStensor &sig, const Gurson1975PorosityType<StressStensor> f,
    const Gurson1975StressCriterionParameters<StressStensor> &p,
    const Gurson1975StressType<StressStensor> seps) {
  constexpr const auto N = tfel::math::StensorTraits<StressStensor>::dime;
  constexpr const auto M = tfel::math::st2tost2<N,double>::M();
  using normal = Gurson1975StressNormalType<StressStensor>;
  using namespace tfel::math;
  
  constexpr const auto id = normal::Id();
  const auto s  = deviator(sig);
  const auto ss = computeGurson1975Stress(sig,f,p,seps);
  const auto iss = 1 / std::max(ss, seps);
  const auto seq = sigmaeq(sig);
  const auto pr = trace(sig) / 3;
  const auto e = exp(3 * pr * (iss / 2));
  const auto ch = (e + 1 / e) / 2;
  const auto sh = (e - 1 / e) / 2;
  // normal
  const auto dS_dss =
      (-2 * power<2>(seq) * iss - 3 * f * pr * sh) * power<2>(iss);
  const auto sgn = (dS_dss < 0) ? -1 : 1;
  const auto idS_dss =
      sgn * ((tfel::math::ieee754::fpclassify(dS_dss) == FP_ZERO)
                 ? 1 / seps
                 : 1 / std::abs(dS_dss));
  const auto dS_dsig = 3 * power<2>(iss) * s + //
                       f * iss * sh * id;
  const auto n = eval(-idS_dss * dS_dsig);
  // second derivative of the normal
  const auto d2S_dsig2 = (2 * M + ((f / 2) * ch * (id ^ id))) * power<2>(iss);
  const auto d2S_dsigdss =
      (-6 * iss * s - f * sh * id - 3 * (f / 2) * pr * iss * ch * id) *
      power<2>(iss);
  const auto d2S_dss2 = 6 * power<2>(seq) * power<4>(iss) + //
    6 * f * pr * power<3>(iss) * sh + //
    4.5 * f * power<2>(pr) * power<4>(iss) * ch;

  //const auto dn_dsig = - idS_dss * (d2S_dsig2 + (d2S_dsigdss ^ n)) + //
  //  power<2>(idS_dss) * ((d2S_dsigdss + (d2S_dss2 * n)) ^ dS_dsig);
  const auto dn_dsig = (- idS_dss * d2S_dsig2) + (idS_dss * ((-n ^ d2S_dsigdss) + (d2S_dsigdss ^ -n))) - ((idS_dss * d2S_dss2) * (-n ^ -n));
  //const auto dn_dsig = - idS_dss * (d2S_dsig2 + (d2S_dsigdss ^ n)) + //
  //  power<2>(idS_dss) * ((d2S_dsigdss + (d2S_dss2 * n)) ^ dS_dsig);

    // derivatives with respect to \(f\)
  const auto dS_df = 2 * (ch - f);
  const auto dss_df     = -dS_df * idS_dss;
  const auto d2S_dssdf  =  -3 * pr * power<2>(iss) * sh;  
  const auto d2S_dsigdf =  iss * sh * id;
  const auto dn_df      = -idS_dss * (d2S_dsigdf + (d2S_dsigdss * dss_df)) + //
                          power<2>(idS_dss) * ((d2S_dssdf + (d2S_dss2 * dss_df)) * dS_dsig);
  //const auto dn_df = - idS_dss * (d2S_dsigdf + (d2S_dssdf * n)) + //
  //  power<2>(idS_dss) * ((d2S_dsigdss + (d2S_dss2 * n)) * dS_df);

  return {ss, n, dss_df, dn_dsig, dn_df};
} // end of computeGurson1975SecondDerivative

} // end of namespace material

} // end of namespace tfel

#endif /* LIB_TFEL_MATERIAL_GURSON_1975_IXX */
