#!/bin/bash

touch $1/empty.txt
echo -e "ant\nbee" > $1/wrong.txt
./scripts/generate-map.perl 0 0 > $1/0x0.txt
./scripts/generate-map.perl 1 1 > $1/1x1.txt
./scripts/generate-map.perl 10 10 > $1/10x10.txt
./scripts/generate-map.perl 100 100 > $1/100x100.txt
./scripts/generate-map.perl 100 100 > $1/500x500.txt
./scripts/generate-map.perl 500 500 > $1/500x500.txt
./scripts/generate-map.perl 1000 1000 > $1/1000x1000.txt
