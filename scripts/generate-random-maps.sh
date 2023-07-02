#!/bin/bash

height=$((2**4))
width=$((2**4))
./scripts/generate-random-map.perl $height $width > $1/r_16x16.txt
height=$((2**5))
width=$((2**5))
./scripts/generate-map.perl $height $width > $1/r_32x32.txt
height=$((2**7))
width=$((2**7))
./scripts/generate-map.perl $height $width > $1/r_128x128.txt
height=$((2**9))
width=$((2**9))
./scripts/generate-map.perl $height $width > $1/r_512x512.txt
height=$((2**10))
width=$((2**10))
./scripts/generate-map.perl $height $width > $1/r_1024x1024.txt
