@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars32.bat" >nul
cl /nologo /O2 /MT /W3 /EHsc /LD dinput8.cpp /link /DEF:dinput8.def /OUT:dinput8.dll
