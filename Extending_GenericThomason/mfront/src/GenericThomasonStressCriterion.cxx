/*!
 * \file   mfront/src/GenericThomasonStressCriterion.cxx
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

#include "MFront/BehaviourBrick/GenericThomasonStressCriterion.hxx"

namespace mfront {

namespace bbrick {

GenericThomasonStressCriterion::GenericThomasonStressCriterion()
    : StandardPorousStressCriterionBase("GenericThomason") {
} // end of
  // GenericThomasonStressCriterion::GenericThomasonStressCriterion

std::vector<mfront::BehaviourSymmetryType>
GenericThomasonStressCriterion::getSupportedBehaviourSymmetries()
    const {
  return {mfront::ISOTROPIC, mfront::ORTHOTROPIC};
} // end of
  // GenericThomasonStressCriterion::getSupportedBehaviourSymmetries()

std::vector<OptionDescription>
GenericThomasonStressCriterion::getOptions() const {
  auto opts = StressCriterionBase::getOptions();
  return opts;
} // end of GenericThomasonStressCriterion::getOptions()

StressCriterion::PorosityEffectOnFlowRule
GenericThomasonStressCriterion::getPorosityEffectOnFlowRule() const {
  return StressCriterion::STANDARD_POROSITY_CORRECTION_ON_FLOW_RULE;
}  // end of GenericThomasonStressCriterion::getPorosityEffectOnFlowRule()

GenericThomasonStressCriterion::
    ~GenericThomasonStressCriterion() = default;

#ifdef MFRONT_ADITIONNAL_LIBRARY

struct GenericThomasonStressCriterionProxy {
  GenericThomasonStressCriterionProxy() {
    auto &f = StressCriterionFactory::getFactory();
    f.addGenerator("GenericThomason", [] {
      return std::make_shared<GenericThomasonStressCriterion>();
    });
  } // end of GenericThomasonStressCriterionProxy
};  // end of struct GenericThomasonStressCriterionProxy

static GenericThomasonStressCriterionProxy proxy;

#endif /* MFRONT_ADITIONNAL_LIBRARY */

} // end of namespace bbrick

} // end of namespace mfront
