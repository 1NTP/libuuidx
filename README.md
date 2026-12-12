# libuuidx - UUID Generator Library

## 1. Project Introduction

libuuidx는 UUID(Universally Unique Identifier)를 생성하기 위한 C 기반 Linux 라이브러리입니다.

UUID v4 규격을 기반으로 식별자를 생성하며, 정적 라이브러리(Static Library), 공유 라이브러리(Shared Library), 런타임 동적 로딩(Runtime Dynamic Loading)을 지원합니다.

## 2. Features

- UUID v4 생성
- UUID 문자열 반환
- 정적 라이브러리(.a) 지원
- 공유 라이브러리(.so) 지원
- 런타임 동적 로딩 지원 (dlopen, dlsym)

## 3. Development Environment

- OS: Linux (Ubuntu)
- Language: C
- Compiler: GCC
- Build Tool: GNU ar
- Library Format: .a, .so

## 4. Project Structure

```text
libuuidx/
├── Makefile
├── include/
│   └── uuidx.h
├── src/
│   └── uuidx.c
├── tests/
│   └── test.c
├── examples/
│   └── runtime.c
├── build/
│   ├── libuuidx.a
│   ├── libuuidx.so
│   ├── test
│   └── runtime
└── README.md
```

## 5. API Reference

### uuidx_generate

```c
#include "uuidx.h"
#include <stdio.h>

int uuidx_generate(char* output, size_t size);
```

UUID v4를 생성하여 문자열 형태로 반환합니다.

**Parameters**
- output: 생성된 UUID를 저장할 버퍼
- size: 버퍼의 크기 (최소 37바이트)

**Return**
- 0: 성공
- -1: 실패

**Example**

```c
char uuid[37];

if (uuidx_generate(uuid, sizeof(uuid)) == 0) {
    printf("%s\n", uuid);
}
```

## 6. Build Instructions

### Requirements

GNU Make, a C11-compatible C compiler, and GNU ar are required. On Ubuntu, install them with:

```bash
sudo apt update
sudo apt install build-essential -y
```

### Build and Test

```bash
make        # Build the static/shared libraries and test executable
make test   # Build and run the test
make clean  # Remove generated build files
```

The build outputs are placed in `build/`:

- `build/libuuidx.a`: static library
- `build/libuuidx.so`: shared library
- `build/test`: test executable
- `build/runtime`: runtime dynamic-loading example

### Runtime Dynamic Loading

The runtime example uses `dlopen()` and `dlsym()` to load the shared library:

```bash
make
./build/runtime
```

## 7. Example Output

```text
Generated UUID: 550e8400-e29b-41d4-a716-446655440000
```

※ 위 UUID는 출력 형식을 보여주기 위한 예시입니다.

## 8. Implementation Details

UUID v4는 난수 기반 UUID 생성 방식입니다.

UUID는 총 128비트(16바이트)로 구성되며, UUID v4와 Variant 규격에 맞게 특정 비트를 설정합니다.

생성된 UUID는 다음 형식의 문자열로 변환됩니다.

```text
xxxxxxxx-xxxx-4xxx-yxxx-xxxxxxxxxxxx
```

## 9. Author

- Project Name: libuuidx
- Author: JungSeokHyeon
- Course: System Programming
- Language: C
- Platform: Linux (Ubuntu)

## 10. License

This project is licensed under the MIT License.

You are free to use, modify, distribute, and reuse this software, including for commercial purposes, provided that the original copyright notice and permission notice are included.

See the [LICENSE](LICENSE) file for the full license text.# libuuidx
