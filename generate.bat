@echo off

:: update the submodules
git submodule update --init --recursive

:: generate the solution
premake5 %* vs2022

:: pause