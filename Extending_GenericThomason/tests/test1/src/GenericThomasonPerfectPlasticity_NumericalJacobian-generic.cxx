/*!
* \file   GenericThomasonPerfectPlasticity_NumericalJacobian-generic.cxx
* \brief  This file implements the umat interface for the GenericThomasonPerfectPlasticity_NumericalJacobian behaviour law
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
#include"TFEL/Material/GenericThomasonPerfectPlasticity_NumericalJacobian.hxx"
#include"MFront/GenericBehaviour/Integrate.hxx"

#include"MFront/GenericBehaviour/GenericThomasonPerfectPlasticity_NumericalJacobian-generic.hxx"

static tfel::material::OutOfBoundsPolicy&
GenericThomasonPerfectPlasticity_NumericalJacobian_getOutOfBoundsPolicy(){
using namespace tfel::material;
static OutOfBoundsPolicy policy = None;
return policy;
}

#ifdef __cplusplus
extern "C"{
#endif /* __cplusplus */

MFRONT_SHAREDOBJ const char* 
GenericThomasonPerfectPlasticity_NumericalJacobian_build_id = "";

MFRONT_SHAREDOBJ const char* 
GenericThomasonPerfectPlasticity_NumericalJacobian_mfront_ept = "GenericThomasonPerfectPlasticity_NumericalJacobian";

MFRONT_SHAREDOBJ const char* 
GenericThomasonPerfectPlasticity_NumericalJacobian_tfel_version = "3.4.0-dev";

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_mfront_mkt = 1u;

MFRONT_SHAREDOBJ const char *
GenericThomasonPerfectPlasticity_NumericalJacobian_mfront_interface = "Generic";

MFRONT_SHAREDOBJ const char *
GenericThomasonPerfectPlasticity_NumericalJacobian_src = "GenericThomasonPerfectPlasticity_NumericalJacobian.mfront";

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_nModellingHypotheses = 7u;

MFRONT_SHAREDOBJ const char * 
GenericThomasonPerfectPlasticity_NumericalJacobian_ModellingHypotheses[7u] = {"AxisymmetricalGeneralisedPlaneStrain",
"AxisymmetricalGeneralisedPlaneStress",
"Axisymmetrical",
"PlaneStress",
"PlaneStrain",
"GeneralisedPlaneStrain",
"Tridimensional"};

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_nMainVariables = 1;
MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_nGradients = 1;

MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_NumericalJacobian_GradientsTypes[1] = {1};
MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_NumericalJacobian_Gradients[1] = {"Strain"};
MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_nThermodynamicForces = 1;

MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_NumericalJacobian_ThermodynamicForcesTypes[1] = {1};
MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_NumericalJacobian_ThermodynamicForces[1] = {"Stress"};
MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_nTangentOperatorBlocks = 2;

MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_NumericalJacobian_TangentOperatorBlocks[2] = {"Stress",
"Strain"};
MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_BehaviourType = 1u;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_BehaviourKinematic = 1u;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_SymmetryType = 0u;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_ElasticSymmetryType = 0u;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_UsableInPurelyImplicitResolution = 1;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_nMaterialProperties = 0u;

MFRONT_SHAREDOBJ const char * const *GenericThomasonPerfectPlasticity_NumericalJacobian_MaterialProperties = nullptr;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_nInternalStateVariables = 3;
MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_NumericalJacobian_InternalStateVariables[3] = {"ElasticStrain",
"EquivalentPlasticStrain","Porosity"};
MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_NumericalJacobian_InternalStateVariablesTypes [] = {1,0,0};

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_nExternalStateVariables = 0;
MFRONT_SHAREDOBJ const char * const * GenericThomasonPerfectPlasticity_NumericalJacobian_ExternalStateVariables = nullptr;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_nParameters = 11;
MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_NumericalJacobian_Parameters[11] = {"RelativeValueForTheEquivalentStressLowerBoundDefinition",
"numerical_jacobian_epsilon","epsilon","theta","YoungModulus","PoissonRatio",
"YieldStrength","GenericThomasonYieldCriterion_A","minimal_time_step_scaling_factor","maximal_time_step_scaling_factor","iterMax"};
MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_NumericalJacobian_ParametersTypes [] = {0,0,0,0,0,0,0,0,0,0,2};

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_RelativeValueForTheEquivalentStressLowerBoundDefinition_ParameterDefaultValue = 1e-12;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_numerical_jacobian_epsilon_ParameterDefaultValue = 1e-08;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_epsilon_ParameterDefaultValue = 1e-14;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_theta_ParameterDefaultValue = 1;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_YoungModulus_ParameterDefaultValue = 200000000000;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_PoissonRatio_ParameterDefaultValue = 0.3;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_YieldStrength_ParameterDefaultValue = 150000000;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_GenericThomasonYieldCriterion_A_ParameterDefaultValue = 1.5;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_minimal_time_step_scaling_factor_ParameterDefaultValue = 0.1;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_maximal_time_step_scaling_factor_ParameterDefaultValue = 1.7976931348623e+308;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_iterMax_ParameterDefaultValue  = 100;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_requiresStiffnessTensor = 0;
MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_requiresThermalExpansionCoefficientTensor = 0;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_UsableInPurelyImplicitResolution = 1;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_nMaterialProperties = 0u;

MFRONT_SHAREDOBJ const char * const *GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_MaterialProperties = nullptr;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_nInternalStateVariables = 4;
MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_InternalStateVariables[4] = {"ElasticStrain",
"EquivalentPlasticStrain","Porosity","AxialStrain"};
MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_InternalStateVariablesTypes [] = {1,0,0,0};

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_nExternalStateVariables = 1;
MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_ExternalStateVariables[1] = {"AxialStress"};
MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_nParameters = 11;
MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_Parameters[11] = {"RelativeValueForTheEquivalentStressLowerBoundDefinition",
"numerical_jacobian_epsilon","epsilon","theta","YoungModulus","PoissonRatio",
"YieldStrength","GenericThomasonYieldCriterion_A","minimal_time_step_scaling_factor","maximal_time_step_scaling_factor","iterMax"};
MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_ParametersTypes [] = {0,0,0,0,0,0,0,0,0,0,2};

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_RelativeValueForTheEquivalentStressLowerBoundDefinition_ParameterDefaultValue = 1e-12;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_numerical_jacobian_epsilon_ParameterDefaultValue = 1e-08;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_epsilon_ParameterDefaultValue = 1e-14;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_theta_ParameterDefaultValue = 1;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_YoungModulus_ParameterDefaultValue = 200000000000;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_PoissonRatio_ParameterDefaultValue = 0.3;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_YieldStrength_ParameterDefaultValue = 150000000;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_GenericThomasonYieldCriterion_A_ParameterDefaultValue = 1.5;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_minimal_time_step_scaling_factor_ParameterDefaultValue = 0.1;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_maximal_time_step_scaling_factor_ParameterDefaultValue = 1.7976931348623e+308;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_iterMax_ParameterDefaultValue  = 100;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_requiresStiffnessTensor = 0;
MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_requiresThermalExpansionCoefficientTensor = 0;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_UsableInPurelyImplicitResolution = 1;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_nMaterialProperties = 0u;

MFRONT_SHAREDOBJ const char * const *GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_MaterialProperties = nullptr;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_nInternalStateVariables = 4;
MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_InternalStateVariables[4] = {"ElasticStrain",
"EquivalentPlasticStrain","Porosity","AxialStrain"};
MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_InternalStateVariablesTypes [] = {1,0,0,0};

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_nExternalStateVariables = 0;
MFRONT_SHAREDOBJ const char * const * GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_ExternalStateVariables = nullptr;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_nParameters = 11;
MFRONT_SHAREDOBJ const char * GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_Parameters[11] = {"RelativeValueForTheEquivalentStressLowerBoundDefinition",
"numerical_jacobian_epsilon","epsilon","theta","YoungModulus","PoissonRatio",
"YieldStrength","GenericThomasonYieldCriterion_A","minimal_time_step_scaling_factor","maximal_time_step_scaling_factor","iterMax"};
MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_ParametersTypes [] = {0,0,0,0,0,0,0,0,0,0,2};

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_RelativeValueForTheEquivalentStressLowerBoundDefinition_ParameterDefaultValue = 1e-12;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_numerical_jacobian_epsilon_ParameterDefaultValue = 1e-08;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_epsilon_ParameterDefaultValue = 1e-14;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_theta_ParameterDefaultValue = 1;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_YoungModulus_ParameterDefaultValue = 200000000000;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_PoissonRatio_ParameterDefaultValue = 0.3;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_YieldStrength_ParameterDefaultValue = 150000000;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_GenericThomasonYieldCriterion_A_ParameterDefaultValue = 1.5;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_minimal_time_step_scaling_factor_ParameterDefaultValue = 0.1;

MFRONT_SHAREDOBJ double GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_maximal_time_step_scaling_factor_ParameterDefaultValue = 1.7976931348623e+308;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_iterMax_ParameterDefaultValue  = 100;

MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_requiresStiffnessTensor = 0;
MFRONT_SHAREDOBJ unsigned short GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_requiresThermalExpansionCoefficientTensor = 0;

MFRONT_SHAREDOBJ void
GenericThomasonPerfectPlasticity_NumericalJacobian_setOutOfBoundsPolicy(const int p){
if(p==0){
GenericThomasonPerfectPlasticity_NumericalJacobian_getOutOfBoundsPolicy() = tfel::material::None;
} else if(p==1){
GenericThomasonPerfectPlasticity_NumericalJacobian_getOutOfBoundsPolicy() = tfel::material::Warning;
} else if(p==2){
GenericThomasonPerfectPlasticity_NumericalJacobian_getOutOfBoundsPolicy() = tfel::material::Strict;
} else {
std::cerr << "GenericThomasonPerfectPlasticity_NumericalJacobian_setOutOfBoundsPolicy: invalid argument\n";
}
}

MFRONT_SHAREDOBJ int
GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_setParameter(const char *const key,const double value){
using tfel::material::GenericThomasonPerfectPlasticity_NumericalJacobianAxisymmetricalGeneralisedPlaneStressParametersInitializer;
auto& i = GenericThomasonPerfectPlasticity_NumericalJacobianAxisymmetricalGeneralisedPlaneStressParametersInitializer::get();
try{
i.set(key,value);
} catch(std::runtime_error& e){
std::cerr << e.what() << std::endl;
return 0;
}
return 1;
}

MFRONT_SHAREDOBJ int
GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress_setUnsignedShortParameter(const char *const key,const unsigned short value){
using tfel::material::GenericThomasonPerfectPlasticity_NumericalJacobianAxisymmetricalGeneralisedPlaneStressParametersInitializer;
auto& i = GenericThomasonPerfectPlasticity_NumericalJacobianAxisymmetricalGeneralisedPlaneStressParametersInitializer::get();
try{
i.set(key,value);
} catch(std::runtime_error& e){
std::cerr << e.what() << std::endl;
return 0;
}
return 1;
}

MFRONT_SHAREDOBJ int
GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_setParameter(const char *const key,const double value){
using tfel::material::GenericThomasonPerfectPlasticity_NumericalJacobianPlaneStressParametersInitializer;
auto& i = GenericThomasonPerfectPlasticity_NumericalJacobianPlaneStressParametersInitializer::get();
try{
i.set(key,value);
} catch(std::runtime_error& e){
std::cerr << e.what() << std::endl;
return 0;
}
return 1;
}

MFRONT_SHAREDOBJ int
GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress_setUnsignedShortParameter(const char *const key,const unsigned short value){
using tfel::material::GenericThomasonPerfectPlasticity_NumericalJacobianPlaneStressParametersInitializer;
auto& i = GenericThomasonPerfectPlasticity_NumericalJacobianPlaneStressParametersInitializer::get();
try{
i.set(key,value);
} catch(std::runtime_error& e){
std::cerr << e.what() << std::endl;
return 0;
}
return 1;
}

MFRONT_SHAREDOBJ int
GenericThomasonPerfectPlasticity_NumericalJacobian_setParameter(const char *const key,const double value){
using tfel::material::GenericThomasonPerfectPlasticity_NumericalJacobianParametersInitializer;
auto& i = GenericThomasonPerfectPlasticity_NumericalJacobianParametersInitializer::get();
try{
i.set(key,value);
} catch(std::runtime_error& e){
std::cerr << e.what() << std::endl;
return 0;
}
return 1;
}

MFRONT_SHAREDOBJ int
GenericThomasonPerfectPlasticity_NumericalJacobian_setUnsignedShortParameter(const char *const key,const unsigned short value){
using tfel::material::GenericThomasonPerfectPlasticity_NumericalJacobianParametersInitializer;
auto& i = GenericThomasonPerfectPlasticity_NumericalJacobianParametersInitializer::get();
try{
i.set(key,value);
} catch(std::runtime_error& e){
std::cerr << e.what() << std::endl;
return 0;
}
return 1;
}

MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStrain(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::AXISYMMETRICALGENERALISEDPLANESTRAIN;
using Behaviour = GenericThomasonPerfectPlasticity_NumericalJacobian<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, GenericThomasonPerfectPlasticity_NumericalJacobian_getOutOfBoundsPolicy());
return r;
} // end of GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStrain

MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::AXISYMMETRICALGENERALISEDPLANESTRESS;
using Behaviour = GenericThomasonPerfectPlasticity_NumericalJacobian<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, GenericThomasonPerfectPlasticity_NumericalJacobian_getOutOfBoundsPolicy());
return r;
} // end of GenericThomasonPerfectPlasticity_NumericalJacobian_AxisymmetricalGeneralisedPlaneStress

MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_NumericalJacobian_Axisymmetrical(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::AXISYMMETRICAL;
using Behaviour = GenericThomasonPerfectPlasticity_NumericalJacobian<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, GenericThomasonPerfectPlasticity_NumericalJacobian_getOutOfBoundsPolicy());
return r;
} // end of GenericThomasonPerfectPlasticity_NumericalJacobian_Axisymmetrical

MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::PLANESTRESS;
using Behaviour = GenericThomasonPerfectPlasticity_NumericalJacobian<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, GenericThomasonPerfectPlasticity_NumericalJacobian_getOutOfBoundsPolicy());
return r;
} // end of GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStress

MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStrain(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::PLANESTRAIN;
using Behaviour = GenericThomasonPerfectPlasticity_NumericalJacobian<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, GenericThomasonPerfectPlasticity_NumericalJacobian_getOutOfBoundsPolicy());
return r;
} // end of GenericThomasonPerfectPlasticity_NumericalJacobian_PlaneStrain

MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_NumericalJacobian_GeneralisedPlaneStrain(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::GENERALISEDPLANESTRAIN;
using Behaviour = GenericThomasonPerfectPlasticity_NumericalJacobian<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, GenericThomasonPerfectPlasticity_NumericalJacobian_getOutOfBoundsPolicy());
return r;
} // end of GenericThomasonPerfectPlasticity_NumericalJacobian_GeneralisedPlaneStrain

MFRONT_SHAREDOBJ int GenericThomasonPerfectPlasticity_NumericalJacobian_Tridimensional(mfront_gb_BehaviourData* const d){
using namespace tfel::material;
using real = mfront::gb::real;
constexpr const auto h = ModellingHypothesis::TRIDIMENSIONAL;
using Behaviour = GenericThomasonPerfectPlasticity_NumericalJacobian<h,real,false>;
const auto r = mfront::gb::integrate<Behaviour>(*d,Behaviour::STANDARDTANGENTOPERATOR, GenericThomasonPerfectPlasticity_NumericalJacobian_getOutOfBoundsPolicy());
return r;
} // end of GenericThomasonPerfectPlasticity_NumericalJacobian_Tridimensional

#ifdef __cplusplus
}
#endif /* __cplusplus */

