#! /usr/bin/env bash

#URL_BASE=http://tfel.sourceforge.net
AUTHOR="Thomas Helfer, Jérémy Hure, Mohamed Shokeir"
DATE="24/03/2020"
CRITERION=GursonTvergaardNeedleman1982
UPPERCASE_CRITERION=GURSONTVERGAARDNEEDLEMAN_1982

# replace template values
for f in $(find . -type f);                          \
do sed -i                                            \
  -e "s|Thomas Helfer, Jérémy Hure, Mohamed Shokeir|$AUTHOR|g;"    \
  -e "s|24/03/2020|$DATE|g;"                      \
  -e "s|GursonTvergaardNeedleman1982|$CRITERION|g;"        \
  -e "s|GURSONTVERGAARDNEEDLEMAN_1982|$UPPERCASE_CRITERION|g" $f ; \
done
