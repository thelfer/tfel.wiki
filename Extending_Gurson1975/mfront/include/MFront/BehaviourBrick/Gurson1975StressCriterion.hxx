/*!
 * \file
 * mfront/include/MFront/BehaviourBrick/Gurson1975StressCriterion.hxx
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

#ifndef LIB_MFRONT_BEHAVIOURBRICK_GURSON_1975_STRESSCRITERION_HXX
#define LIB_MFRONT_BEHAVIOURBRICK_GURSON_1975_STRESSCRITERION_HXX

#include "MFront/BehaviourBrick/StandardPorousStressCriterionBase.hxx"

namespace mfront {

namespace bbrick {

/*!
 * \brief implementation of the Gurson1975 stress criterion
 */
struct Gurson1975StressCriterion : StandardPorousStressCriterionBase {
  /*!
   * \brief constructor
   */
  Gurson1975StressCriterion();

  std::vector<BehaviourSymmetry>
  getSupportedBehaviourSymmetries() const override;

  std::vector<OptionDescription> getOptions() const override;

  PorosityEffectOnFlowRule getPorosityEffectOnFlowRule() const override;
  //! \brief destructor
  ~Gurson1975StressCriterion() override;
}; // end of struct Gurson1975StressCriterion

} // end of namespace bbrick

} // end of namespace mfront

#endif /* LIB__MFRONT_BEHAVIOURBRICK_GURSON_1975_STRESSCRITERION_HXX */
