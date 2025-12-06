#!/usr/bin/env bash

set -e

INPUT_FILE_NAME="input.txt"
SAMPLE_INPUT_FILE_NAME="sample-input.txt"

if [[ $# -lt 1 ]]; then
    echo USAGE: $0 "<day-number> [-t]"
    exit 1
fi

if [[ $2 == "-t" ]]; then
    INPUT_FILE_NAME=$SAMPLE_INPUT_FILE_NAME;
fi

echo Running: day$1/cargo r --release -- $INPUT_FILE_NAME

cd day$1 && cargo r --release -- $INPUT_FILE_NAME
