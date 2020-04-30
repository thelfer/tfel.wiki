/*!
 * \file   mfront/src/Gurson1975StressCriterion.cxx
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

#include "MFront/BehaviourBrick/BrickUtilities.hxx"
#include "MFront/BehaviourBrick/OptionDescription.hxx"
#include "MFront/BehaviourBrick/StressPotential.hxx"
#include "TFEL/Raise.hxx"

#ifdef MFRONT_ADITIONNAL_LIBRARY
#include "MFront/BehaviourBrick/StressCriterionFactory.hxx"
#endif /* MFRONT_ADITIONNAL_LIBRARY */

#include "MFront/BehaviourBrick/Gurson1975StressCriterion.hxx"

namespace mfront {

namespace bbrick {

Gurson1975StressCriterion::Gurson1975StressCriterion()
    : StandardPorousStressCriterionBase("Gurson1975") {} // end of
// Gurson1975StressCriterion::Gurson1975StressCriterion

std::vector<mfront::BehaviourSymmetryType>
Gurson1975StressCriterion::getSupportedBehaviourSymmetries() const {
  return {mfront::ISOTROPIC, mfront::ORTHOTROPIC};
} // end of
// Gurson1975StressCriterion::getSupportedBehaviourSymmetries()

std::vector<OptionDescription> Gurson1975StressCriterion::getOptions() const {
  auto opts = StressCriterionBase::getOptions();
  return opts;
} // end of Gurson1975StressCriterion::getOptions()

StressCriterion::PorosityEffectOnFlowRule
Gurson1975StressCriterion::getPorosityEffectOnFlowRule() const {
  return STANDARD_POROSITY_CORRECTION_ON_FLOW_RULE;
}

Gurson1975StressCriterion::~Gurson1975StressCriterion() = default;

#ifdef MFRONT_ADITIONNAL_LIBRARY

struct Gurson1975StressCriterionProxy {
  Gurson1975StressCriterionProxy() {
    auto &f = StressCriterionFactory::getFactory();
    f.addGenerator("Gurson1975", [] {
      return std::make_shared<Gurson1975StressCriterion>();
    });
  } // end of Gurson1975StressCriterionProxy
};  // end of struct Gurson1975StressCriterionProxy

static Gurson1975StressCriterionProxy proxy;

#endif /* MFRONT_ADITIONNAL_LIBRARY */

} // end of namespace bbrick

} // end of namespace mfront
