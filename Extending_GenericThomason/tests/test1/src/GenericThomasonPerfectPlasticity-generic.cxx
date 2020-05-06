/*!
* \file   GenericThomasonPerfectPlasticity-generic.cxx
* \brief  This file implements the umat interface for the GenericThomasonPerfectPlasticity behaviour law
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
#include"TFEL/Material/GenericThomasonPerfectPlasticity.hxx"
#include"MFront/GenericBehaviour/Integrate.hxx"

#include"MFront/GenericBehaviour/GenericThomasonPerfectPlasticity-generic.hxx"

static tfel::material::OutOfBoundsPolicy&
GenericThomasonPerfectPlasticity_getOutOfBoundsPolicy(){
using namespace tfel::material;
static OutOfBoundsPolicy policy = None;
return policy;
}

#ifdef __cplusplus
extern "C"{
#endif /* __cplusplus */

MFRONT_SHAREDOBJ const char* 
GenericThomasonPerfectPlasticity_build_id = "";

MFRONT_SHAREDOBJ const char* 
GenericThomasonPerfectPlasticity_mfront_ept = "GenericThomasonPerfectPlasticity";

MFRONT_SHAREDOBJ const char* 
GenericThomasonPerfectPlasticity_tfel_version = "3.4.0-dev";

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_mfront_mkt = 1u;

MFRONT_SHAREDOBJ const char *
GenericThomasonPerfectPlasticity_mfront_interface = "Generic";

MFRONT_SHAREDOBJ const char *
GenericThomasonPerfectPlasticity_src = "GenericThomasonPerfectPlasticity.mfront";

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_nModellingHypotheses = 7u;

MFRONT_SHAREDOBJ const char * 
GenericThomasonPerfectPlasticity_ModellingHypotheses[7u] = {"AxisymmetricalGeneralisedPlaneStrain",
"AxisymmetricalGeneralisedPlaneStress",
"Axisymmetrical",
"PlaneStress",
"PlaneStrain",
"GeneralisedPlaneStrain",
"Tridimensional"};

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_nMainVariables = 1;
MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_nGradients = 1;

MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_GradientsTypes[1] = {1};
MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_Gradients[1] = {"Strain"};
MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_nThermodynamicForces = 1;

MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_ThermodynamicForcesTypes[1] = {1};
MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_ThermodynamicForces[1] = {"Stress"};
MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_nTangentOperatorBlocks = 2;

MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_TangentOperatorBlocks[2] = {"Stress",
"Strain"};
MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_BehaviourType = 1u;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_BehaviourKinematic = 1u;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_SymmetryType = 0u;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_ElasticSymmetryType = 0u;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_UsableInPurelyImplicitResolution = 1;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_nMaterialProperties = 0u;

MFRONT_SHAREDOBJ const char * const *GenericThomasonPerfectPlasticity_MaterialProperties = nullptr;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_nInternalStateVariables = 3;
MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_InternalStateVariables[3] = {"ElasticStrain",
"EquivalentPlasticStrain","Porosity"};
MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_InternalStateVariablesTypes [] = {1,0,0};

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_nExternalStateVariables = 0;
MFRONT_SHAREDOBJ const char * const * GenericThomasonPerfectPlasticity_ExternalStateVariables = nullptr;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_nParameters = 11;
MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_Parameters[11] = {"RelativeValueForTheEquivalentStressLowerBoundDefinition",
"epsilon","theta","YoungModulus","PoissonRatio","YieldStrength",
"GenericThomasonYieldCriterion_A","minimal_time_step_scaling_factor","maximal_time_step_scaling_factor","numerical_jacobian_epsilon","iterMax"};
MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_ParametersTypes [] = {0,0,0,0,0,0,0,0,0,0,2};

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_RelativeValueForTheEquivalentStressLowerBoundDefinition_ParameterDefaultValue = 1e-12;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_epsilon_ParameterDefaultValue = 1e-14;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_theta_ParameterDefaultValue = 1;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_YoungModulus_ParameterDefaultValue = 200000000000;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_PoissonRatio_ParameterDefaultValue = 0.3;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_YieldStrength_ParameterDefaultValue = 150000000;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_GenericThomasonYieldCriterion_A_ParameterDefaultValue = 1.5;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_minimal_time_step_scaling_factor_ParameterDefaultValue = 0.1;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_maximal_time_step_scaling_factor_ParameterDefaultValue = 1.7976931348623e+308;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_numerical_jacobian_epsilon_ParameterDefaultValue = 1e-15;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_iterMax_ParameterDefaultValue  = 100;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_requiresStiffnessTensor = 0;
MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_requiresThermalExpansionCoefficientTensor = 0;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_UsableInPurelyImplicitResolution = 1;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_nMaterialProperties = 0u;

MFRONT_SHAREDOBJ const char * const *GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_MaterialProperties = nullptr;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_nInternalStateVariables = 4;
MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_InternalStateVariables[4] = {"ElasticStrain",
"EquivalentPlasticStrain","Porosity","AxialStrain"};
MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_InternalStateVariablesTypes [] = {1,0,0,0};

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_nExternalStateVariables = 1;
MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_ExternalStateVariables[1] = {"AxialStress"};
MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_nParameters = 11;
MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_Parameters[11] = {"RelativeValueForTheEquivalentStressLowerBoundDefinition",
"epsilon","theta","YoungModulus","PoissonRatio","YieldStrength",
"GenericThomasonYieldCriterion_A","minimal_time_step_scaling_factor","maximal_time_step_scaling_factor","numerical_jacobian_epsilon","iterMax"};
MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_ParametersTypes [] = {0,0,0,0,0,0,0,0,0,0,2};

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_RelativeValueForTheEquivalentStressLowerBoundDefinition_ParameterDefaultValue = 1e-12;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_epsilon_ParameterDefaultValue = 1e-14;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_theta_ParameterDefaultValue = 1;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_YoungModulus_ParameterDefaultValue = 200000000000;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_PoissonRatio_ParameterDefaultValue = 0.3;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_YieldStrength_ParameterDefaultValue = 150000000;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_GenericThomasonYieldCriterion_A_ParameterDefaultValue = 1.5;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_minimal_time_step_scaling_factor_ParameterDefaultValue = 0.1;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_maximal_time_step_scaling_factor_ParameterDefaultValue = 1.7976931348623e+308;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_numerical_jacobian_epsilon_ParameterDefaultValue = 1e-15;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_iterMax_ParameterDefaultValue  = 100;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_requiresStiffnessTensor = 0;
MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_requiresThermalExpansionCoefficientTensor = 0;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_PlaneStress_UsableInPurelyImplicitResolution = 1;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_PlaneStress_nMaterialProperties = 0u;

MFRONT_SHAREDOBJ const char * const *GenericThomasonPerfectPlasticity_PlaneStress_MaterialProperties = nullptr;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_PlaneStress_nInternalStateVariables = 4;
MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_PlaneStress_InternalStateVariables[4] = {"ElasticStrain",
"EquivalentPlasticStrain","Porosity","AxialStrain"};
MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_PlaneStress_InternalStateVariablesTypes [] = {1,0,0,0};

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_PlaneStress_nExternalStateVariables = 0;
MFRONT_SHAREDOBJ const char * const * GenericThomasonPerfectPlasticity_PlaneStress_ExternalStateVariables = nullptr;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_PlaneStress_nParameters = 11;
MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_PlaneStress_Parameters[11] = {"RelativeValueForTheEquivalentStressLowerBoundDefinition",
"epsilon","theta","YoungModulus","PoissonRatio","YieldStrength",
"GenericThomasonYieldCriterion_A","minimal_time_step_scaling_factor","maximal_time_step_scaling_factor","numerical_jacobian_epsilon","iterMax"};
MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_PlaneStress_ParametersTypes [] = {0,0,0,0,0,0,0,0,0,0,2};

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_PlaneStress_RelativeValueForTheEquivalentStressLowerBoundDefinition_ParameterDefaultValue = 1e-12;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_PlaneStress_epsilon_ParameterDefaultValue = 1e-14;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_PlaneStress_theta_ParameterDefaultValue = 1;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_PlaneStress_YoungModulus_ParameterDefaultValue = 200000000000;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_PlaneStress_PoissonRatio_ParameterDefaultValue = 0.3;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_PlaneStress_YieldStrength_ParameterDefaultValue = 150000000;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_PlaneStress_GenericThomasonYieldCriterion_A_ParameterDefaultValue = 1.5;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_PlaneStress_minimal_time_step_scaling_factor_ParameterDefaultValue = 0.1;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_PlaneStress_maximal_time_step_scaling_factor_ParameterDefaultValue = 1.7976931348623e+308;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_PlaneStress_numerical_jacobian_epsilon_ParameterDefaultValue = 1e-15;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_PlaneStress_iterMax_ParameterDefaultValue  = 100;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_PlaneStress_requiresStiffnessTensor = 0;
MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_PlaneStress_requiresThermalExpansionCoefficientTensor = 0;

MFRONT_SHAREDOBJ void
GenericThomasonPerfectPlasticity_setOutOfBoundsPolicy(const int p){
if(p==0){
GenericThomasonPerfectPlasticity_getOutOfBoundsPolicy() = tfel::material::None;
} else if(p==1){
GenericThomasonPerfectPlasticity_getOutOfBoundsPolicy() = tfel::material::Warning;
} else if(p==2){
GenericThomasonPerfectPlasticity_getOutOfBoundsPolicy() = tfel::material::Strict;
} else {
std::cerr << "GenericThomasonPerfectPlasticity_setOutOfBoundsPolicy: invalid argument\n";
}
}

MFRONT_SHAREDOBJ int
GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_setParameter(const char *const key,const double value){
using tfel::material::GenericThomasonPerfectPlasticityAxisymmetricalGeneralisedPlaneStressParametersInitializer;
auto& i = GenericThomasonPerfectPlasticityAxisymmetricalGeneralisedPlaneStressParametersInitializer::get();
try{
i.set(key,value);
} catch(std::runtime_error& e){
std::cerr << e.what() << std::endl;
return 0;
}
return 1;
}

MFRONT_SHAREDOBJ int
GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress_setUnsignedShortParameter(const char *const key,const unsigned short value){
using tfel::material::GenericThomasonPerfectPlasticityAxisymmetricalGeneralisedPlaneStressParametersInitializer;
auto& i = GenericThomasonPerfectPlasticityAxisymmetricalGeneralisedPlaneStressParametersInitializer::get();
try{
i.set(key,value);
} catch(std::runtime_error& e){
std::cerr << e.what() << std::endl;
return 0;
}
return 1;
}

MFRONT_SHAREDOBJ int
GenericThomasonPerfectPlasticity_PlaneStress_setParameter(const char *const key,const double value){
using tfel::material::GenericThomasonPerfectPlasticityPlaneStressParametersInitializer;
auto& i = GenericThomasonPerfectPlasticityPlaneStressParametersInitializer::get();
try{
i.set(key,value);
} catch(std::runtime_error& e){
std::cerr << e.what() << std::endl;
return 0;
}
return 1;
}

MFRONT_SHAREDOBJ int
GenericThomasonPerfectPlasticity_PlaneStress_setUnsignedShortParameter(const char *const key,const unsigned short value){
using tfel::material::GenericThomasonPerfectPlasticityPlaneStressParametersInitializer;
auto& i = GenericThomasonPerfectPlasticityPlaneStressParametersInitializer::get();
try{
i.set(key,value);
} catch(std::runtime_error& e){
std::cerr << e.what() << std::endl;
return 0;
}
return 1;
}

MFRONT_SHAREDOBJ int
GenericThomasonPerfectPlasticity_setParameter(const char *const key,const double value){
using tfel::material::GenericThomasonPerfectPlasticityParametersInitializer;
auto& i = GenericThomasonPerfectPlasticityParametersInitializer::get();
try{
i.set(key,value);
} catch(std::runtime_error& e){
std::cerr << e.what() << std::endl;
return 0;
}
return 1;
}

MFRONT_SHAREDOBJ int
GenericThomasonPerfectPlasticity_setUnsignedShortParameter(const char *const key,const unsigned short value){
using tfel::material::GenericThomasonPerfectPlasticityParametersInitializer;
auto& i = GenericThomasonPerfectPlasticityParametersInitializer::get();
try{
i.set(key,value);
} catch(std::runtime_error& e){
std::cerr << e.what() << std::endl;
return 0;
}
return 1;
}

MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStrain(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::AXISYMMETRICALGENERALISEDPLANESTRAIN;
using Behaviour = GenericThomasonPerfectPlasticity<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, GenericThomasonPerfectPlasticity_getOutOfBoundsPolicy());
return r;
} // end of GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStrain

MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::AXISYMMETRICALGENERALISEDPLANESTRESS;
using Behaviour = GenericThomasonPerfectPlasticity<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, GenericThomasonPerfectPlasticity_getOutOfBoundsPolicy());
return r;
} // end of GenericThomasonPerfectPlasticity_AxisymmetricalGeneralisedPlaneStress

MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_Axisymmetrical(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::AXISYMMETRICAL;
using Behaviour = GenericThomasonPerfectPlasticity<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, GenericThomasonPerfectPlasticity_getOutOfBoundsPolicy());
return r;
} // end of GenericThomasonPerfectPlasticity_Axisymmetrical

MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_PlaneStress(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::PLANESTRESS;
using Behaviour = GenericThomasonPerfectPlasticity<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, GenericThomasonPerfectPlasticity_getOutOfBoundsPolicy());
return r;
} // end of GenericThomasonPerfectPlasticity_PlaneStress

MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_PlaneStrain(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::PLANESTRAIN;
using Behaviour = GenericThomasonPerfectPlasticity<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, GenericThomasonPerfectPlasticity_getOutOfBoundsPolicy());
return r;
} // end of GenericThomasonPerfectPlasticity_PlaneStrain

MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_GeneralisedPlaneStrain(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::GENERALISEDPLANESTRAIN;
using Behaviour = GenericThomasonPerfectPlasticity<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, GenericThomasonPerfectPlasticity_getOutOfBoundsPolicy());
return r;
} // end of GenericThomasonPerfectPlasticity_GeneralisedPlaneStrain

MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_Tridimensional(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::TRIDIMENSIONAL;
using Behaviour = GenericThomasonPerfectPlasticity<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, GenericThomasonPerfectPlasticity_getOutOfBoundsPolicy());
return r;
} // end of GenericThomasonPerfectPlasticity_Tridimensional

#ifdef __cplusplus
}
#endif /* __cplusplus */

