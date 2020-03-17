# Extension of the StandardElastoViscoPlasticity brick to account for porous materials

Constitutive equations for porous metallic equations are used to perform ductile fracture simulations, adding the porosity as an internal state variable.

Some implementations of these models are available in `MFront` (Gurson, GTN, ...). This page describes how one may extend the [`StandardElastoViscoPlasticity` brick](http://tfel.sourceforge.net/StandardElastoViscoPlasticityBrick.html) to this class of behaviours, allowing a declarative syntax similar as:

````cxx
@Brick "StandardElastoViscoPlasticity" {
  stress_potential : "Hooke" {
    young_modulus : 20e9,
    poisson_ratio : 0.3
  },
  inelastic_flow : "Plasticity" {
    criterion : "GursonTvergaardNeedleman"{
       q1 :,
       q2 :
    },
    isotropic_hardening : "Voce" {R0 : 200, Rinf : 100, b : 20},
  }
  porosity_evolution: {
    nucleation_criterion: "",
    coalescence_criterion: ""
  }
};
````

> **Note**
> For backward compatibility, effect of the porosity on plastic flows will not be taken into account 
> if no porosity_evolution is taken into accound.

## Assumptions

## Effect of the porosity on the (visco-)plastic flow 

## Porosity evolution

The evolution of the porosity is given a the sum of:

- nucleation terms
- growth terms deduced from the porous (visco-)plastic flows

### Nucleation criteria


### Description of the porosity growth

## Coalesence criteria

