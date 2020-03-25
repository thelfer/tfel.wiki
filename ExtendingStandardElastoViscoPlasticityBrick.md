# Extending the `StandardElastoViscoPlasticity` brick

\newcommand{\bts}[1]{{\left.#1\right|_{t}}}
\newcommand{\mts}[1]{{\left.#1\right|_{t+\theta\,\Delta\,t}}}
\newcommand{\ets}[1]{{\left.#1\right|_{t+\Delta\,t}}}
\newcommand{\trace}[1]{{\mathrm{tr}\paren{#1}}}
\newcommand{\tenseur}[1]{\underline{#1}}
\newcommand{\tenseurq}[1]{\underline{\underline{\mathbf{#1}}}}
\newcommand{\tns}[1]{{\underset{\tilde{}}{\mathbf{#1}}}}
\newcommand{\transpose}[1]{{#1^{\mathop{T}}}}

\newcommand{\tepsilonto}{\tenseur{\varepsilon}^{\mathrm{to}}}
\newcommand{\tepsilonel}{\tenseur{\varepsilon}^{\mathrm{el}}}
\newcommand{\tepsilonp}{\tenseur{\varepsilon}^{\mathrm{p}}}
\newcommand{\tdepsilonp}{\tenseur{\dot{\varepsilon}}^{\mathrm{p}}}
\newcommand{\tsigma}{\underline{\sigma}}
\newcommand{\sigmaeq}{\sigma_{\mathrm{eq}}}
\newcommand{\trace}[1]{{\mathrm{tr}\paren{#1}}}
\newcommand{\Frac}[2]{{{\displaystyle \frac{\displaystyle #1}{\displaystyle #2}}}}
\newcommand{\deriv}[2]{{\displaystyle \frac{\displaystyle \partial #1}{\displaystyle \partial #2}}}
\newcommand{\sderiv}[2]{{\displaystyle \frac{\displaystyle \partial^{2} #1}{\displaystyle \partial #2^{2}}}}
\newcommand{\dtot}{{{\mathrm{d}}}}
\newcommand{\paren}[1]{{\left(#1\right)}}

## Adding a stress criterion

Introducing a new stress criterion in the
`StandardElastoViscoPlasticity` brick has two main steps:

- Extending the `TFEL/Material` library.
- Extending the `TFELMFront` library.

### Extending the `TFEL/Material` library

#### Template files

We recommend that you use the following template files:

- [`StressCriterionTemplate.hxx`](cxx/StressCriterionTemplate.hxx)
- [`StressCriterionTemplate.ixx`](cxx/StressCriterionTemplate.ixx)
- [`StressCriterionTest.mfront`](mfront/StressCriterionTest.mfront)
- [`StressCriterionTest_NumericalJacobian.mfront`](mfront/StressCriterionTest_NumericalJacobian.mfront)

The first file declares:

- A set of aliases
- A data structure holding the structure associated with the criterion.
- Three functions which allows the computation of:
  - The value of the stress criterion for the given stress state.
  - The value of the stress criterion and its first derivative for the
    given stress state.
  - The value of the stress criterion and its first and second
    derivatives for the given stress state.

The second file give a skeleton required to implement those three
functions.

Implementing a new stress criterion boils down to the following steps:

1. Rename those file to explicitly indicate the name of the stress
  criterion.
2. Replace the following strings by the appropriate values as described
  below:
  - `__Author__`
  - `__Date__`
  - `__StressCriterionName__`
  - `__STRESS_CRITERION_NAME__`
3. Implement the three previous functions
4. Test your implementation in `MFront` and `MTest` (or your favorite
   solver).

#### Creating a proper working directory for the example of the Green criterion

In this paragraph, we detail Steps 1 and 2. for the case of the Green
criterion (see @green_plasticity_1972) which will be used as an
illustrative example throughout this document. We describe all those
steps in details and finally gives a shell script that automates the
whole process for `LiNuX` users. When providing command line examples,
we assume that the shell is `bash`.

The `MFront` template files must be copied in the working directory.

The header files `StressCriterionTemplate.hxx` and
`StressCriterionTemplate.ixx` are placed in a subdirectory called
`headers/TFEL/Material`.

The working directory is thus organized as follows:

![](img/ExtendingStandardElastoViscoPlasticityBrick-tree-1.png)

The previous files must be renamed as follows:

![](img/ExtendingStandardElastoViscoPlasticityBrick-tree-2.png)

This can be done by taping the following commands in the terminal (under
`LiNuX` or `Mac Os`):

~~~~{.bash}
$ mv StressCriterionTest.mfront Green1972PerfectPlasticity.mfront
$ mv StressCriterionTest_NumericalJacobian.mfront Green1972PerfectPlasticity_NumericalJacobian.mfront
$ mv headers/TFEL/Material/StressCriterionTemplate.hxx headers/TFEL/Material/Green1972StressCriterion.hxx
$ mv headers/TFEL/Material/StressCriterionTemplate.ixx headers/TFEL/Material/Green1972StressCriterion.ixx
~~~~

In all those files, we now replace 

- `__Author__` by `Thomas Helfer, Jérémy Hure`
- `__Date__` by `24/03/2019`
- `__StressCriterionName__` by `Green1972`
- `__STRESS_CRITERION_NAME__` by `GREEN_1972`

You may use your favourite text-editor to do this or use the following
command (for `LiNuX` users) :

~~~~{.sh}
for f in $(find . -type f);                          \
do sed -i                                            \
  -e 's|__Author__|Thomas Helfer, Jérémy Hure|g;'    \
  -e 's|__Date__|24/03/2020|g;'                      \
  -e 's|__StressCriterionName__|Green1972|g;'        \
  -e 's|__STRESS_CRITERION_NAME__|GREEN_1972|g' $f ; \
done
~~~~

All those steps are summarized in the following script, which can be
downloaded [here](scripts/generate.sh):

~~~~{.sh}
URL_BASE=https://raw.githubusercontent.com/wiki/thelfer/tfel/
AUTHOR="Thomas Helfer, Jérémy Hure"
DATE="24/03/2020"
CRITERION=Green1972
UPPERCASE_CRITERION=GREEN_1972

rm -fr headers src include *.mfront
mkdir -p headers/TFEL/Material/
wget $URL_BASE/cxx/StressCriterionTemplate.hxx -P headers/TFEL/Material/
wget $URL_BASE/cxx/StressCriterionTemplate.ixx -P headers/TFEL/Material/
wget $URL_BASE/mfront/StressCriterionTest.mfront
wget $URL_BASE/mfront/StressCriterionTest_NumericalJacobian.mfront

mv StressCriterionTest.mfront ${CRITERION}PerfectPlasticity.mfront
mv StressCriterionTest_NumericalJacobian.mfront ${CRITERION}PerfectPlasticity_NumericalJacobian.mfront
mv headers/TFEL/Material/StressCriterionTemplate.hxx headers/TFEL/Material/${CRITERION}StressCriterion.hxx
mv headers/TFEL/Material/StressCriterionTemplate.ixx headers/TFEL/Material/${CRITERION}StressCriterion.ixx

# replace template values
for f in $(find . -type f);                          \
do sed -i                                            \
  -e "s|__Author__|$AUTHOR|g;"    \
  -e "s|__Date__|$DATE|g;"                      \
  -e "s|__StressCriterionName__|$CRITERION|g;"        \
  -e "s|__STRESS_CRITERION_NAME__|$UPPERCASE_CRITERION|g" $f ; \
done
~~~~

In conclusion, a recommended for starting the development of the a new
stress criterion is to download the previous script, modify
appropriately the first lines to match your need and run it.

> **Note**
>
> At this stage, you shall already be able to verify that the provided
> `MFront` implementations works as follows:
>
> ~~~~{.sh}
> mfront -I $(pwd)/headers --obuild --interface=generic Green1972PerfectPlasticity.mfront
> ~~~~
>
> Note the `-I $(pwd)/headers` flags which allows `MFront` to find the
> header files implementing the stress criterion (In `bash`, `$(pwd)`
> return the current directory).

#### Implementing the Green 1972 stress criterion

In this paragraph, we detail all the steps required to implement the
Green 1972 stress criterion (see @green_plasticity_1972 for the original
paper, @fritzen_computational_2013 for the paper that we follow for this
work).

The green stress criterion is defined by:

\[
\sigmaeq=\sqrt{\Frac{3}{2}\,C\,\tenseur{s}\,\colon\,\tenseur{s}+F\,\trace{\tsigma}^{2}}
\]

The implementation of a perfect plasticity in pure `MFront` is detailed
in an entry of the `MFront` gallery:

<http://tfel.sourceforge.net/greenplasticity.html>

In a new directory, we just follow the steps given by the previous paragraph:

~~~~{.sh}
wget https://raw.githubusercontent.com/wiki/thelfer/tfel/scripts/generate.sh
chmod +x generate.sh
./generate.sh
~~~~

##### Modifying the `Green1972StressCriterionParameters` data structure



##### Implementing the `computeGreen1972Stress` function

##### Implementing the `computeGreen1972StressNormal` function

##### Implementing the `computeGreen1972StressSecondDerivative` function

### Extending the `TFELMFront` library

# References