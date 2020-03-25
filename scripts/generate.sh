#! /usr/bin/env bash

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
