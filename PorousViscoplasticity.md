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

$$\sigma^{\star} = \sqrt{\sigma_{vM}^{2} + 9 f  \sigma_m^2} $$

where $\displaystyle{\sigma_{vM} = \sqrt{\frac{3}{2} \underline{s} : \underline{s}}}$ is the von Mises equivalent stress, and $\displaystyle{\sigma_m = \frac{1}{3}\mathrm{trace}\left(\underline{\sigma}\right)}$ the mean stress. The flow direction is:

$$\displaystyle{\underline{n} = \frac{\partial \sigma^{\star}}{\partial \underline{\sigma}} = \frac{3 \underline{s} + 6 f \sigma_m \underline{1}}{2\sigma^{\star}}} $$

- **Elliptic**

$$\sigma^{\star} = \sqrt{\underline{\sigma}:\underline{\bf{A}}:\underline{\sigma}} $$

where $\underline{\bf{A}}$ is a fourth-order tensor. Green model is a particular case of the elliptic model. The flow direction is:

$$\displaystyle{\underline{n} = \frac{\partial \sigma^{\star}}{\partial \underline{\sigma}} =  \frac{\underline{\bf{A}}:\underline{\sigma}}{\sigma^{\star}}  } $$

- **Gurson**

$$ S = \left( \frac{\sigma_{vM}}{\sigma^{\star}} \right)^2 + 2 f \cosh{\left( \frac{3}{2} \frac{\sigma_m}{\sigma^{\star}}    \right)} - 1 - f^2  = 0$$ 

which defined implicitly $\sigma^{\star}$, where $\sigma_{vM}$ is the von Mises equivalent stress, and $\sigma_m$ the mean stress. The flow direction is:

$$\underline{n} = \frac{\partial \sigma^{\star}}{\partial \underline{\sigma}} = -\left( \frac{\partial S}{\partial \sigma_{\star}} \right)^{-1} \frac{\partial S}{\partial {\underline{\sigma}}}$$

where $\displaystyle{\left( \frac{\partial S}{\partial \sigma_{\star}} \right)}$ and $\displaystyle{\frac{\partial S}{\partial {\underline{\sigma}}}}$ are:

$$\left( \frac{\partial S}{\partial \sigma_{\star}} \right) = -2 \frac{\sigma_{vM}^2}{\sigma_{\star}^3} - \frac{3 f \sigma_m}{\sigma_{\star}^2}\sinh{\left(\frac{3}{2} \frac{\sigma_m}{\sigma_{\star}}\right)} $$

$$\frac{\partial S}{\partial {\underline{\sigma}}} = 3 \frac{\underline{s}}{\sigma_{\star}^2} + \frac{3 f}{\sigma_{\star}}\sinh{\left(\frac{3}{2} \frac{\sigma_m}{\sigma_{\star}}\right)} \underline{1}  $$

- **GursonTvergaardNeedleman**

$$ S = \left( \frac{\sigma_{vM}}{\sigma^{\star}} \right)^2 + 2 q_1 f \cosh{\left( \frac{3}{2} q_2 \frac{\sigma_m}{\sigma^{\star}}    \right)} - 1 - q_3 f^2  = 0$$ 

which defines implicitly $\sigma^{\star}$, where $\sigma_{vM}$ is the von Mises equivalent stress, and $\sigma_m$ the mean stress. Gurson model is a particular case of the GursonTvergaardNeedleman. The flow direction is:

$$\underline{n} = \frac{\partial \sigma^{\star}}{\partial \underline{\sigma}} = -\left( \frac{\partial S}{\partial \sigma_{\star}} \right)^{-1} \frac{\partial S}{\partial {\underline{\sigma}}}$$

where $\displaystyle{\left( \frac{\partial S}{\partial \sigma_{\star}} \right)}$ and $\displaystyle{\frac{\partial S}{\partial {\underline{\sigma}}}}$ are:

$$\left( \frac{\partial S}{\partial \sigma_{\star}} \right) = -2 \frac{\sigma_{vM}^2}{\sigma_{\star}^3} - \frac{3 q_1 f \sigma_m}{\sigma_{\star}^2}\sinh{\left(\frac{3}{2} q_2 \frac{\sigma_m}{\sigma_{\star}}\right)} $$

$$\frac{\partial S}{\partial {\underline{\sigma}}} = 3 \frac{\underline{s}}{\sigma_{\star}^2} + \frac{3 q_1 f}{\sigma_{\star}}\sinh{\left(\frac{3}{2} q_2 \frac{\sigma_m}{\sigma_{\star}}\right)} \underline{1}  $$ 

- **UserDefinedGenericGrowth**

$$  S = A\frac{\sigma_1}{\sigma^{\star}} + B \cosh{\left(  \frac{C \sigma_2}{\sigma^{\star}}    \right)} + D = 0$$ 

which defines implicitly $\sigma^{\star}$. The parameters $\{A,B,C,D\}$
 may depend on stress tensor and state variable. The derivative of these parameters may be given to be accounted for in the Jacobian matrix. Gurson and GursonTvergaardNeedleman models are particular cases of the GursonTvergaardNeedleman. The flow direction is:

$$\underline{n} = \frac{\partial \sigma^{\star}}{\partial \underline{\sigma}} = -\left( \frac{\partial S}{\partial \sigma_{\star}} \right)^{-1} \frac{\partial S}{\partial {\underline{\sigma}}}$$

where $\displaystyle{\left( \frac{\partial S}{\partial \sigma_{\star}} \right)}$ and $\displaystyle{\frac{\partial S}{\partial {\underline{\sigma}}}}$ are:

$$ \frac{\partial S}{\partial \sigma_{\star}} = -2A \frac{\sigma_1^2}{\sigma_{\star}^3} - \frac{BC\sigma_2}{\sigma_{\star}^2}\sinh{\left(C \frac{\sigma_2}{\sigma_{\star}}\right)} $$

$$\begin{aligned}  \frac{\partial S}{\partial {\underline{\sigma}}} &=  \frac{\partial S}{\partial \sigma_1} \frac{\partial \sigma_1}{\partial \underline{\sigma}} + \frac{\partial S}{\partial \sigma_2} \frac{\partial \sigma_2}{\partial \underline{\sigma}} \\ &= \left[2A \frac{\sigma_1}{\sigma_{\star}^2}   \right]\frac{\partial \sigma_1}{\partial \underline{\sigma}} \\ &+ \left[\frac{BC}{\sigma_{\star}}\sinh{\left(C \frac{\sigma_2}{\sigma_{\star}}\right)}   \right]\frac{\partial \sigma_2}{\partial \underline{\sigma}}  \end{aligned} $$

- **UserDefinedGenericCoalescence**

$$ \sigma^{\star} = A \sigma_I$$

where $\sigma_I$ is the maximal principal stress. The parameter $A$  may depend on stress tensor and state variables. The derivative of this parameter may be given to be accounted for in the Jacobian matrix. The flow direction is:

$$\underline{n} = \frac{\partial \sigma^{\star}}{\partial \underline{\sigma}} = A e_I \otimes e_I$$

where $e_I$ is the eigenvector associated with $\sigma_I$.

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

#### Implicit resolution

The system of equations to be solved are:

$$ \begin{aligned} \dot{\epsilon}_{el} + \dot{\epsilon}_p - \dot{\epsilon}_{to} &= 0 \\ \sigma_{\star} - R(p) &= 0 \\ \dot{f} - \dot{f}_{\mathrm{growth}} - \sum_i \dot{f}^i_{\mathrm{nuc}}  &=0  \end{aligned}$$

A semi-implicit method is used to solve these equations according to the variables $\{\Delta \epsilon_{el}, \Delta p, \Delta f \}$:

$$ \begin{aligned} \mathcal{R}_{\Delta \epsilon_{el}} = \Delta \epsilon_{el} + (1 - f -\Delta f) \Delta p \underline{n} - \Delta \epsilon_{to} &= 0 \\ \mathcal{R}_{\Delta p} = \sigma_{\star} - R(p + \Delta p) &= 0 \\ \mathcal{R}_{\Delta f} =  \Delta f - (1 - f -\Delta f)^2 \Delta p \, \mathrm{trace}\left(\underline{n}\right) - \sum_i \Delta f^i_{\mathrm{nuc}}  &=0  \end{aligned}$$

where all quantities are evaluated at $t + \theta \Delta t$. Solving this system using a Newton-Raphson algorithm requires computing the Jacobain matrix:

$$\left[
  \begin{array}{lll}
\displaystyle{ \frac{\partial \mathcal{R}_{\Delta \underline{\varepsilon}^e}}{\partial \Delta \underline{\varepsilon}^e}}   &  \displaystyle{ \frac{\partial \mathcal{R}_{\Delta \underline{\varepsilon}^e}}{\partial \Delta f}}   &  \displaystyle{ \frac{\partial \mathcal{R}_{\Delta \underline{\varepsilon}^e}}{\partial \Delta p} }    \\
 \displaystyle{ \frac{\partial \mathcal{R}_{\Delta f}}{\partial \Delta \underline{\varepsilon}^e} }  &  \displaystyle{ \frac{\partial \mathcal{R}_{\Delta f}}{\partial \Delta f} }  &  \displaystyle{ \frac{\partial \mathcal{R}_{\Delta f}}{\partial \Delta p}}      \\
 \displaystyle{ \frac{\partial \mathcal{R}_{\Delta p}}{\partial \Delta \underline{\varepsilon}^e}}   & \displaystyle{  \frac{\partial \mathcal{R}_{\Delta }}{\partial \Delta f} }  & \displaystyle{  \frac{\partial \mathcal{R}_{\Delta p}}{\partial \Delta p}}     \\
\end{array}
\right] $$

The following assumptions are made to compute the different terms of the Jacobian matrix:

- The dependence of the material parameters on the state variables are disregarded, unless given explicitly for the user-defined models.

#### Improving the robustness of the numerical integration

Newton-Raphson algorithm may fail finding the solution of the non-linear system of equations, especially when the time step leads to strong increase of the porosity. In order to improve the robustness of the numerical integration, two strategies are used:

- In case of non convergence, the system of equations is solved first assuming a fixed porosity, and upon convergence a second time allowing the porosity to vary.

- If the previous strategy does not lead to convergence, the system of equations is solved first assuming a fixed porosity, and the equation related to porosity is integrated explicitly.

#### Material failure


# References

