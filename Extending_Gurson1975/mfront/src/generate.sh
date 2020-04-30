#! /usr/bin/env bash

#URL_BASE=http://tfel.sourceforge.net
AUTHOR="Thomas Helfer, Jérémy Hure, Mohamed Shokeir"
DATE="24/03/2020"
CRITERION=Gurson1975
UPPERCASE_CRITERION=GURSON_1975

# replace template values
for f in $(find . -type f);                          \
do sed -i                                            \
  -e "s|Thomas Helfer, Jérémy Hure, Mohamed Shokeir|$AUTHOR|g;"    \
  -e "s|24/03/2020|$DATE|g;"                      \
  -e "s|Gurson1975|$CRITERION|g;"        \
  -e "s|GURSON_1975|$UPPERCASE_CRITERION|g" $f ; \
done
