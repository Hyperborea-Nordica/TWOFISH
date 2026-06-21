# Twofish CLI — Quick Start

## Build

```bash
make
```

Without `make`:

```bash
gcc -O2 -Wall -Wextra -c twofish.c -o twofish.o
gcc -O2 -Wall -Wextra -c twofish_cli.c -o twofish_cli.o
gcc -O2 -Wall -Wextra -o twofish.exe twofish.o twofish_cli.o
```

## Encrypt a file

```bash
twofish enc -k 00112233445566778899aabbccddeeff -iv 0102030405060708090a0b0c0d0e0f10 -i input.bin -o input.bin.enc
```

## Decrypt a file

Use the **same** key and IV:

```bash
twofish dec -k 00112233445566778899aabbccddeeff -iv 0102030405060708090a0b0c0d0e0f10 -i input.bin.enc -o input.dec.bin
```

## Run the test

```bat
test.bat
```

## Help

```bash
twofish enc
twofish dec
```

Full documentation: [README_en.md](README_en.md). Russian: [QUICKSTART.md](QUICKSTART.md).
