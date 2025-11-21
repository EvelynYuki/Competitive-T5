@echo off
cd ../

setlocal EnableExtensions EnableDelayedExpansion

set /p TAG=Enter tag version (e.g., v1.0): 
git tag %TAG%
git push origin %TAG%

echo Git tag %TAG% pushed successfully.
pause