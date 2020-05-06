/*!
 * \file
 * mfront/include/MFront/BehaviourBrick/GenericThomasonStressCriterion.hxx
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

#ifndef LIB_MFRONT_BEHAVIOURBRICK_GENERIC_THOMASON_STRESSCRITERION_HXX
#define LIB_MFRONT_BEHAVIOURBRICK_GENERIC_THOMASON_STRESSCRITERION_HXX

#include "MFront/BehaviourBrick/StandardPorousStressCriterionBase.hxx"

namespace mfront {

namespace bbrick {

/*!
 * \brief implementation of the GenericThomason stress criterion
 */
struct GenericThomasonStressCriterion : StandardPorousStressCriterionBase {
  /*!
   * \brief constructor
   */
  GenericThomasonStressCriterion();

  std::vector<BehaviourSymmetry>
  getSupportedBehaviourSymmetries() const override;

  std::vector<OptionDescription> getOptions() const override;

  PorosityEffectOnFlowRule getPorosityEffectOnFlowRule() const override;

  //! \brief destructor
  ~GenericThomasonStressCriterion() override;
}; // end of struct GenericThomasonStressCriterion

} // end of namespace bbrick

} // end of namespace mfront

#endif /* LIB__MFRONT_BEHAVIOURBRICK_GENERIC_THOMASON_STRESSCRITERION_HXX */
