#!/bin/bash

rm -rf ./maps/
mkdir -p ./maps/
scripts/generate-maps.sh ./maps/
scripts/generate-random-maps.sh ./maps/
