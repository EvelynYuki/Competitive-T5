@echo off
cd ..
git submodule update --init --recursive
cd source
premake5 %* vs2022