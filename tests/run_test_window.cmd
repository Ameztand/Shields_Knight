@echo off
start "" powershell.exe -NoExit -Command "chcp 936 | Out-Null; & 'D:\codeProject\CHomework\Shields_Knight\build\mingw\tests\sk_test.exe'"