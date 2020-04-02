# Extension of the StandardElastoViscoPlasticity brick to account for porous materials

<!--
pandoc -f markdown+tex_math_single_backslash --filter=pandoc-crossref -M "crossrefYaml=pandoc-crossref.yaml" --filter=pandoc-citeproc --bibliography=bibliography.bib --number-sections PorousViscoplasticity.md -o PorousViscoplasticity.pdf
-->

\newcommand{\tsigma}{\underline{\sigma}}
\newcommand{\paren}[1]{{\left(#1\right)}}
\newcommand{\trace}[1]{{\mathrm{tr}\paren{#1}}}
\newcommand{\tenseur}[1]{\underline{#1}}
\newcommand{\tenseurq}[1]{\underline{\underline{\mathbf{#1}}}}
\newcommand{\tepsilonto}{\tenseur{\varepsilon}^{\mathrm{to}}}
\newcommand{\tepsilonel}{\tenseur{\varepsilon}^{\mathrm{el}}}
\newcommand{\tepsilonvis}{\tenseur{\varepsilon}^{\mathrm{vis}}}
\newcommand{\tdepsilonvis}{\tenseur{\dot{\varepsilon}}^{\mathrm{vis}}}
\newcommand{\tepsilonp}{\tenseur{\varepsilon}^{\mathrm{p}}}
\newcommand{\tdepsilonp}{\tenseur{\dot{\varepsilon}}^{\mathrm{p}}}
\newcommand{\sstar}{\sigma_{\star}}
\newcommand{\pr}{\mathrm{\sigma_{m}}}
\newcommand{\sigmaeq}{\sigma_{\mathrm{eq}}}

Constitutive equations for porous metallic equations are used to perform
ductile fracture simulations, adding the porosity as an internal state
variable.

Some implementations of these models are available in `MFront` (Gurson,
GTN, ...). This page discusses how to extend the
[`StandardElastoViscoPlasticity`
brick](http://tfel.sourceforge.net/StandardElastoViscoPlasticityBrick.html)
to this class of behaviours, allowing a declarative syntax similar as:

~~~~{.cxx}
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
    nucleation_model: "NucleationModel1",
    nucleation_model: "NucleationModel2",
  }
};
~~~~

> **Note**
> For backward compatibility, effect of the porosity on plastic flows will not be taken into account 
> if no porosity_evolution is taken into account.


Using the `porosity_evolution` section implies the following consequences:

- The porosity $f$ is added as an internal state variable ;

- Auxiliary state variable may be declared, as well as their evolution laws, if necessary ;

for viscoplastic flow.

## Some stress criteria coupled with porosity $\sstar$

The yield criterion is:

$$ g = \sstar(\tsigma,f) - R(p) \leq 0 $$

for plastic flow, and:

$$ g = \left< \frac{\sstar(\tsigma,f) - R(p)}{K}   \right>^n $$

for visco-plastic flow.

Different stress criteria are available in the litterature and are described below.

<!--
- **Green**

$$\sstar = \sqrt{\sigmaeq^{2} + 9 f  \tsigma_m^2} $$

where $\displaystyle{\sigmaeq = \sqrt{\frac{3}{2} \underline{s} : \underline{s}}}$ is the von Mises equivalent stress, and $\displaystyle{\tsigma_m = \frac{1}{3}\trace{\tsigma}$ the mean stress. The flow direction is:

$$\displaystyle{\underline{n} = \frac{\partial \sstar}{\partial \tsigma} = \frac{3 \underline{s} + 6 f \tsigma_m \underline{1}}{2\sstar}} $$

- **Elliptic**

$$\sstar = \sqrt{\tsigma:\underline{\bf{A}}:\tsigma} $$

where $\underline{\bf{A}}$ is a fourth-order tensor. Green model is a particular case of the elliptic model. The flow direction is:

$$\displaystyle{\underline{n} = \frac{\partial \sstar}{\partial \tsigma} =  \frac{\underline{\bf{A}}:\tsigma}{\sstar}  } $$
-->

- **Gurson**

$$ S = \paren{\frac{\sigmaeq}{\sstar}}^2 + 2 f \cosh{\paren{\frac{3}{2} \frac{\tsigma_m}{\sstar}   }} - 1 - f^2  = 0$$ 

which defined implicitly $\sstar$, where $\sigmaeq$ is the
von Mises equivalent stress, and $\tsigma_m$ the mean stress. The flow
direction is:

$$\underline{n} = \frac{\partial \sstar}{\partial \tsigma} = -\paren{\frac{\partial S}{\partial \sstar}}^{-1} \frac{\partial S}{\partial {\tsigma}}$$

where $\displaystyle{\paren{\frac{\partial S}{\partial \sstar}}}$ and $\displaystyle{\frac{\partial S}{\partial {\tsigma}}}$ are:

$$\paren{\frac{\partial S}{\partial \sstar}} = -2 \frac{\sigmaeq^2}{\sstar^3} - \frac{3 f \tsigma_m}{\sstar^2}\sinh{\left(\frac{3}{2} \frac{\tsigma_m}{\sstar}\right)} $$

$$\frac{\partial S}{\partial {\tsigma}} = 3 \frac{\underline{s}}{\sstar^2} + \frac{3 f}{\sstar}\sinh{\left(\frac{3}{2} \frac{\tsigma_m}{\sstar}\right)} \underline{1}  $$

- **GursonTvergaardNeedleman**

$$ S = \paren{\frac{\sigmaeq}{\sstar}}^2 + 2 q_1 f \cosh{\paren{\frac{3}{2} q_2 \frac{\tsigma_m}{\sstar}   }} - 1 - q_3 f^2  = 0$$ 

which defines implicitly $\sstar$, where $\sigmaeq$ is the
von Mises equivalent stress, and $\tsigma_m$ the mean stress. Gurson
model is a particular case of the GursonTvergaardNeedleman. The flow
direction is:

$$\underline{n} = \frac{\partial \sstar}{\partial \tsigma} = -\paren{\frac{\partial S}{\partial \sstar}}^{-1} \frac{\partial S}{\partial {\tsigma}}$$

where $\displaystyle{\paren{\frac{\partial S}{\partial \sstar}}}$ and $\displaystyle{\frac{\partial S}{\partial {\tsigma}}}$ are:

$$\paren{\frac{\partial S}{\partial \sstar}} = -2 \frac{\sigmaeq^2}{\sstar^3} - \frac{3 q_1 f \tsigma_m}{\sstar^2}\sinh{\left(\frac{3}{2} q_2 \frac{\tsigma_m}{\sstar}\right)} $$

$$\frac{\partial S}{\partial {\tsigma}} = 3 \frac{\underline{s}}{\sstar^2} + \frac{3 q_1 f}{\sstar}\sinh{\left(\frac{3}{2} q_2 \frac{\tsigma_m}{\sstar}\right)} \underline{1}  $$ 

- **UserDefinedGenericGrowth**

$$  S = A\frac{\tsigma_1}{\sstar} + B \cosh{\paren{ \frac{C \tsigma_2}{\sstar}   }} + D = 0$$ 

which defines implicitly $\sstar$. The parameters $\{A,B,C,D\}$
may depend on stress tensor and state variable. The derivative of these
parameters may be given to be accounted for in the Jacobian matrix.
Gurson and GursonTvergaardNeedleman models are particular cases of the
GursonTvergaardNeedleman. The flow direction is:

$$\underline{n} = \frac{\partial \sstar}{\partial \tsigma} = -\paren{\frac{\partial S}{\partial \sstar}}^{-1} \frac{\partial S}{\partial {\tsigma}}$$

where $\displaystyle{\paren{\frac{\partial S}{\partial \sstar}}}$ and $\displaystyle{\frac{\partial S}{\partial {\tsigma}}}$ are:

$$ \frac{\partial S}{\partial \sstar} = -2A \frac{\tsigma_1^2}{\sstar^3} - \frac{BC\tsigma_2}{\sstar^2}\sinh{\left(C \frac{\tsigma_2}{\sstar}\right)} $$

$$\begin{aligned}  \frac{\partial S}{\partial {\tsigma}} &=  \frac{\partial S}{\partial \tsigma_1} \frac{\partial \tsigma_1}{\partial \tsigma} + \frac{\partial S}{\partial \tsigma_2} \frac{\partial \tsigma_2}{\partial \tsigma} \\ &= \left[2A \frac{\tsigma_1}{\sstar^2}   \right]\frac{\partial \tsigma_1}{\partial \tsigma} \\ &+ \left[\frac{BC}{\sstar}\sinh{\left(C \frac{\tsigma_2}{\sstar}\right)}   \right]\frac{\partial \tsigma_2}{\partial \tsigma}  \end{aligned} $$

- **UserDefinedGenericCoalescence**

$$ \sstar = A \tsigma_I$$

where $\tsigma_I$ is the maximal principal stress. The parameter $A$ may
depend on stress tensor and state variables. The derivative of this
parameter may be given to be accounted for in the Jacobian matrix. The
flow direction is:

$$\underline{n} = \frac{\partial \sstar}{\partial \tsigma} = A e_I \otimes e_I$$

where $e_I$ is the eigenvector associated with $\tsigma_I$.

## Effect of the porosity on the flow rule

In most micromechanical models, the flow rule is modified by the
porosity, as follows:

\[
\tdepsilonp = (1 - f)\,\dot{p} \frac{\partial \sstar}{\partial \tsigma}
\]

for plastic flow, and:

\[
\tdepsilonp = (1 - f)\,g \frac{\partial \sstar}{\partial \tsigma}
\]

## Porosity evolution

The evolution of the porosity is given a the sum of:

- **nucleation terms** $f^i_{\mathrm{nuc}}$
- **growth term** deduced from the porous (visco-)plastic flow $f_{\mathrm{growth}}$

The porosity evolution is thus given by the following equation:

\[
\dot{f} = \sum_i \dot{f}^i_{\mathrm{nuc}} + \sum_j\dot{f}^{j}_{\mathrm{growth}}
\]

### Some nucleation models

Different nucleation models are available and are described below.
Multiple nucleation terms can be used simultaneously.

- **Chu-Needleman strain based**
  \[
    \dot{f}_{\mathrm{nuc}} = \frac{f_N}{s_N \sqrt{2\pi}} \exp\paren{
    -\frac{1}{2} \paren{\frac{p - \epsilon_N}{s_N}}^{2}}\dot{p}
  \]
  where $\{f_N,s_N,\epsilon_N\}$ are material parameters, and $p$ is
  the matrix equivalent plastic strain.
- **Chu-Needleman stress based**
  \[
  \dot{f}_{\mathrm{nuc}} = \frac{f_N}{s_N \sqrt{2\pi}}
  \exp\paren{-\frac{1}{2} \paren{\frac{\tsigma_I - \tsigma_N}{s_N}}^{2}}\dot{p}
  \]
  where $\{f_N,s_N,\tsigma_N\}$ are material parameters, and $\tsigma_I$ is the maximal
  positive principal stress.
- **Power-Law strain based**
  \[
    \dot{f}_{\mathrm{nuc}} = f_N \left|\frac{p}{\epsilon_N} - 1 \right|^m \dot{p}
  \]
  where $\{f_N,m,\epsilon_N\}$ are material parameters, and $p$ is
  the matrix equivalent plastic strain.
- **Power-Law stress based**
  \[
  \dot{f}_{\mathrm{nuc}} = f_N \left|\frac{\tsigma_I}{\tsigma_N} - 1 \right|^m \dot{p}
  \]
  where $\{f_N,m,\tsigma_N\}$ are material parameters, and $\tsigma_I$ is the maximal
  positive principal stress.
- **User-defined**
  \[
  \dot{f}_{\mathrm{nuc}} = \mathcal{F}\paren{\mathrm{varInt}  } \dot{p}
  \]
  where $\mathcal{F}$ is an user-defined function that may depend on stres and strain
  tensors invariants, as well as on (auxiliary)-state variables.

### Growth term

The growth term is deduced from from the porous (visco-)plastic flow based on the assumption of volume conservation:

$$\dot{f}_{\mathrm{growth}} = (1 - f)\,\sum_{j}\trace{\dot{\epsilon}_{p}^{j}} $$

where $\dot{\epsilon}_{p}^{j}$ is the rate of the (visco-)plastic strain
tensor associated with the \(jth\) flow.

### Numerical implementation

#### Implicit resolution

The system of equations to be solved are:

$$ \begin{aligned} \dot{\epsilon}_{el} + \tdepsilonp - \dot{\epsilon}_{to} &= 0 \\ \sstar - R(p) &= 0 \\ \dot{f} - \dot{f}_{\mathrm{growth}} - \sum_i \dot{f}^i_{\mathrm{nuc}}  &=0  \end{aligned}$$

A semi-implicit method is used to solve these equations according to the
variables $\{\Delta \epsilon_{el}, \Delta p, \Delta f \}$:

$$
\begin{aligned} 
 \mathcal{R}_{\Delta \epsilon_{el}} = \Delta \epsilon_{el} + (1 - f -\Delta f) \Delta p \underline{n} - \Delta \epsilon_{to} &= 0 \\
 \mathcal{R}_{\Delta p} = \sstar - R(p + \Delta p) &= 0 \\ 
 \mathcal{R}_{\Delta f} =  \Delta f - (1 - f -\Delta f)^2 \Delta p \, \mathrm{trace}\left(\underline{n}\right) - \sum_i \Delta f^i_{\mathrm{nuc}}  &=0
\end{aligned}
$$

where all quantities are evaluated at $t + \theta \Delta t$. Solving
this system using a Newton-Raphson algorithm requires computing the
Jacobain matrix:

$$\left[
  \begin{array}{lll}
\displaystyle{ \frac{\partial \mathcal{R}_{\Delta \underline{\varepsilon}^e}}{\partial \Delta \underline{\varepsilon}^e}}   &  \displaystyle{ \frac{\partial \mathcal{R}_{\Delta \underline{\varepsilon}^e}}{\partial \Delta f}}   &  \displaystyle{ \frac{\partial \mathcal{R}_{\Delta \underline{\varepsilon}^e}}{\partial \Delta p} }    \\
 \displaystyle{ \frac{\partial \mathcal{R}_{\Delta f}}{\partial \Delta \underline{\varepsilon}^e} }  &  \displaystyle{ \frac{\partial \mathcal{R}_{\Delta f}}{\partial \Delta f} }  &  \displaystyle{ \frac{\partial \mathcal{R}_{\Delta f}}{\partial \Delta p}}      \\
 \displaystyle{ \frac{\partial \mathcal{R}_{\Delta p}}{\partial \Delta \underline{\varepsilon}^e}}   & \displaystyle{  \frac{\partial \mathcal{R}_{\Delta }}{\partial \Delta f} }  & \displaystyle{  \frac{\partial \mathcal{R}_{\Delta p}}{\partial \Delta p}}     \\
\end{array}
\right] $$

The following assumptions are made to compute the different terms of the Jacobian matrix:

- The dependence of the material parameters on the state variables are
  disregarded, unless given explicitly for the user-defined models.

#### Improving the robustness of the numerical integration

Newton-Raphson algorithm may fail finding the solution of the non-linear
system of equations, especially when the time step leads to strong
increase of the porosity. In order to improve the robustness of the
numerical integration, two strategies are used:

- In case of non convergence, the system of equations is solved first
  assuming a fixed porosity, and upon convergence a second time allowing
  the porosity to vary.

- If the previous strategy does not lead to convergence, the system of
  equations is solved first assuming a fixed porosity, and the equation
  related to porosity is integrated explicitly.

#### Material failure

## Design choices

### Enrichment of the `StressCriterion` and `InelasticFlow` interfaces

The `InelasticFlow` interface is used by the
`StandardElastoViscoPlasticity` brick to handle inelastic flows. It uses
the `StressCriterion` interface to describe it stress criterion and, for
non-associated flows, its flow criterion.

For the brick to properly treat inelastic flows coupled with porosity, a
new method called `isCoupledWithPorosityEvolution` has been added to
those interface. This method returns a boolean value and does take any
argument.

For inelastic flows, the default implementation of the
`isCoupledWithPorosityEvolution`, declared in the `InelasticFlowBase`
class, returns `true` if its stress criterion or if its flow criterion
(if any) declares to be coupled with the porosity evolution.

The `isCoupledWithPorosityEvolution` of a stress criterion must return
`true` if and only if the expression of the stress criterion explicitly
depends on the porosity.

> **Note**
>
> Implicitly, the brick expects that a stress criterion coupled with
> porosity is **not** deviatoric, i.e., that this stress criterion
> contributes to the porosity growth. The `isNormalDeviatoric`
> method of such a stress criterion must return `true`. This is checked
> in the `InelasticFlowBase` class.

### Evolution of the porosity

#### Conditions for the brick to contribute to the porosity evolution

The evolution of the porosity is taken into account:

- if a nucleation model is declared.
- if one stress inelastic flow declares being coupled with the porosity
  evolution, i.e. that its stress criterion or its flow criterion is
  coupled with the porosity evolution.
- if the `porosity_evolution` section is explicitly declared, even if
  empty.

For example, this declaration will automatically lead to a porosity
growth:

~~~~{.cxx}
@Brick StandardElastoViscoPlasticity{
  stress_potential : "Hooke" {
    young_modulus : 150.e3,
    poisson_ratio : 0.3
  },
  inelastic_flow : "Plastic" {
    criterion : "Gurson1975" {},
    isotropic_hardening : "Linear" {R0 : "0"}
  }
};
~~~~~~~~

> **Note**
> 
> It is important to note that, by default (if none of the three above
> conditions are met), no contribution to the porosity growth will be
> taken into account, even if the flow direction has an hydrostatic
> component. For example, the following declaration will not lead to any
> porosity growth:
> 
> ~~~~{.cxx}
> @Brick StandardElastoViscoPlasticity{
>   stress_potential : "Hooke" {
>     young_modulus : 150.e3,
>     poisson_ratio : 0.3
>   },
>   inelastic_flow : "Plastic" {
>     criterion : "MohrCoulomb" {
>       c : 3.e1,      // cohesion
>       phi : 0.523598775598299,    // friction angle angle
>       lodeT : 0.506145483078356,  // transition angle (Abbo and Sloan)
>       a : 1e1       // tension cuff-off parameter
>     },
>     isotropic_hardening : "Linear" {R0 : "0"}
>   }
> };
> ~~~~~~~~
> 
> However, this declaration will lead to a porosity growth:
> 
> ~~~~{.cxx}
> @Brick StandardElastoViscoPlasticity{
>   stress_potential : "Hooke" {
>     young_modulus : 150.e3,
>     poisson_ratio : 0.3
>   },
>   inelastic_flow : "Plastic" {
>     criterion : "MohrCoulomb" {
>       c : 3.e1,      // cohesion
>       phi : 0.523598775598299,    // friction angle angle
>       lodeT : 0.506145483078356,  // transition angle (Abbo and Sloan)
>       a : 1e1       // tension cuff-off parameter
>     },
>     isotropic_hardening : "Linear" {R0 : "0"}
>   }
>   porosity_evolution: {}
> };
> ~~~~~~~~

#### Declaration of the porosity as a state variable (if required)

If the evolution of the porosity is taken into account, a state variable
called `f` with the glossary name `Porosity` is automatically declared
if no state variable with this glossary name has been declared. In the
latter case, this variable is used (and updated) by the brick.

This choice allows the user to easily add new nucleation model or to add
a new inelastic flow coupled with porosity by adding the appropriate
state variables and adding the associated implicit equations in the
`@Integrator` code block.

For example, as follows:

~~~~{.cxx}
@ExternalStateVariable real ss;
ss.setGlossaryName("SolidSwelling");

@Brick StandardElastoViscoPlasticity{
  stress_potential : "Hooke" {
    young_modulus : 150.e3,
    poisson_ratio : 0.3
  },
  inelastic_flow : "Plastic" {
    criterion : "Gurson1975" {},
    isotropic_hardening : "Linear" {R0 : "0"}
  }
};

@Integrator{
  // adding the contribution of the solid swelling
  // the porosity increase
  ff -= ;
}
~~~~~~~~

### Effect of the porosity on the flow rule

If the stress criterion is coupled with the porosity, the strain rate is
given by:

\[
\tdepsilonp = (1 - f)\,\dot{p} \tenseur{n}
\]

### Saving individual contributions to the porosity evolutions in dedicated auxiliary state variables

The porosity evolves either due to nucleation or growth. For
post-processing reasons, it may be worth to distinguish those
contributions in dedicated auxiliary state variables. However, for
performance reasons (mostly because additional auxiliary state variables
implied a memory overhead), this shall not be the default choice.

The brick allows the user to specify if those additional variables shall
be defined for all mechanisms in the `porosition_evolution` section as
follows:

~~~~{.cxx}
  porosity_evolution: {
    save_individual_porosity_increase: true
  }
~~~~

However, this behaviour can be overloaded in every inelastic flow
sections and every nucleation models by setting the
`save_porosity_increase` boolean variable.

For example, one may use the following declaration:

~~~~{.cxx}
  inelastic_flow : "Plasticity" {
    criterion : "Gurson1975",
    isotropic_hardening : "Voce" {R0 : 200, Rinf : 100, b : 20},
    save_porosity_increase : true
  }
~~~~

> **Note**
>
> Inelastic flows which declare that the flow is deviatoric
> discard those options and never declare an auxiliary state variable
> associated with the porosity growth.






## References

