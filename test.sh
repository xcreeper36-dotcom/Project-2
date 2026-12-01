#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p build
javac -encoding UTF-8 -d build src/*.java tests/*.java
java -cp build ConfigTest
java -cp build GraphTest
