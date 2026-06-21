@echo off
setlocal

rem Build with GCC directly (avoids non-GNU make on Windows)
gcc -O2 -Wall -Wextra -c twofish.c -o twofish.o
if errorlevel 1 (
  echo Compile failed (twofish.c)
  exit /b 1
)
gcc -O2 -Wall -Wextra -c twofish_cli.c -o twofish_cli.o
if errorlevel 1 (
  echo Compile failed (twofish_cli.c)
  exit /b 1
)
gcc -O2 -Wall -Wextra -o twofish.exe twofish.o twofish_cli.o
if errorlevel 1 (
  echo Link failed
  exit /b 1
)

echo Test content> sample.txt

set KEY=000102030405060708090a0b0c0d0e0f
set IV=00000000000000000000000000000000

twofish enc -k %KEY% -iv %IV% -i sample.txt -o sample.txt.enc
if errorlevel 1 (
  echo Encrypt failed.
  exit /b 1
)

twofish dec -k %KEY% -iv %IV% -i sample.txt.enc -o sample.dec.txt
if errorlevel 1 (
  echo Decrypt failed.
  exit /b 1
)

fc /b sample.txt sample.dec.txt > NUL
if errorlevel 1 (
  echo Mismatch after decrypt.
  exit /b 1
)

echo OK
exit /b 0

