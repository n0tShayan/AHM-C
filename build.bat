@echo off
REM Builds the AHM-C compiler on Windows.
REM Needs gcc (MinGW). If win_flex and win_bison are on the PATH the lexer and
REM parser are generated again, otherwise the already generated files in src are used.

cd /d "%~dp0src"

where win_bison >nul 2>nul
if %errorlevel%==0 (
    echo Running bison and flex...
    win_bison -d parser.y || goto :fail
    win_flex lexer.l || goto :fail
) else (
    echo win_flex / win_bison not found, using the generated parser.tab.c and lex.yy.c
)

echo Compiling...
gcc -std=c99 -Wall -o ..\ahmc.exe main.c ast.c symtab.c semantic.c ir.c optimizer.c codegen.c parser.tab.c lex.yy.c || goto :fail
echo Done: ahmc.exe
cd ..
exit /b 0

:fail
echo Build failed
cd ..
exit /b 1
