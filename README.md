## Twofish CLI (Windows, GCC)

Минимальная консольная утилита для Windows, оборачивающая эталонную реализацию Twofish (материалы Bruce Schneier *Applied Cryptography* / реализация Dr. Brian Gladman) для шифрования и расшифровки файлов в режиме CBC с дополнением PKCS#7.

### Требования

- GCC под Windows (MinGW или аналог) в `PATH`
- `make` в `PATH` (MinGW/MSYS/WSL Git make). Либо однострочная сборка ниже.

### Сборка

```bash
make
```

В каталоге проекта появится `twofish.exe`.

Если `make` нет:

```bash
gcc -O2 -Wall -Wextra -c twofish.c -o twofish.o
gcc -O2 -Wall -Wextra -c twofish_cli.c -o twofish_cli.o
gcc -O2 -Wall -Wextra -o twofish.exe twofish.o twofish_cli.o
```

### Использование

```bash
# Шифрование
twofish enc -k <hexkey> [-iv <hexiv>] -i <вход> -o <выход>

# Расшифровка
twofish dec -k <hexkey> [-iv <hexiv>] -i <вход> -o <выход>
```

- **hexkey**: 32/48/64 шестнадцатеричных символа для ключей 128/192/256 бит
- **hexiv**: 32 hex-символа (16 байт). Если не указан, используется нулевой IV (небезопасно; только для тестов).
- Режим: CBC с дополнением PKCS#7. Размер блока — 16 байт (Twofish).

#### Примеры

```bash
# Ключ 128 бит, нулевой IV (только для тестов)
twofish enc -k 000102030405060708090a0b0c0d0e0f -i input.bin -o input.bin.enc

twofish dec -k 000102030405060708090a0b0c0d0e0f -i input.bin.enc -o input.dec.bin
```

Для большей безопасности укажите IV:

```bash
twofish enc -k 00112233445566778899aabbccddeeff -iv 0102030405060708090a0b0c0d0e0f10 -i input.bin -o input.bin.enc
```

При расшифровке используйте тот же IV:

```bash
twofish dec -k 00112233445566778899aabbccddeeff -iv 0102030405060708090a0b0c0d0e0f10 -i input.bin.enc -o input.dec.bin
```

### Тестирование

Скрипт собирает проект, шифрует, расшифровывает и проверяет, что результат совпадает с исходником.

```bat
test.bat
```

Используются:

- Ключ: `000102030405060708090a0b0c0d0e0f`
- IV: `00000000000000000000000000000000`

### Замечания и ограничения

- Тонкая обёртка CLI над эталонной реализацией Twofish в `twofish.c` / `std_defs.h`.
- Реализован только CBC с PKCS#7. Нет потоковых режимов и AEAD.
- Без `-iv` по умолчанию нулевой IV — для реального применения небезопасно. Всегда передавайте случайный IV.
- Нет вывода ключа из парольной фразы; ключ задаётся сырыми hex-данными.

### Файлы

- `twofish.c`, `std_defs.h` — реализация шифра Twofish (Dr. B. R. Gladman, 1999)
- `twofish_cli.c` — CLI для шифрования/расшифровки файлов (этот проект)
- `Makefile` — makefile для MinGW GCC под Windows
- `test.bat` — простая сборка и проверка «туда-обратно»

### Документация на английском

- [README_en.md](README_en.md) — полное описание на английском
- [QUICKSTART_en.md](QUICKSTART_en.md) — краткий старт на английском

### Лицензия

Реализация Twofish — copyright Dr Brian Gladman согласно заголовку в `twofish.c`. Обёртка CLI предоставляется как есть, public domain/CC0.
