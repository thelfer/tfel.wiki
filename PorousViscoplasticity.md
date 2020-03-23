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
    criterion : "Porous"{
      equivalent_porous_stress : "GursonTvergaardNeedleman" {
        q1 :,
        q2 :
      },
      porosity_evolution: {
        nucleation_criterion: "",
      }
    },
    isotropic_hardening : "Voce" {R0 : 200, Rinf : 100, b : 20},
  }
};
````

> **Note**
> For backward compatibility, effect of the porosity on plastic flows will not be taken into account 
> if no porosity_evolution is taken into account.


Using the criterion `Porous` implies the following consequences:

- The porosity $f$ is added as an internal state variable ;

- Auxiliary state variable may be declared, as well as their evolution laws, if necessary ;

- All materials parameters may depend on porosity and auxiliary state variables ;

- The yield criterion is:

$$ g = \sigma^{\star}(\sigma,f) - R(p) \leq 0 $$

for plastic flow, and:

$$ g = \left< \frac{\sigma^{\star}(\sigma,f) - R(p)}{K}   \right>^n $$

for visco-plastic flow. As the effect of porosity on the kinematic hardening does not make consensus in the literature, only isotropic hardening is considered.

Flow rule is given through normality:

$$\dot{\epsilon}_p = (1 - f) \dot{p} \frac{\partial \sigma^{\star}}{\partial \sigma} $$

for plastic flow, and:

$$\dot{\epsilon}_p = (1 - f) g \frac{\partial \sigma^{\star}}{\partial \sigma} $$

for viscoplastic flow.

## List of equivalent porous stress $\sigma^{\star}$

Different equivalent porous stress are available and are described below.

- **Green**

$$\sigma^{\star} = \sqrt{A \sigma_{eq}^{vM} + B \sigma_m} $$

where $\sigma_{eq}^{vM}$ is the von Mises equivalent stress, and $\sigma_m$ the mean stress.

- **Elliptic**

$$\sigma^{\star} = \sqrt{\sigma:A:\sigma} $$

where $A$ is a fourth-order tensor. Green model is a particular case of the elliptic model.

- **Gurson**

$$\left( \frac{\sigma_{eq}^{vM}}{\sigma^{\star}} \right)^2 + 2 f \cosh{\left( \frac{3}{2} \frac{\sigma_m}{\sigma^{\star}}    \right)} - 1 - f^2  = 0$$ 

which defined implicitely $\sigma^{\star}$, where $\sigma_{eq}^{vM}$ is the von Mises equivalent stress, and $\sigma_m$ the mean stress.

- **GursonTvergaardNeedleman**

$$\left( \frac{\sigma_{eq}^{vM}}{\sigma^{\star}} \right)^2 + 2 q_1 f \cosh{\left( \frac{3}{2} q_2 \frac{\sigma_m}{\sigma^{\star}}    \right)} - 1 - q_3 f^2  = 0$$ 

which defines implicitely $\sigma^{\star}$, where $\sigma_{eq}^{vM}$ is the von Mises equivalent stress, and $\sigma_m$ the mean stress. Gurson model is a particular case of the GursonTvergaardNeedleman. 

- **UserDefinedGenericGrowth**

$$  \frac{\sigma:A:\sigma}{\sigma^{\star}} + B \cosh{\left(  \frac{C:\sigma}{\sigma^{\star}}    \right)} + D = 0$$ 

which defines implicitely $\sigma^{\star}$. The parameters $\{A,B,C,D\}$
 may depend on stress tensor and state variable. The derivative of these parameters may be given to be accounted for in the Jacobian matrix. Gurson and GursonTvergaardNeedleman models are particular cases of the GursonTvergaardNeedleman.
 
- **UserDefinedGenericCoalescence**

$$ \sigma^{\star} = A \sigma_I$$

where $\sigma_I$ is the maximal principal stress. The parameter $A$  may depend on stress tensor and state variables. The derivative of this parameter may be given to be accounted for in the Jacobian matrix.

## Porosity evolution

The evolution of the porosity is given a the sum of:

- **growth term** deduced from the porous (visco-)plastic flow $f_{\mathrm{growth}}$

- **nucleation terms** $f^i_{\mathrm{nuc}}$

The porosity evolution is thus given by the following equation:

$$\dot{f} = \dot{f}_{\mathrm{growth}} + \sum_i \dot{f}^i_{\mathrm{nuc}} $$

### Growth term

The growth term is deduced from from the porous (visco-)plastic flow based on the assumption of volume conservation:

$$\dot{f}_{\mathrm{growth}} = (1 - f) \mathrm{trace}\left( \epsilon_p \right) $$

where $\epsilon_p$ is the plastic strain tensor.

### Nucleation terms

Different nucleation terms are available and are described below. Multiple nucleation terms can be used simultaneously.

- **Chu-Needleman strain based** $$\dot{f}_{\mathrm{nuc}} = \frac{f_N}{s_N \sqrt{2\pi}} \exp{\left( -\frac{1}{2} \left(\frac{p - \epsilon_N}{s_N} \right)  \right)     }\dot{p}$$

where $\{f_N,s_N,\epsilon_N\}$ are material parameters, and $p$ is thematrix  equivalent plastic strain.

- **Chu-Needleman stress based** $$\dot{f}_{\mathrm{nuc}} = \frac{f_N}{s_N \sqrt{2\pi}} \exp{\left( -\frac{1}{2} \left(\frac{\sigma_I - \sigma_N}{s_N} \right)  \right)     }\dot{p}$$

where $\{f_N,s_N,\sigma_N\}$ are material parameters, and $\sigma_I$ is the maximal positive principal stress.

- **Power-Law strain based** $$\dot{f}_{\mathrm{nuc}} = f_N \left|\frac{p}{\epsilon_N} - 1 \right|^m \dot{p} $$

where $\{f_N,m,\epsilon_N\}$ are material parameters, and $p$ is thematrix  equivalent plastic strain.

- **Power-Law stress based** $$\dot{f}_{\mathrm{nuc}} = f_N \left|\frac{\sigma_I}{\sigma_N} - 1 \right|^m \dot{p} $$

where $\{f_N,m,\sigma_N\}$ are material parameters, and $\sigma_I$ is the maximal positive principal stress.

- **User-defined** $$\dot{f}_{\mathrm{nuc}} = \mathcal{F}\left(\mathrm{varInt}   \right) \dot{p}$$

where $\mathcal{F}$ is an user-defined function that may depend on stres and strain tensors invariants, as well as on (auxiliary)-state variables.

### Numerical implementation

All parameters may depend on external and internal state variables.

# References

