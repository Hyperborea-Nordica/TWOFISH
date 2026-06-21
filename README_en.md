## Twofish CLI (Windows, GCC)

A minimal Windows command-line utility that wraps the reference Twofish implementation (from Bruce Schneier's Applied Cryptography materials / Dr. Brian Gladman implementation) to encrypt and decrypt files using CBC mode with PKCS#7 padding.

### Prerequisites
- GCC on Windows (MinGW or similar) available in PATH
- `make` available in PATH (MinGW/MSYS/WSL Git make). Alternatively compile with a one-liner shown below.

### Build
```bash
make
```
This produces `twofish.exe` in the project directory.

If you don't have `make`, use:
```bash
gcc -O2 -Wall -Wextra -c twofish.c -o twofish.o
gcc -O2 -Wall -Wextra -c twofish_cli.c -o twofish_cli.o
gcc -O2 -Wall -Wextra -o twofish.exe twofish.o twofish_cli.o
```

### Usage
```bash
# Encrypt
twofish enc -k <hexkey> [-iv <hexiv>] -i <input> -o <output>

# Decrypt
twofish dec -k <hexkey> [-iv <hexiv>] -i <input> -o <output>
```

- **hexkey**: 32/48/64 hex chars for 128/192/256-bit keys
- **hexiv**: 32 hex chars (16 bytes). If omitted, an all-zero IV is used (NOT secure; for testing only).
- Mode: CBC with PKCS#7 padding. Block size is 16 bytes (Twofish).

#### Examples
```bash
# 128-bit key, zero IV (testing only)
twofish enc -k 000102030405060708090a0b0c0d0e0f -i input.bin -o input.bin.enc

twofish dec -k 000102030405060708090a0b0c0d0e0f -i input.bin.enc -o input.dec.bin
```

Provide an IV for better security:
```bash
twofish enc -k 00112233445566778899aabbccddeeff -iv 0102030405060708090a0b0c0d0e0f10 -i input.bin -o input.bin.enc
```
Keep the same IV for decryption:
```bash
twofish dec -k 00112233445566778899aabbccddeeff -iv 0102030405060708090a0b0c0d0e0f10 -i input.bin.enc -o input.dec.bin
```

### Testing
A basic test script builds, encrypts, decrypts, and verifies output matches input.
```bat
test.bat
```
It uses:
- Key: `000102030405060708090a0b0c0d0e0f`
- IV: `00000000000000000000000000000000`

### Notes and Limitations
- This is a thin CLI over the reference Twofish implementation in `twofish.c`/`std_defs.h`.
- Only CBC with PKCS#7 is implemented. No streaming/AEAD modes.
- IV default is all zeros when `-iv` is omitted; this is insecure for real use. Always pass a random IV.
- No key derivation from passphrase is provided; keys are supplied as raw hex.

### Files
- `twofish.c`, `std_defs.h`: Twofish cipher implementation (Dr. B. R. Gladman, 1999)
- `twofish_cli.c`: File encryption/decryption CLI wrapper (this project)
- `Makefile`: Windows-friendly makefile for MinGW GCC
- `test.bat`: Simple build and roundtrip test

### Documentation (Russian)

- [README.md](README.md) — full description in Russian
- [QUICKSTART.md](QUICKSTART.md) — quick start in Russian

### License
Twofish implementation copyright Dr Brian Gladman per header in `twofish.c`. This CLI wrapper is provided as-is, public domain/CC0.

