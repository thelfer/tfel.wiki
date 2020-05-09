/*!
 * \file   mfront/src/RousselierTanguyBesson2002StressCriterion.cxx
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

#include "MFront/BehaviourBrick/BrickUtilities.hxx"
#include "MFront/BehaviourBrick/OptionDescription.hxx"
#include "MFront/BehaviourBrick/StressPotential.hxx"
#include "TFEL/Raise.hxx"

#ifdef MFRONT_ADITIONNAL_LIBRARY
#include "MFront/BehaviourBrick/StressCriterionFactory.hxx"
#endif /* MFRONT_ADITIONNAL_LIBRARY */

#include "MFront/BehaviourBrick/RousselierTanguyBesson2002StressCriterion.hxx"

namespace mfront {

namespace bbrick {

RousselierTanguyBesson2002StressCriterion::RousselierTanguyBesson2002StressCriterion()
    : StandardPorousStressCriterionBase("RousselierTanguyBesson2002") {
} // end of
  // RousselierTanguyBesson2002StressCriterion::RousselierTanguyBesson2002StressCriterion

std::vector<mfront::BehaviourSymmetryType>
RousselierTanguyBesson2002StressCriterion::getSupportedBehaviourSymmetries()
    const {
  return {mfront::ISOTROPIC, mfront::ORTHOTROPIC};
} // end of
  // RousselierTanguyBesson2002StressCriterion::getSupportedBehaviourSymmetries()

std::vector<OptionDescription>
RousselierTanguyBesson2002StressCriterion::getOptions() const {
  auto opts = StressCriterionBase::getOptions();
  return opts;
} // end of RousselierTanguyBesson2002StressCriterion::getOptions()

StressCriterion::PorosityEffectOnFlowRule
RousselierTanguyBesson2002StressCriterion::getPorosityEffectOnFlowRule() const {
  return StressCriterion::STANDARD_POROSITY_CORRECTION_ON_FLOW_RULE;
}  // end of RousselierTanguyBesson2002StressCriterion::getPorosityEffectOnFlowRule()

RousselierTanguyBesson2002StressCriterion::
    ~RousselierTanguyBesson2002StressCriterion() = default;

#ifdef MFRONT_ADITIONNAL_LIBRARY

struct RousselierTanguyBesson2002StressCriterionProxy {
  RousselierTanguyBesson2002StressCriterionProxy() {
    auto &f = StressCriterionFactory::getFactory();
    f.addGenerator("RousselierTanguyBesson2002", [] {
      return std::make_shared<RousselierTanguyBesson2002StressCriterion>();
    });
  } // end of RousselierTanguyBesson2002StressCriterionProxy
};  // end of struct RousselierTanguyBesson2002StressCriterionProxy

static RousselierTanguyBesson2002StressCriterionProxy proxy;

#endif /* MFRONT_ADITIONNAL_LIBRARY */

} // end of namespace bbrick

} // end of namespace mfront
