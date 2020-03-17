# Extension of the StandardElastoViscoPlasticity brick to account for porous materials

<!--
pandoc -f markdown+tex_math_single_backslash --filter=pandoc-crossref -M "crossrefYaml=pandoc-crossref.yaml" --filter=pandoc-citeproc --bibliography=bibliography.bib --number-sections PorousViscoplasticity.md -o PorousViscoplasticity.pdf
-->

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

## Declaration of the porosity state variable

The porosity may be declared before the declaration of the
`StandardElastoViscoplasticity` brick.

## Effect of the porosity on the (visco-)plastic flow 

### Definition of the equivalent plastic strain

### Effect on material properties

Material properties may depend on porosity. However, the associated
terms in the jacobian are discarded.

### Effect of the kinematic hardening

The effect of porosity on the kinematic hardening does not make
consensus right now. For this reason, 

## List of "porous" inelastic flows

Ponte-Castaneda

## List of "porous" stress criteria

- Green
- Drucker-Prager
- Gurson
- GGurson-Tvergaard-Needleman
- Besson

## Porosity evolution

The evolution of the porosity is given a the sum of:

- nucleation terms
- growth terms deduced from the porous (visco-)plastic flows

### Nucleation criteria

### Description of the porosity growth



## Coalesence criteria

# References

