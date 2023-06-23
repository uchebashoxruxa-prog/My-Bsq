#!/bin/bash

height=$((SRANDOM % 2**4))
width=$((SRANDOM % 2**4))
./scripts/generate-map.perl $height $width > $1/r_16x16.txt
#height=$((SRANDOM % 2**7))
#width=$((SRANDOM % 2**7))
#./scripts/generate-map.perl $height $width > $1/r_128x128.txt
