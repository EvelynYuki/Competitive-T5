@echo off
cd ..
git submodule update --init --recursive --progress --depth 1
cd source
premake5 %* vs2022