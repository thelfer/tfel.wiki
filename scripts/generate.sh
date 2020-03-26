#! /usr/bin/env bash

URL_BASE=https://raw.githubusercontent.com/wiki/thelfer/tfel/
AUTHOR="Thomas Helfer, Jérémy Hure"
DATE="24/03/2020"
CRITERION=Green1972
UPPERCASE_CRITERION=GREEN_1972

rm -fr src include tests
mkdir -p include/TFEL/Material/
mkdir -p include/MFront/BehaviourBrick
mkdir -p tests/test1
mkdir -p tests/test2

wget $URL_BASE/cxx/include/TFEL/Material/StressCriterionTemplate.hxx \
     -P include/TFEL/Material/
wget $URL_BASE/cxx/include/TFEL/Material/StressCriterionTemplate.ixx \
     -P include/TFEL/Material/
wget $URL_BASE/mfront/StressCriterionTest.mfront                     \
     -P tests/test1
wget $URL_BASE/mfront/StressCriterionTest_NumericalJacobian.mfront   \
     -P tests/test1

wget $URL_BASE/cxx/include/MFront/BehaviourBrick/StressCriterionTemplate.hxx \
     -P include/MFront/BehaviourBrick/
wget $URL_BASE/cxx/src/StressCriterionTemplate.cxx \
     -P src/

mv tests/test1/StressCriterionTest.mfront             \
   tests/test1/${CRITERION}PerfectPlasticity.mfront
mv tests/test1/StressCriterionTest_NumericalJacobian.mfront      \
   tests/test1/${CRITERION}PerfectPlasticity_NumericalJacobian.mfront
mv include/TFEL/Material/StressCriterionTemplate.hxx \
   include/TFEL/Material/${CRITERION}StressCriterion.hxx
mv include/TFEL/Material/StressCriterionTemplate.ixx \
   include/TFEL/Material/${CRITERION}StressCriterion.ixx
mv include/MFront/BehaviourBrick/StressCriterionTemplate.hxx     \
   include/MFront/BehaviourBrick/${CRITERION}StressCriterion.hxx
mv src/StressCriterionTemplate.cxx     \
   src/${CRITERION}StressCriterion.cxx

# replace template values
for f in $(find . -type f);                          \
do sed -i                                            \
  -e "s|__Author__|$AUTHOR|g;"    \
  -e "s|__Date__|$DATE|g;"                      \
  -e "s|__StressCriterionName__|$CRITERION|g;"        \
  -e "s|__STRESS_CRITERION_NAME__|$UPPERCASE_CRITERION|g" $f ; \
done
