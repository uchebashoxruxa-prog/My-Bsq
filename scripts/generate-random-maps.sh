#!/bin/bash

height=$((SRANDOM % 2**4))
width=$((SRANDOM % 2**4))
./scripts/generate-map.perl $height $width > $1/r_16x16.txt
height=$((SRANDOM % 2**5))
width=$((SRANDOM % 2**5))
./scripts/generate-map.perl $height $width > $1/r_32x32.txt
height=$((SRANDOM % 2**7))
width=$((SRANDOM % 2**7))
./scripts/generate-map.perl $height $width > $1/r_128x128.txt
height=$((SRANDOM % 2**9))
width=$((SRANDOM % 2**9))
./scripts/generate-map.perl $height $width > $1/r_512x512.txt
height=$((SRANDOM % 2**10))
width=$((SRANDOM % 2**10))
./scripts/generate-map.perl $height $width > $1/r_1024x1024.txt
