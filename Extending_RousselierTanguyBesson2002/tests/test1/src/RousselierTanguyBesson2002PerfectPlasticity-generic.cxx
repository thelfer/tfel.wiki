/*!
* \file   RousselierTanguyBesson2002PerfectPlasticity-generic.cxx
* \brief  This file implements the umat interface for the RousselierTanguyBesson2002PerfectPlasticity behaviour law
* \author Thomas Helfer , Jérémy Hure , Mohamed Shokeir
* \date   Thomas Helfer , Jérémy Hure , Mohamed Shokeir
*/

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif /* NOMINMAX */
#include <windows.h>
#ifdef small
#undef small
#endif /* small */
#endif /* _WIN32 */

#ifndef MFRONT_SHAREDOBJ
#define MFRONT_SHAREDOBJ TFEL_VISIBILITY_EXPORT
#endif /* MFRONT_SHAREDOBJ */

#include<iostream>
#include<cstdlib>
#include"TFEL/Material/OutOfBoundsPolicy.hxx"
#include"TFEL/Material/RousselierTanguyBesson2002PerfectPlasticity.hxx"
#include"MFront/GenericBehaviour/Integrate.hxx"

#include"MFront/GenericBehaviour/RousselierTanguyBesson2002PerfectPlasticity-generic.hxx"

static tfel::material::OutOfBoundsPolicy&
RousselierTanguyBesson2002PerfectPlasticity_getOutOfBoundsPolicy(){
using namespace tfel::material;
static OutOfBoundsPolicy policy = None;
return policy;
}

#ifdef __cplusplus
extern "C"{
#endif /* __cplusplus */

MFRONT_SHAREDOBJ const char* 
RousselierTanguyBesson2002PerfectPlasticity_build_id = "";

MFRONT_SHAREDOBJ const char* 
RousselierTanguyBesson2002PerfectPlasticity_mfront_ept = "RousselierTanguyBesson2002PerfectPlasticity";

MFRONT_SHAREDOBJ const char* 
RousselierTanguyBesson2002PerfectPlasticity_tfel_version = "3.4.0-dev";

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_mfront_mkt = 1u;

MFRONT_SHAREDOBJ const char *
RousselierTanguyBesson2002PerfectPlasticity_mfront_interface = "Generic";

MFRONT_SHAREDOBJ const char *
RousselierTanguyBesson2002PerfectPlasticity_src = "RousselierTanguyBesson2002PerfectPlasticity.mfront";

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_nModellingHypotheses = 7u;

MFRONT_SHAREDOBJ const char * 
RousselierTanguyBesson2002PerfectPlasticity_ModellingHypotheses[7u] = {"AxisymmetricalGeneralisedPlaneStrain",
"AxisymmetricalGeneralisedPlaneStress",
"Axisymmetrical",
"PlaneStress",
"PlaneStrain",
"GeneralisedPlaneStrain",
"Tridimensional"};

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_nMainVariables = 1;
MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_nGradients = 1;

MFRONT_SHAREDOBJ int RousselierTanguyBesson2002PerfectPlasticity_GradientsTypes[1] = {1};
MFRONT_SHAREDOBJ const char * RousselierTanguyBesson2002PerfectPlasticity_Gradients[1] = {"Strain"};
MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_nThermodynamicForces = 1;

MFRONT_SHAREDOBJ int RousselierTanguyBesson2002PerfectPlasticity_ThermodynamicForcesTypes[1] = {1};
MFRONT_SHAREDOBJ const char * RousselierTanguyBesson2002PerfectPlasticity_ThermodynamicForces[1] = {"Stress"};
MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_nTangentOperatorBlocks = 2;

MFRONT_SHAREDOBJ const char * RousselierTanguyBesson2002PerfectPlasticity_TangentOperatorBlocks[2] = {"Stress",
"Strain"};
MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_BehaviourType = 1u;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_BehaviourKinematic = 1u;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_SymmetryType = 0u;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_ElasticSymmetryType = 0u;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_UsableInPurelyImplicitResolution = 1;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_nMaterialProperties = 0u;

MFRONT_SHAREDOBJ const char * const *RousselierTanguyBesson2002PerfectPlasticity_MaterialProperties = nullptr;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_nInternalStateVariables = 3;
MFRONT_SHAREDOBJ const char * RousselierTanguyBesson2002PerfectPlasticity_InternalStateVariables[3] = {"ElasticStrain",
"EquivalentPlasticStrain","Porosity"};
MFRONT_SHAREDOBJ int RousselierTanguyBesson2002PerfectPlasticity_InternalStateVariablesTypes [] = {1,0,0};

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_nExternalStateVariables = 0;
MFRONT_SHAREDOBJ const char * const * RousselierTanguyBesson2002PerfectPlasticity_ExternalStateVariables = nullptr;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_nParameters = 13;
MFRONT_SHAREDOBJ const char * RousselierTanguyBesson2002PerfectPlasticity_Parameters[13] = {"numerical_jacobian_epsilon",
"RelativeValueForTheEquivalentStressLowerBoundDefinition","epsilon","theta","YoungModulus","PoissonRatio",
"YieldStrength","RousselierTanguyBessonYieldCriterion_DR","RousselierTanguyBessonYieldCriterion_qR","minimal_time_step_scaling_factor","maximal_time_step_scaling_factor",
"iterMax","jacobianComparisonCriterion"};
MFRONT_SHAREDOBJ int RousselierTanguyBesson2002PerfectPlasticity_ParametersTypes [] = {0,0,0,0,0,0,0,0,0,0,0,2,0};

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_numerical_jacobian_epsilon_ParameterDefaultValue = 1e-08;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_RelativeValueForTheEquivalentStressLowerBoundDefinition_ParameterDefaultValue = 1e-12;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_epsilon_ParameterDefaultValue = 1e-14;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_theta_ParameterDefaultValue = 1;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_YoungModulus_ParameterDefaultValue = 200000000000;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_PoissonRatio_ParameterDefaultValue = 0.3;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_YieldStrength_ParameterDefaultValue = 150000000;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_RousselierTanguyBessonYieldCriterion_DR_ParameterDefaultValue = 1.79;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_RousselierTanguyBessonYieldCriterion_qR_ParameterDefaultValue = 0.74;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_minimal_time_step_scaling_factor_ParameterDefaultValue = 0.1;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_maximal_time_step_scaling_factor_ParameterDefaultValue = 1.7976931348623e+308;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_iterMax_ParameterDefaultValue  = 100;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_jacobianComparisonCriterion_ParameterDefaultValue = 1e-14;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_requiresStiffnessTensor = 0;
MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_requiresThermalExpansionCoefficientTensor = 0;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_UsableInPurelyImplicitResolution = 1;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_nMaterialProperties = 0u;

MFRONT_SHAREDOBJ const char * const *RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_MaterialProperties = nullptr;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_nInternalStateVariables = 4;
MFRONT_SHAREDOBJ const char * RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_InternalStateVariables[4] = {"ElasticStrain",
"EquivalentPlasticStrain","Porosity","AxialStrain"};
MFRONT_SHAREDOBJ int RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_InternalStateVariablesTypes [] = {1,0,0,0};

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_nExternalStateVariables = 1;
MFRONT_SHAREDOBJ const char * RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_ExternalStateVariables[1] = {"AxialStress"};
MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_nParameters = 13;
MFRONT_SHAREDOBJ const char * RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_Parameters[13] = {"numerical_jacobian_epsilon",
"RelativeValueForTheEquivalentStressLowerBoundDefinition","epsilon","theta","YoungModulus","PoissonRatio",
"YieldStrength","RousselierTanguyBessonYieldCriterion_DR","RousselierTanguyBessonYieldCriterion_qR","minimal_time_step_scaling_factor","maximal_time_step_scaling_factor",
"iterMax","jacobianComparisonCriterion"};
MFRONT_SHAREDOBJ int RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_ParametersTypes [] = {0,0,0,0,0,0,0,0,0,0,0,2,0};

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_numerical_jacobian_epsilon_ParameterDefaultValue = 1e-08;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_RelativeValueForTheEquivalentStressLowerBoundDefinition_ParameterDefaultValue = 1e-12;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_epsilon_ParameterDefaultValue = 1e-14;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_theta_ParameterDefaultValue = 1;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_YoungModulus_ParameterDefaultValue = 200000000000;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_PoissonRatio_ParameterDefaultValue = 0.3;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_YieldStrength_ParameterDefaultValue = 150000000;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_RousselierTanguyBessonYieldCriterion_DR_ParameterDefaultValue = 1.79;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_RousselierTanguyBessonYieldCriterion_qR_ParameterDefaultValue = 0.74;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_minimal_time_step_scaling_factor_ParameterDefaultValue = 0.1;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_maximal_time_step_scaling_factor_ParameterDefaultValue = 1.7976931348623e+308;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_iterMax_ParameterDefaultValue  = 100;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_jacobianComparisonCriterion_ParameterDefaultValue = 1e-14;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_requiresStiffnessTensor = 0;
MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_requiresThermalExpansionCoefficientTensor = 0;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_UsableInPurelyImplicitResolution = 1;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_nMaterialProperties = 0u;

MFRONT_SHAREDOBJ const char * const *RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_MaterialProperties = nullptr;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_nInternalStateVariables = 4;
MFRONT_SHAREDOBJ const char * RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_InternalStateVariables[4] = {"ElasticStrain",
"EquivalentPlasticStrain","Porosity","AxialStrain"};
MFRONT_SHAREDOBJ int RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_InternalStateVariablesTypes [] = {1,0,0,0};

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_nExternalStateVariables = 0;
MFRONT_SHAREDOBJ const char * const * RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_ExternalStateVariables = nullptr;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_nParameters = 13;
MFRONT_SHAREDOBJ const char * RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_Parameters[13] = {"numerical_jacobian_epsilon",
"RelativeValueForTheEquivalentStressLowerBoundDefinition","epsilon","theta","YoungModulus","PoissonRatio",
"YieldStrength","RousselierTanguyBessonYieldCriterion_DR","RousselierTanguyBessonYieldCriterion_qR","minimal_time_step_scaling_factor","maximal_time_step_scaling_factor",
"iterMax","jacobianComparisonCriterion"};
MFRONT_SHAREDOBJ int RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_ParametersTypes [] = {0,0,0,0,0,0,0,0,0,0,0,2,0};

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_numerical_jacobian_epsilon_ParameterDefaultValue = 1e-08;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_RelativeValueForTheEquivalentStressLowerBoundDefinition_ParameterDefaultValue = 1e-12;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_epsilon_ParameterDefaultValue = 1e-14;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_theta_ParameterDefaultValue = 1;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_YoungModulus_ParameterDefaultValue = 200000000000;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_PoissonRatio_ParameterDefaultValue = 0.3;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_YieldStrength_ParameterDefaultValue = 150000000;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_RousselierTanguyBessonYieldCriterion_DR_ParameterDefaultValue = 1.79;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_RousselierTanguyBessonYieldCriterion_qR_ParameterDefaultValue = 0.74;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_minimal_time_step_scaling_factor_ParameterDefaultValue = 0.1;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_maximal_time_step_scaling_factor_ParameterDefaultValue = 1.7976931348623e+308;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_iterMax_ParameterDefaultValue  = 100;

MFRONT_SHAREDOBJ double RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_jacobianComparisonCriterion_ParameterDefaultValue = 1e-14;

MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_requiresStiffnessTensor = 0;
MFRONT_SHAREDOBJ unsigned short RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_requiresThermalExpansionCoefficientTensor = 0;

MFRONT_SHAREDOBJ void
RousselierTanguyBesson2002PerfectPlasticity_setOutOfBoundsPolicy(const int p){
if(p==0){
RousselierTanguyBesson2002PerfectPlasticity_getOutOfBoundsPolicy() = tfel::material::None;
} else if(p==1){
RousselierTanguyBesson2002PerfectPlasticity_getOutOfBoundsPolicy() = tfel::material::Warning;
} else if(p==2){
RousselierTanguyBesson2002PerfectPlasticity_getOutOfBoundsPolicy() = tfel::material::Strict;
} else {
std::cerr << "RousselierTanguyBesson2002PerfectPlasticity_setOutOfBoundsPolicy: invalid argument\n";
}
}

MFRONT_SHAREDOBJ int
RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_setParameter(const char *const key,const double value){
using tfel::material::RousselierTanguyBesson2002PerfectPlasticityAxisymmetricalGeneralisedPlaneStressParametersInitializer;
auto& i = RousselierTanguyBesson2002PerfectPlasticityAxisymmetricalGeneralisedPlaneStressParametersInitializer::get();
try{
i.set(key,value);
} catch(std::runtime_error& e){
std::cerr << e.what() << std::endl;
return 0;
}
return 1;
}

MFRONT_SHAREDOBJ int
RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_setUnsignedShortParameter(const char *const key,const unsigned short value){
using tfel::material::RousselierTanguyBesson2002PerfectPlasticityAxisymmetricalGeneralisedPlaneStressParametersInitializer;
auto& i = RousselierTanguyBesson2002PerfectPlasticityAxisymmetricalGeneralisedPlaneStressParametersInitializer::get();
try{
i.set(key,value);
} catch(std::runtime_error& e){
std::cerr << e.what() << std::endl;
return 0;
}
return 1;
}

MFRONT_SHAREDOBJ int
RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_setParameter(const char *const key,const double value){
using tfel::material::RousselierTanguyBesson2002PerfectPlasticityPlaneStressParametersInitializer;
auto& i = RousselierTanguyBesson2002PerfectPlasticityPlaneStressParametersInitializer::get();
try{
i.set(key,value);
} catch(std::runtime_error& e){
std::cerr << e.what() << std::endl;
return 0;
}
return 1;
}

MFRONT_SHAREDOBJ int
RousselierTanguyBesson2002PerfectPlasticity_PlaneStress_setUnsignedShortParameter(const char *const key,const unsigned short value){
using tfel::material::RousselierTanguyBesson2002PerfectPlasticityPlaneStressParametersInitializer;
auto& i = RousselierTanguyBesson2002PerfectPlasticityPlaneStressParametersInitializer::get();
try{
i.set(key,value);
} catch(std::runtime_error& e){
std::cerr << e.what() << std::endl;
return 0;
}
return 1;
}

MFRONT_SHAREDOBJ int
RousselierTanguyBesson2002PerfectPlasticity_setParameter(const char *const key,const double value){
using tfel::material::RousselierTanguyBesson2002PerfectPlasticityParametersInitializer;
auto& i = RousselierTanguyBesson2002PerfectPlasticityParametersInitializer::get();
try{
i.set(key,value);
} catch(std::runtime_error& e){
std::cerr << e.what() << std::endl;
return 0;
}
return 1;
}

MFRONT_SHAREDOBJ int
RousselierTanguyBesson2002PerfectPlasticity_setUnsignedShortParameter(const char *const key,const unsigned short value){
using tfel::material::RousselierTanguyBesson2002PerfectPlasticityParametersInitializer;
auto& i = RousselierTanguyBesson2002PerfectPlasticityParametersInitializer::get();
try{
i.set(key,value);
} catch(std::runtime_error& e){
std::cerr << e.what() << std::endl;
return 0;
}
return 1;
}

MFRONT_SHAREDOBJ int RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStrain(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::AXISYMMETRICALGENERALISEDPLANESTRAIN;
using Behaviour = RousselierTanguyBesson2002PerfectPlasticity<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, RousselierTanguyBesson2002PerfectPlasticity_getOutOfBoundsPolicy());
return r;
} // end of RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStrain

MFRONT_SHAREDOBJ int RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::AXISYMMETRICALGENERALISEDPLANESTRESS;
using Behaviour = RousselierTanguyBesson2002PerfectPlasticity<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, RousselierTanguyBesson2002PerfectPlasticity_getOutOfBoundsPolicy());
return r;
} // end of RousselierTanguyBesson2002PerfectPlasticity_AxisymmetricalGeneralisedPlaneStress

MFRONT_SHAREDOBJ int RousselierTanguyBesson2002PerfectPlasticity_Axisymmetrical(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::AXISYMMETRICAL;
using Behaviour = RousselierTanguyBesson2002PerfectPlasticity<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, RousselierTanguyBesson2002PerfectPlasticity_getOutOfBoundsPolicy());
return r;
} // end of RousselierTanguyBesson2002PerfectPlasticity_Axisymmetrical

MFRONT_SHAREDOBJ int RousselierTanguyBesson2002PerfectPlasticity_PlaneStress(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::PLANESTRESS;
using Behaviour = RousselierTanguyBesson2002PerfectPlasticity<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, RousselierTanguyBesson2002PerfectPlasticity_getOutOfBoundsPolicy());
return r;
} // end of RousselierTanguyBesson2002PerfectPlasticity_PlaneStress

MFRONT_SHAREDOBJ int RousselierTanguyBesson2002PerfectPlasticity_PlaneStrain(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::PLANESTRAIN;
using Behaviour = RousselierTanguyBesson2002PerfectPlasticity<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, RousselierTanguyBesson2002PerfectPlasticity_getOutOfBoundsPolicy());
return r;
} // end of RousselierTanguyBesson2002PerfectPlasticity_PlaneStrain

MFRONT_SHAREDOBJ int RousselierTanguyBesson2002PerfectPlasticity_GeneralisedPlaneStrain(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::GENERALISEDPLANESTRAIN;
using Behaviour = RousselierTanguyBesson2002PerfectPlasticity<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, RousselierTanguyBesson2002PerfectPlasticity_getOutOfBoundsPolicy());
return r;
} // end of RousselierTanguyBesson2002PerfectPlasticity_GeneralisedPlaneStrain

MFRONT_SHAREDOBJ int RousselierTanguyBesson2002PerfectPlasticity_Tridimensional(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::TRIDIMENSIONAL;
using Behaviour = RousselierTanguyBesson2002PerfectPlasticity<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, RousselierTanguyBesson2002PerfectPlasticity_getOutOfBoundsPolicy());
return r;
} // end of RousselierTanguyBesson2002PerfectPlasticity_Tridimensional

#ifdef __cplusplus
}
#endif /* __cplusplus */

