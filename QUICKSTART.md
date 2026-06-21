# Twofish CLI — быстрый старт

## Сборка

```bash
make
```

Без `make`:

```bash
gcc -O2 -Wall -Wextra -c twofish.c -o twofish.o
gcc -O2 -Wall -Wextra -c twofish_cli.c -o twofish_cli.o
gcc -O2 -Wall -Wextra -o twofish.exe twofish.o twofish_cli.o
```

## Зашифровать файл

```bash
twofish enc -k 00112233445566778899aabbccddeeff -iv 0102030405060708090a0b0c0d0e0f10 -i input.bin -o input.bin.enc
```

## Расшифровать файл

Используйте **тот же** ключ и IV:

```bash
twofish dec -k 00112233445566778899aabbccddeeff -iv 0102030405060708090a0b0c0d0e0f10 -i input.bin.enc -o input.dec.bin
```

## Запустить тест

```bat
test.bat
```

## Справка

```bash
twofish enc
twofish dec
```

Подробности: [README.md](README.md). English: [QUICKSTART_en.md](QUICKSTART_en.md).
