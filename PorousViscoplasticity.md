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


## General framework

Constitutive equations for porous metallic equations are used to perform ductile fracture simulations, adding the porosity as an internal state variable. Some implementations of these models are available in `MFront` (Gurson, GTN, ...). This page describes how one may extend the [`StandardElastoViscoPlasticity` brick](http://tfel.sourceforge.net/StandardElastoViscoPlasticityBrick.html) to this class of behaviours, allowing a declarative syntax similar as:

````cxx
@Brick "StandardElastoViscoPlasticity" {
   stress_potential : "Hooke" {
      young_modulus : 200e9,
      poisson_ratio : 0.3
   },
   inelastic_flow : "Plastic" {
      criterion : "GursonTvergaardNeedleman" {
         q1 : 1.5,
         q2 : 1.0,
         q3 : 2.2,
         fc : 0.01,
         fr : 0.1
      },
      isotropic_hardening : "Linear" {
         R0 : 150e6
      }
   },
   porosity_evolution : {
      nucleation_model : "Chu_Needleman" {
         An : 0.01,
         pn : 0.1,
         sn : 0.1
      },
      growth_model : "StandardPlasticModel"
};
````

> **Note**
> For backward compatibility, effect of the porosity on plastic flows will not be taken into account 
> if no porosity_evolution is taken into account.


A porous model is defined by a stress criterion and an associated flow rule [@mealor_2004]:

$$\phi(\underline{\sigma},f) = \sigma_{\star} \ \ \ \ \ \ \ \ \ \ \ 
\dot{\underline{\epsilon}}_p = (1 - f) \dot{p} \frac{\partial \sigma_{\star}}{\partial \underline{\sigma}} $$

where $f$ is the porosity, $p$ the equivalent plastic strain in the matrix.

> **Note**
> The term $(1-f)$ comes from the definition of $p$ as the equivalent plastic strain in the matrix through the modelling of hardening:
> $\displaystyle{\underline{\sigma}:\dot{\underline{\epsilon}}_p = \dot{\lambda} \underline{\sigma} : \frac{\partial \sigma_{\star}}{\partial \underline{\sigma}}} = \dot{\lambda} \sigma_{\star} = (1 - f)R(p) \dot{p} \Rightarrow \dot{\lambda} = (1 - f) \dot{p}$. Some model may not account for this $(1-f)$ term, thus one should be able to deactivate it if necessary.

The evolution of porosity is composed of two terms: one due to plastic flow and another one due to nucleation $f^i_{\mathrm{nuc}}$:

$$\dot{f} = (1 - f)\mathrm{trace}\left(\dot{\underline{\epsilon}}_p\right) + \sum_i \dot{f}^i_{\mathrm{nuc}} \dot{p}$$

Assuming a single porous stress criterion, the constitutive equations lead to the following system to be solved for an elastoplastic evolution:

$$ \begin{aligned} \dot{\underline{\epsilon}}_{el} + \dot{\underline{\epsilon}}_p - \dot{\underline{\epsilon}}_{to} &= 0 \\ \sigma_{\star} - R(p) &= 0 \\ \dot{f} - (1 - f)\mathrm{trace}\left(\dot{\underline{\epsilon}}_p\right) - \sum_i \dot{f}^i_{\mathrm{nuc}} \dot{p}  &=0  \end{aligned}$$

A semi-implicit method is used to solve these equations according to the variables $\{\Delta \epsilon_{el}, \Delta p, \Delta f \}$:

$$ \begin{aligned} \mathcal{R}_{\Delta \underline{\epsilon}_{el}} = \Delta \underline{\epsilon}_{el} + (1 - f \big|_{t+\theta \Delta t}) \Delta p \, \frac{\partial \sigma_{\star}}{\partial \underline{\sigma}}\big|_{t+\theta \Delta t} - \Delta \underline{\epsilon}_{to} &= 0 \\ \mathcal{R}_{\Delta p} = \sigma_{\star} - R(p\big|_{t+\theta \Delta t}) &= 0 \\ \mathcal{R}_{\Delta f} =  \Delta f - (1 - f\big|_{t+\theta \Delta t})^2 \Delta p \, \mathrm{trace}\left(\frac{\partial \sigma_{\star}}{\partial \underline{\sigma}}\big|_{t+\theta \Delta t}\right) - \sum_i  f^i_{\mathrm{nuc}}\big|_{t+\theta \Delta t} \Delta p  &=0  \end{aligned}$$

Solving this system using a Newton-Raphson algorithm requires computing the Jacobian matrix:

$$\left[
\begin{array}{lll}
\displaystyle{ \frac{\partial \mathcal{R}_{\Delta \underline{\varepsilon}_{el}}}{\partial \Delta \underline{\varepsilon}_{el}}}   &  \displaystyle{ \frac{\partial \mathcal{R}_{\Delta \underline{\varepsilon}_{el}}}{\partial \Delta f}}   &  \displaystyle{ \frac{\partial \mathcal{R}_{\Delta \underline{\varepsilon}_{el}}}{\partial \Delta p} }    \\
\displaystyle{ \frac{\partial \mathcal{R}_{\Delta f}}{\partial \Delta \underline{\varepsilon}_{el}} }  &  \displaystyle{ \frac{\partial \mathcal{R}_{\Delta f}}{\partial \Delta f} }  &  \displaystyle{ \frac{\partial \mathcal{R}_{\Delta f}}{\partial \Delta p}}      \\
\displaystyle{ \frac{\partial \mathcal{R}_{\Delta p}}{\partial \Delta \underline{\varepsilon}_{el}}}   & \displaystyle{  \frac{\partial \mathcal{R}_{\Delta p}}{\partial \Delta f} }  & \displaystyle{  \frac{\partial \mathcal{R}_{\Delta p}}{\partial \Delta p}}     \\
\end{array}
\right] $$\\

where the different terms can be written as [@mealor_2004]:

$$
\begin{aligned}
\frac{\partial \mathcal{R}_{\Delta \underline{\varepsilon}_{el}}}{\partial \Delta \underline{\varepsilon}_{el}} &=  \underline{\bf{1}} + \theta \Delta p \; \bigg(1 - f \big|_{t+\theta \Delta t}\bigg) \frac{\partial^2 \sigma_{\star}}{\partial \underline{\sigma}^2}|_{t+\theta \Delta t} : \underline{\bf{D}}|_{t+\theta \Delta t} \\
\frac{\partial \mathcal{R}_{\Delta \underline{\varepsilon}_{el}}}{\partial \Delta p} &= \bigg(1 - f \big|_{t+\theta \Delta t}\bigg) \frac{\partial \sigma_{\star}}{\partial \underline{\sigma}}|_{t+\theta \Delta t} \\
\frac{\partial \mathcal{R}_{\Delta \underline{\varepsilon}_{el}}}{\partial \Delta f} &= \theta \Delta p \; \bigg( \bigg(1 - f \big|_{t+\theta \Delta t}\bigg) \frac{\partial^2 \sigma_{\star}}{\partial \underline{\sigma} \partial f} |_{t+\theta \Delta t} - \frac{\partial \sigma_{\star}}{\partial \underline{\sigma}}|_{t+\theta \Delta t} \bigg) \\
\frac{\partial \mathcal{R}_{\Delta p}}{\partial \Delta \underline{\varepsilon}_{el}} &= \theta \; \frac{\partial \sigma_{\star}}{\partial \underline{\sigma}}|_{t+\theta \Delta t} : \underline{\bf{D}}|_{t+\theta \Delta t} \\
\frac{\partial \mathcal{R}_{\Delta p}}{\partial \Delta p} &= - \theta \; \frac{d R(p)}{d p} \\ 
\frac{\partial \mathcal{R}_{\Delta p}}{\partial \Delta f} &= \theta \; \frac{\partial \sigma_{\star}}{\partial f} |_{t+\theta \Delta t} \\
\frac{\partial \mathcal{R}_{\Delta f}}{\partial \Delta \underline{\varepsilon}_{el}} &= - \theta \; \Delta p \; \bigg(1 - f|_{t+\theta \Delta t}\bigg)^2 \; \bigg(\frac{\partial^2 \sigma_{\star}}{\partial \underline{\sigma}^2}       |_{t+\theta \Delta t} : \underline{\bf{D}}|_{t+\theta \Delta t} \bigg) : \underline{1} - \theta \Delta p \sum_i \frac{\partial f_{\mathrm{nuc}}^i}{\partial \underline{\sigma}}       |_{t+\theta \Delta t} : \underline{\bf{D}}|_{t+\theta \Delta t} \\
\frac{\partial \mathcal{R}_{\Delta f}}{\partial \Delta p} &= - \bigg(1 - f|_{t+\theta \Delta t}\bigg)^2 \; \frac{\partial \sigma_{\star}}{\partial \underline{\sigma}}|_{t+\theta \Delta t} : \underline{1} - \theta \Delta p \sum_i \frac{\partial f_{\mathrm{nuc}}^i}{\partial p}       |_{t+\theta \Delta t} - \sum_i f_{\mathrm{nuc}}^i       |_{t+\theta \Delta t} \\
\frac{\partial \mathcal{R}_{\Delta f}}{\partial \Delta f} &= 1 - \theta \; \Delta p \; \bigg(1 - f|_{t+\theta \Delta t}\bigg) \bigg(-2 \; \frac{\partial \sigma_{\star}}{\partial \underline{\sigma}} +  \bigg(1 - f|_{t+\theta \Delta t}\bigg) \; \frac{\partial^2 \sigma_{\star}}{\partial \underline{\sigma} \partial f}   \bigg) \underline{I} - \theta \Delta p \sum_i \frac{\partial f_{\mathrm{nuc}}^i}{\partial f}       |_{t+\theta \Delta t} \\
\end{aligned}
$$

Therefore, the definition of a porous model requires to give the following expressions:

$$\left\{\sigma_{\star}, \frac{\partial \sigma_{\star}}{\partial \underline{\sigma}}, \frac{\partial \sigma_{\star}}{\partial  \partial f}, \frac{\partial^2 \sigma_{\star}}{\partial \underline{\sigma}^2}, \frac{\partial^2 \sigma_{\star}}{\partial \underline{\sigma} \partial f}     \right\} $$

as well as the following expressions for each nucleation mechanism:

$$\left\{f_{\mathrm{nuc}}^i, \frac{\partial f_{\mathrm{nuc}}^i}{\partial \underline{\sigma}}, \frac{\partial f_{\mathrm{nuc}}^i}{\partial p} , \frac{\partial f_{\mathrm{nuc}}^i}{\partial f}      \right\} $$ 
In the following, these expressions are detailed for the stress criteria and nucleation formulas currently implemented into the brick.


## Stress criteria

Different stress criteria implemented in the brick are described below.

- **Green** [@fritzen_computational_2013]

$$\sigma_{\star} = \sqrt{\sigma_{vM}^{2} + 9 f  \sigma_m^2} $$

where $\displaystyle{\sigma_{vM} = \sqrt{\frac{3}{2} \underline{s} : \underline{s}}}$ is the von Mises equivalent stress, and $\displaystyle{\sigma_m = \frac{1}{3}\mathrm{trace}\left(\underline{\sigma}\right)}$ the mean stress. The first and second order derivatives are:

$$
\begin{aligned}
\frac{\partial \sigma_{\star}}{\partial \underline{\sigma}} &= \frac{3 \underline{s} + 6 f \sigma_m \underline{1}}{2\sigma^{\star}} \\
\frac{\partial \sigma_{\star}}{\partial f} &= \frac{9 \sigma_m^2}{2\sigma^{\star}} \\
\frac{\partial^2 \sigma_{\star}}{\partial \underline{\sigma}^2} &= \frac{1}{\sigma_{\star}} \; \bigg(\underline{M} + f \; \underline{1} \otimes \underline{1}) - \frac{\partial \sigma_{\star}}{\partial \underline{\sigma}} \otimes \frac{\partial \sigma_{\star}}{\partial \underline{\sigma}} \bigg)\\
\frac{\partial^2 \sigma_{\star}}{\partial \underline{\sigma} \partial f}    &= \frac{1}{\sigma_{\star}} \;  \; \bigg( 3 \sigma_m \underline{1} - \frac{\partial \sigma_{\star}}{\partial \underline{\sigma}} \frac{\partial \sigma_{\star}}{\partial f}\bigg)\\
\end{aligned}
$$

> **Note** This model is a particular case of [@fritzen_computational_2013] and is implemented mainly as a simple working example of a porous stress criterion. 

- **GursonTvergaardNeedleman** [@tvergaardneedleman1984]

$$ S = \left( \frac{\sigma_{vM}}{\sigma_{\star}} \right)^2 + 2 q_1 f_{\star} \cosh{\left( \frac{3}{2} q_2 \frac{\sigma_m}{\sigma_{\star}}    \right)} - 1 - q_3 f_{\star}^2  = 0$$ 

which defines implicitly $\sigma^{\star}$, where $\sigma_{vM}$ is the von Mises equivalent stress, and $\sigma_m$ the mean stress. $f_{\star}$ is defined such that :

$$
f_{\star} = \left\{
\begin{array}{ll}
\delta f & \mbox{if } f < f_c \\
f_c + \delta (f - f_c)  & \mbox{otherwise}
\end{array}
\right. $$

and :

$$
\delta = \left\{
\begin{array}{ll}
1 & \mbox{si } f < f_c \\
\frac{\frac{1}{q_1} - f_c }{f_r - f_c}   & \mbox{otherwise}
\end{array}
\right. $$

The parameters of the model are:

$$\left\{q_1,q_2,q_3,f_c,f_r \right\} $$

For $\left\{q_1,q_2,q_3,f_c,f_r \right\} = \left\{1,1,1,+\infty,-\right\}$, Gurson-Tvergaard-Needleman model reduces to the Gurson model [@gurson1977] which has no free parameter.

As $\sigma_{\star}$ is defined implicitly through $S(\underline{\sigma},\sigma_{\star},f) =0$, the first and second order derivatives of the function S are required to compute the first and second order derivatives of $\sigma_{\star}$:

$$
\begin{aligned}
\frac{\partial S}{\partial \sigma_{\star}} &= -2 \frac{\sigma_{vM}^2}{\sigma_{\star}^3} - \frac{3 q_1 q_2 f_{\star} \sigma_m}{\sigma_{\star}^2}\sinh{\left(\frac{3}{2} q_2 \frac{\sigma_m}{\sigma_{\star}}\right)} \\
\frac{\partial S}{\partial {\underline{\sigma}}} &= 3 \frac{\underline{s}}{\sigma_{\star}^2} + \frac{q_1 q_2 f_{\star}}{\sigma_{\star}}\sinh{\left(\frac{3}{2} q_2 \frac{\sigma_m}{\sigma_{\star}}\right)} \underline{1} \\ 
\frac{\partial S}{\partial f} &= 2 q_1 \delta \cosh{\left(\frac{3}{2} q_2 \frac{\sigma_m}{\sigma_{\star}}\right)} - 2 q_3 \delta f_{\star}\\
\frac{\partial^2 S}{\partial \underline{\sigma}^2} &= \frac{2}{\sigma_{\star}^2} \: \underline{\bf{M}} + \frac{ q_1 \: q_2^2 \: f_{\star}}{2 \sigma_{\star}^2} \cosh{\left(\frac{3}{2} q_2 \frac{\sigma_m}{\sigma_{\star}}\right)} \underline{1} \otimes \underline{1}\\
\frac{\partial^2 S}{\partial \underline{\sigma} \partial \sigma_{\star}} &= - \frac{6 \underline{s}}{\sigma_{\star}^3} - \frac{ q_1 \: q_2 \: f_{\star}}{\sigma_{\star}^2} \sinh{\left(\frac{3}{2} q_2 \frac{\sigma_m}{\sigma_{\star}}\right)} \underline{1}   -  \frac{3 \: q_1 \: q_2^2 \: f_{\star} \: \sigma_m}{2 \: \sigma_{\star}^3} \cosh{\left(\frac{3}{2} q_2 \frac{\sigma_m}{\sigma_{\star}}\right)} \underline{1}\\
\frac{\partial^2 S}{\partial \underline{\sigma} \partial f} &= \frac{q_1 \: q_2 \: \delta}{\sigma_{\star}} \sinh{\left(\frac{3}{2} q_2 \frac{\sigma_m}{\sigma_{\star}}\right)}  \underline{1} \\
\frac{\partial^2 S}{\partial \sigma_{\star} \partial f} &= - \frac{3 \: q_1 \: q_2 \: \delta \: \sigma_m}{\sigma_{\star}^2} \sinh{\left(\frac{3}{2} q_2 \frac{\sigma_m}{\sigma_{\star}}\right)} \\
\end{aligned}
$$

The first and second order derivatives of $\sigma_{\star}$ are:

$$\frac{\partial \sigma_{\star}}{\partial \underline{\sigma}} = -\left( \frac{\partial S}{\partial \sigma_{\star}} \right)^{-1} \frac{\partial S}{\partial {\underline{\sigma}}}$$

$$\frac{\partial \sigma_{\star}}{\partial f} = -\left( \frac{\partial S}{\partial \sigma_{\star}} \right)^{-1} \frac{\partial S}{\partial {f}}$$

$$\frac{\partial^2 \sigma_{\star}}{\partial \underline{\sigma}^2} = - \bigg(\frac{\partial S}{\partial \sigma_{\star}} \bigg)^{-1} \bigg(\frac{\partial^2 S}{\partial \underline{\sigma}^2} \bigg) + \bigg(\frac{\partial S}{\partial \sigma_{\star}} \bigg)^{-2} \bigg(\frac{\partial^2 S}{\partial \underline{\sigma} \partial \sigma_{\star}} \bigg) \bigg(\frac{\partial S}{\partial \underline{\sigma}} \bigg)
$$

$$\frac{\partial^2 \sigma_{\star}}{\partial \underline{\sigma} \partial \Delta f} = - \bigg(\frac{\partial S}{\partial  \sigma_{\star}} \bigg)^{-1} \bigg(\frac{\partial^2 S}{\partial \underline{\sigma} \partial f} \bigg) + \bigg(\frac{\partial S}{\partial  \sigma_{\star}} \bigg)^{-2} \bigg(\frac{\partial^2 S}{\partial \sigma_{\star} \partial f} \bigg) \bigg(\frac{\partial S}{\partial \underline{\sigma}} \bigg) $$

- **UserDefinedGenericGrowth**

$$  S = A\frac{\sigma_1}{\sigma_{\star}} + B \cosh{\left(  \frac{C \sigma_2}{\sigma^{\star}}    \right)} + D = 0$$ 

which defines implicitly $\sigma_{\star}$. The parameters $\{A,B,C,D\}$
are user-defined functions of the porosity. The parameters $\{\sigma_1,\sigma_2\}$ are user-defined functions of the stress tensor.

The parameters of the model are thus:

$$\left\{ \sigma_1, \sigma_2, A,B,C,B,\frac{\partial A}{\partial f},\frac{\partial B}{\partial f},\frac{\partial C}{\partial f},\frac{\partial D}{\partial f}, \frac{\partial \sigma_1}{\partial \underline{\sigma}},\frac{\partial \sigma_2}{\partial \underline{\sigma}},\frac{\partial^2 \sigma_1}{\partial \underline{\sigma}^2},\frac{\partial^2 \sigma_2}{\partial \underline{\sigma}^2} \right\} $$

As $\sigma_{\star}$ is defined implicitly through $S(\underline{\sigma},\sigma_{\star},f) =0$, the first and second order derivatives of the function S are required to compute the first and second order derivatives of $\sigma_{\star}$:

$$
\begin{aligned}
\frac{\partial S}{\partial \sigma_{\star}} =& -2A \frac{\sigma_1^2}{\sigma_{\star}^3} - \frac{BC\sigma_2}{\sigma_{\star}^2}\sinh{\left(C \frac{\sigma_2}{\sigma_{\star}}\right)} \\
\frac{\partial S}{\partial B} =& \cosh{\left(C \frac{\sigma_2}{\sigma_{\star}}\right)} \\
\frac{\partial S}{\partial \sigma_{1}} =& 2A \frac{\sigma_1}{\sigma_{\star}^2}\\
\frac{\partial S}{\partial C} =& \frac{B\sigma_{2}}{\sigma_{\star}}\sinh{\left(C \frac{\sigma_2}{\sigma_{\star}}\right)}\\
\frac{\partial S}{\partial \sigma_{2}} =& \frac{BC}{\sigma_{\star}}\sinh{\left(C \frac{\sigma_2}{\sigma_{\star}}\right)}\\
 \frac{\partial S}{\partial D} =& 1\\
 \frac{\partial S}{\partial A} =& \frac{\sigma_1^2}{\sigma_{\star}^2}\\
 \end{aligned}
 $$

$$
\begin{aligned}
\frac{\partial^2 S}{\partial \sigma_{1}^2} &=  \frac{2A}{\sigma_{\star}^2} \\
\frac{\partial^2 S}{\partial \sigma_{\star} \partial A} &= -2\frac{\sigma_1^2}{\sigma_{\star}^3}\\
\frac{\partial^2 S}{\partial \sigma_{2}^2} &= B\left( \frac{C}{\sigma_{\star}} \right)^2\cosh{\left(C \frac{\sigma_2}{\sigma_{\star}}\right)}\\
\frac{\partial^2 S}{\partial \sigma_{\star} \partial B} &= - \frac{C\sigma_2}{\sigma_{\star}^2}\sinh{\left(C \frac{\sigma_2}{\sigma_{\star}}\right)}\\
\frac{\partial^2 S}{\partial \sigma_{1} \partial A} &= 2 \frac{\sigma_1}{\sigma_{\star}^2}\\
\frac{\partial^2 S}{\partial \sigma_{\star} \partial C} &= - \frac{B\sigma_2}{\sigma_{\star}^2}\sinh{\left(C \frac{\sigma_2}{\sigma_{\star}}\right)} - \frac{BC\sigma_2^2}{\sigma_{\star}^3}\cosh{\left(C \frac{\sigma_2}{\sigma_{\star}}\right)}   \\
\frac{\partial^2 S}{\partial \sigma_{1} \partial B} &= 0\\
\frac{\partial^2 S}{\partial \sigma_{\star} \partial D} &= 0  \\
\frac{\partial^2 S}{\partial \sigma_{1} \partial C} &= 0 \\
\frac{\partial^2 S}{\partial \sigma_{\star} \partial \sigma_1} &= -\frac{4A\sigma_1}{\sigma_{\star}^3}  \\
\frac{\partial^2 S}{\partial \sigma_{1} \partial D} &= 0\\
\frac{\partial^2 S}{\partial \sigma_{\star} \partial \sigma_2} &=  -\frac{BC}{\sigma_{\star}^2}\sinh{\left(C \frac{\sigma_2}{\sigma_{\star}}\right)} -\frac{BC^2 \sigma_2}{\sigma_{\star}^3}\cosh{\left(C \frac{\sigma_2}{\sigma_{\star}}\right)} \\
\frac{\partial^2 S}{\partial \sigma_{2} \partial A} &= 0\\
\frac{\partial^2 S}{\partial \sigma_{2} \partial B} &= \frac{C}{\sigma_{\star}}\sinh{\left(C \frac{\sigma_2}{\sigma_{\star}}\right)}\\
\frac{\partial^2 S}{\partial \sigma_{2} \partial C} &= \frac{B}{\sigma_{\star}}\sinh{\left(C \frac{\sigma_2}{\sigma_{\star}}\right)} + B \sigma_2  \frac{C}{\sigma_{\star}^2}\cosh{\left(C \frac{\sigma_2}{\sigma_{\star}}\right)}\\
\frac{\partial^2 S}{\partial \sigma_{2} \partial D} &= 0\\
\end{aligned}
$$

The first and second order derivatives of $\sigma_{\star}$ are:

\begin{equation}
  \begin{aligned}
      \frac{\partial \sigma_{\star}}{\partial \underline{\sigma}}  =& -\left( \frac{\partial S}{\partial \sigma_{\star}} \right)^{-1} \frac{\partial S}{\partial \underline{\sigma}}  =& -\left( \frac{\partial S}{\partial \sigma_{\star}} \right)^{-1}\left[ \frac{\partial S}{\partial \sigma_1} \frac{\partial \sigma_1}{\partial \underline{\sigma}} + \frac{\partial S}{\partial \sigma_2} \frac{\partial \sigma_2}{\partial \underline{\sigma}} \right] \\
    \frac{\partial \sigma_{\star}}{\partial f} =& -\left( \frac{\partial S}{\partial \sigma_{\star}} \right)^{-1} \frac{\partial S}{\partial f}  =& -\left( \frac{\partial S}{\partial \sigma_{\star}} \right)^{-1}\left[ \frac{\partial S}{\partial A} \frac{\partial A}{\partial f} + \frac{\partial S}{\partial B} \frac{\partial B}{\partial f} +  \frac{\partial S}{\partial C} \frac{\partial C}{\partial f} + \frac{\partial S}{\partial D} \frac{\partial D}{\partial f}\right] \\
  \end{aligned}
\end{equation}

\begin{equation}
  \begin{aligned}
    \frac{\partial^2 S}{\partial \sigma_1 \partial f } =& \frac{\partial}{\partial \sigma_1}\left(\frac{\partial S}{\partial A}\frac{\partial A}{\partial f} + \frac{\partial S}{\partial B}\frac{\partial B}{\partial f} + \frac{\partial S}{\partial C}\frac{\partial C}{\partial f} + \frac{\partial S}{\partial D}\frac{\partial D}{\partial f}    \right) \\
   =&  \frac{\partial^2 S}{\partial A \partial \sigma_1}\frac{\partial A}{\partial f} + \frac{\partial^2 S}{\partial B \partial \sigma_1}\frac{\partial B}{\partial f} + \frac{\partial^2 S}{\partial C \partial \sigma_1}\frac{\partial C}{\partial f} + \frac{\partial^2 S}{\partial D \partial \sigma_1}\frac{\partial D}{\partial f} \\ 
    \frac{\partial^2 S}{\partial \sigma_2 \partial f } =& \frac{\partial}{\partial \sigma_2}\left(\frac{\partial S}{\partial A}\frac{\partial A}{\partial f} + \frac{\partial S}{\partial B}\frac{\partial B}{\partial f} + \frac{\partial S}{\partial C}\frac{\partial C}{\partial f} + \frac{\partial S}{\partial D}\frac{\partial D}{\partial f}    \right) \\
   =&  \frac{\partial^2 S}{\partial A \partial \sigma_2}\frac{\partial A}{\partial f} + \frac{\partial^2 S}{\partial B \partial \sigma_2}\frac{\partial B}{\partial f} + \frac{\partial^2 S}{\partial C \partial \sigma_2}\frac{\partial C}{\partial f} + \frac{\partial^2 S}{\partial D \partial \sigma_2}\frac{\partial D}{\partial f} \\    
    \frac{\partial^2 S}{\partial \sigma_{\star} \partial f } =& \frac{\partial}{\partial \sigma_\star}\left(\frac{\partial S}{\partial A}\frac{\partial A}{\partial f} + \frac{\partial S}{\partial B}\frac{\partial B}{\partial f} + \frac{\partial S}{\partial C}\frac{\partial C}{\partial f} + \frac{\partial S}{\partial D}\frac{\partial D}{\partial f}    \right) \\
   =&  \frac{\partial^2 S}{\partial A \partial \sigma_{\star}}\frac{\partial A}{\partial f} + \frac{\partial^2 S}{\partial B \partial \sigma_{\star}}\frac{\partial B}{\partial f} + \frac{\partial^2 S}{\partial C \partial \sigma_{\star}}\frac{\partial C}{\partial f} + \frac{\partial^2 S}{\partial D \partial \sigma_{\star}}\frac{\partial D}{\partial f} \\
%   \frac{\partial^2 S}{\partial \underline{\sigma} \partial f } =& \frac{\partial}{\partial f}\left( \frac{\partial S}{\partial \sigma_1}\frac{\partial \sigma_1}{\partial \underline{\sigma}} +\frac{\partial S}{\partial \sigma_2}\frac{\partial \sigma_2}{\partial \underline{\sigma}}     \right) = \frac{\partial^2 S}{\partial \sigma_1 \partial f}\frac{\partial \sigma_1}{\partial \underline{\sigma}} +\frac{\partial^2 S}{\partial \sigma_2 \partial f}\frac{\partial \sigma_2}{\partial \underline{\sigma}} \\
%   =& \frac{\partial \sigma_1}{\partial \underline{\sigma}}\left( \frac{\partial^2 S}{\partial A \partial \sigma_{1}}\frac{\partial A}{\partial f} + \frac{\partial^2 S}{\partial B \partial \sigma_{1}}\frac{\partial B}{\partial f} + \frac{\partial^2 S}{\partial C \partial \sigma_{1}}\frac{\partial C}{\partial f} + \frac{\partial^2 S}{\partial D \partial \sigma_{1}}\frac{\partial D}{\partial f}   \right) \\
%    +& \frac{\partial \sigma_2}{\partial \underline{\sigma}}\left( \frac{\partial^2 S}{\partial A \partial \sigma_{2}}\frac{\partial A}{\partial f} + \frac{\partial^2 S}{\partial B \partial \sigma_{2}}\frac{\partial B}{\partial f} + \frac{\partial^2 S}{\partial C \partial \sigma_{2}}\frac{\partial C}{\partial f} + \frac{\partial^2 S}{\partial D \partial \sigma_{2}}\frac{\partial D}{\partial f}   \right)\\
        \frac{\partial^2 S}{\partial \underline{\sigma} \partial \sigma_{\star} } =& \frac{\partial}{\partial \sigma_{\star}}\left( \frac{\partial S}{\partial \sigma_1}\frac{\partial \sigma_1}{\partial \underline{\sigma}} +\frac{\partial S}{\partial \sigma_2}\frac{\partial \sigma_2}{\partial \underline{\sigma}}     \right)  \\
     =& \frac{\partial^2 S}{\partial \sigma_1 \partial \sigma_{\star}}\frac{\partial \sigma_1}{\partial \underline{\sigma}} +\frac{\partial^2 S}{\partial \sigma_2 \partial \sigma_{\star}}\frac{\partial \sigma_2}{\partial \underline{\sigma}}   \\   
   \end{aligned}
\end{equation}   


\begin{equation}
  \begin{aligned}
    \frac{\partial^2 \sigma_{\star}}{\partial \underline{\sigma} \partial f} =& -\left( \frac{\partial S}{\partial \sigma_{\star}} \right)^{-1}\left[ \frac{\partial^2 S}{\partial \sigma_1 \partial f} \frac{\partial \sigma_1}{\partial \underline{\sigma}} + \frac{\partial^2 S}{\partial \sigma_2 \partial f} \frac{\partial \sigma_2}{\partial \underline{\sigma}} \right] \\
    +& \frac{\partial^2 S}{\partial \sigma_{\star} \partial f}\left( \frac{\partial S}{\partial \sigma_{\star}} \right)^{-2}\left[ \frac{\partial S}{\partial \sigma_1} \frac{\partial \sigma_1}{\partial \underline{\sigma}} + \frac{\partial S}{\partial \sigma_2} \frac{\partial \sigma_2}{\partial \underline{\sigma}} \right] \\
    \frac{\partial^2 \sigma_{\star}}{\partial \underline{\sigma}^2} =& -\left( \frac{\partial S}{\partial \sigma_{\star}} \right)^{-1}\left[ \frac{\partial S}{\partial \sigma_1 } \frac{\partial^2 \sigma_1}{\partial \underline{\sigma}^2} + \frac{\partial S}{\partial \sigma_2} \frac{\partial^2 \sigma_2}{\partial \underline{\sigma}^2} +  \frac{\partial^2 S}{\partial \sigma_{1}^2} \left( \frac{\partial \sigma_1}{\partial \underline{\sigma}}  \right)^2 +  \frac{\partial^2 S}{\partial \sigma_{2}^2} \left( \frac{\partial \sigma_2}{\partial \underline{\sigma}}  \right)^2       \right] \\
   +&  \left( \frac{\partial^2 S}{\partial \sigma_{\star} \partial \sigma_1} \frac{\partial \sigma_1}{\partial \underline{\sigma}} + \frac{\partial^2 S}{\partial \sigma_{\star} \partial \sigma_2} \frac{\partial \sigma_2}{\partial \underline{\sigma}}    \right)\left( \frac{\partial S}{\partial \sigma_{\star}} \right)^{-2} \left[ \frac{\partial S}{\partial \sigma_1 } \frac{\partial \sigma_1}{\partial \underline{\sigma}} + \frac{\partial S}{\partial \sigma_2} \frac{\partial \sigma_2}{\partial \underline{\sigma}} \right]
    \end{aligned}
\end{equation}

> **Note** Many models developped for porous materials and accounting for anisotropy and void shape effects can be recasted into such generic form of the stress criterion, such as [@benzergabesson2001], [@madou2012a], [@morin2015], [@paux2018]

- **UserDefinedGenericNeckingCoalescence**

$$ \sigma_{\star} = A \sigma_I$$

where $\sigma_I$ is the maximal principal stress. The parameter A
is a user-defined function of the porosity.

The parameters of the model are thus:

$$\left\{A, \frac{\partial A}{\partial f}     \right\}$$

The first and second order derivatives of $\sigma_{\star}$ are:

$$
\begin{aligned}
\frac{\partial \sigma_{\star}}{\partial \underline{\sigma}} &= A e_I \otimes e_I\\
\frac{\partial \sigma_{\star}}{\partial f} &= \frac{\partial A}{\partial f} \sigma_I\\
\frac{\partial^2 \sigma_{\star}}{\partial \underline{\sigma}^2} &= \\
\frac{\partial^2 \sigma_{\star}}{\partial \underline{\sigma} \partial f} &= \frac{\partial A}{\partial f}e_I \otimes e_I \\
\end{aligned}
$$

where $e_I$ is the eigenvector associated with $\sigma_I$.

## Nucleation terms

Different nucleation terms are available and are described below. Multiple nucleation terms can be used simultaneously.

- **Chu-Needleman strain based** [@chuneedleman1980]

$$\dot{f}_{\mathrm{nuc}} = \frac{f_N}{s_N \sqrt{2\pi}} \exp{\left( -\frac{1}{2} \left(\frac{p - \epsilon_N}{s_N} \right)^2  \right)     }$$

where $\{f_N,s_N,\epsilon_N\}$ are material parameters, and $p$ is thematrix  equivalent plastic strain.

$$
\begin{aligned}
\frac{\partial \dot{f}_{\mathrm{nuc}}}{\partial \underline{\sigma}} &= \underline{0} \\
\frac{\partial \dot{f}_{\mathrm{nuc}}}{\partial p} &=  -\frac{f_N}{s_N^2 \sqrt{2\pi}} \left(\frac{p - \epsilon_N}{s_N} \right) \exp{\left( -\frac{1}{2} \left(\frac{p - \epsilon_N}{s_N} \right)^2  \right)     }  \\
\frac{\partial \dot{f}_{\mathrm{nuc}}}{\partial f} &= 0 \\
\end{aligned}
$$

- **Chu-Needleman stress based** [@chuneedleman1980]

$$\dot{f}_{\mathrm{nuc}} = \frac{f_N}{s_N \sqrt{2\pi}} \exp{\left( -\frac{1}{2} \left(\frac{\sigma_I - \sigma_N}{s_N} \right)^2  \right)     }$$

where $\{f_N,s_N,\sigma_N\}$ are material parameters, and $\sigma_I$ is the maximal positive principal stress.

$$\frac{\partial \dot{f}_{\mathrm{nuc}}}{\partial \underline{\sigma}} = -\frac{f_N}{s_N^2 \sqrt{2\pi}} \left(\frac{\sigma_I - \sigma_N}{s_N} \right) \exp{\left( -\frac{1}{2} \left(\frac{\sigma_I - \sigma_N}{s_N} \right)^2  \right)     } e_I \otimes e_I $$

$$\frac{\partial \dot{f}_{\mathrm{nuc}}}{\partial p} = 0  $$

$$\frac{\partial \dot{f}_{\mathrm{nuc}}}{\partial f} = 0 $$


- **Power-Law strain based**

$$\dot{f}_{\mathrm{nuc}} = f_N \left<\frac{p}{\epsilon_N} - 1 \right>^m  \ \ \ \ \ \mathrm{if}\ \ p \leq p_{max} \ \ \mathrm{and}\ \ f_{\mathrm{nuc}} \leq f_{\mathrm{nuc}}^{max} $$

where $\{f_N,m,\epsilon_N,p_{max},f_{\mathrm{nuc}}^{max} \}$ are material parameters, and $p$ is the matrix  equivalent plastic strain.

$$
\begin{aligned}
\frac{\partial \dot{f}_{\mathrm{nuc}}}{\partial \underline{\sigma}} &= \underline{0} \\
\frac{\partial \dot{f}_{\mathrm{nuc}}}{\partial p} &= \frac{m f_N}{\epsilon_N} \left<\frac{p}{\epsilon_N} - 1 \right>^{m-1} \\
\frac{\partial \dot{f}_{\mathrm{nuc}}}{\partial f} &= 0 \\
\end{aligned}
$$

- **Power-Law stress based**

$$\dot{f}_{\mathrm{nuc}} = f_N \left<\frac{\sigma_I}{\sigma_N} - 1 \right>^m   \ \ \ \ \ \mathrm{if}\ \ \sigma_I \leq \sigma_I^{max} \ \ \mathrm{and}\ \ f_{\mathrm{nuc}} \leq f_{\mathrm{nuc}}^{max} $$

where $\{f_N,m,\sigma_N,\sigma_I^{max},f_{\mathrm{nuc}}^{max}\}$ are material parameters, and $\sigma_I$ is the maximal positive principal stress.

$$\frac{\partial \dot{f}_{\mathrm{nuc}}}{\partial \underline{\sigma}} = \frac{m f_N}{\sigma_N} \left<\frac{\sigma_I}{\sigma_N} - 1 \right>^{m-1} e_I \otimes e_I $$

$$\frac{\partial \dot{f}_{\mathrm{nuc}}}{\partial p} = 0 $$

$$\frac{\partial \dot{f}_{\mathrm{nuc}}}{\partial f} = 0 $$


\def\doubleunderline#1{\underline{\underline{#1}}}

## Improving the robustness of the numerical integration

Newton-Raphson algorithm may fail finding the solution of the non-linear system of equations, especially when the time step leads to strong increase of the porosity. In order to improve the robustness of the numerical integration, two strategies are used:

- In case of non convergence, the system of equations is solved first assuming a fixed porosity, and upon convergence a second time allowing the porosity to vary.

- If the previous strategy does not lead to convergence, the system of equations is solved first assuming a fixed porosity, and the equation related to porosity is integrated explicitly.

## Material failure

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

