/*!
 * \file   mfront/src/GursonTvergaardNeedleman1982StressCriterion.cxx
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

#include "MFront/BehaviourBrick/GursonTvergaardNeedleman1982StressCriterion.hxx"

namespace mfront {

namespace bbrick {

GursonTvergaardNeedleman1982StressCriterion::GursonTvergaardNeedleman1982StressCriterion()
    : StandardPorousStressCriterionBase("GursonTvergaardNeedleman1982") {
} // end of
  // GursonTvergaardNeedleman1982StressCriterion::GursonTvergaardNeedleman1982StressCriterion

std::vector<mfront::BehaviourSymmetryType>
GursonTvergaardNeedleman1982StressCriterion::getSupportedBehaviourSymmetries()
    const {
  return {mfront::ISOTROPIC, mfront::ORTHOTROPIC};
} // end of
  // GursonTvergaardNeedleman1982StressCriterion::getSupportedBehaviourSymmetries()

std::vector<OptionDescription>
GursonTvergaardNeedleman1982StressCriterion::getOptions() const {
  auto opts = StressCriterionBase::getOptions();
  return opts;
} // end of GursonTvergaardNeedleman1982StressCriterion::getOptions()

GursonTvergaardNeedleman1982StressCriterion::
    ~GursonTvergaardNeedleman1982StressCriterion() = default;

#ifdef MFRONT_ADITIONNAL_LIBRARY

struct GursonTvergaardNeedleman1982StressCriterionProxy {
  GursonTvergaardNeedleman1982StressCriterionProxy() {
    auto &f = StressCriterionFactory::getFactory();
    f.addGenerator("GursonTvergaardNeedleman1982", [] {
      return std::make_shared<GursonTvergaardNeedleman1982StressCriterion>();
    });
  } // end of GursonTvergaardNeedleman1982StressCriterionProxy
};  // end of struct GursonTvergaardNeedleman1982StressCriterionProxy

static GursonTvergaardNeedleman1982StressCriterionProxy proxy;

#endif /* MFRONT_ADITIONNAL_LIBRARY */

} // end of namespace bbrick

} // end of namespace mfront
