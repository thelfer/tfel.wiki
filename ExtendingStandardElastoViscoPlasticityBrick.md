# Extending the `StandardElastoViscoPlasticity` brick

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

- Rename those file to explicitly indicate the name of the stress
  criterion.
- Replace the following strings by the appropriate values as described
  below:
  - `__Author__`
  - `__Date__`
  - `__StressCriterionName__`
  - `__STRESS_CRITERION_NAME__`
- Implement the three previous functions
- Test your implementation in `MFront` and `MTest` (or your favorite
  solver).

#### Example of the Green criterion

@green_plasticity_1972

##### Working directory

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

#### Modifying the template files

In all those files, we now replace 

- `__Author__` by `Thomas Helfer, Jérémy Hure`
- `__Date__` by `24/03/2019`
- `__StressCriterionName__` by `Green1972`
- `__STRESS_CRITERION_NAME__` by `GREEN_1972`

You may use your favourite text-editor to do this or use the following
command:

~~~~{.bash}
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

~~~~{.bash}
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

### Extending the `TFELMFront` library

# References