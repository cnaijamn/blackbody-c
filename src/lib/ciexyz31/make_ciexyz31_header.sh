#!/bin/sh
################################################################################
# Convert from ciexyz31.csv to ciexyz31.h
#
# CIE 1931 XYZ Color Matching Function (2-deg) (JIS Z 8701)
# need range of wave length: 380.0nm - 780.0nm  d: 5.0nm
#
# http://cvision.ucsd.edu/database/data/cmfs/ciexyz31.csv
# http://cvrl.ioo.ucl.ac.uk/database/data/cmfs/ciexyz31.csv
################################################################################

IN=./ciexyz31.csv
OUT=../ciexyz31.h

cat $IN | tr -d "\015" | awk -F", " '$1 >= 380 && $1 <= 780 { printf("CMF_ENTRY(%s.0e-9, %s, %s, %s)\n", $1, $2, $3, $4); }' > $OUT
