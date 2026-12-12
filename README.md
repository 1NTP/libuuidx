# libuuidx - UUID 생성 라이브러리

## 1. 프로젝트 소개

libuuidx는 UUID(Universally Unique Identifier)를 생성하기 위한 C 기반 Linux 라이브러리입니다.

UUID v4 규격에 따라 식별자를 생성하며, 정적 라이브러리(Static Library), 공유 라이브러리(Shared Library), 런타임 동적 로딩(Runtime Dynamic Loading)을 지원합니다.

## 2. 주요 기능

- UUID v4 생성
- UUID 문자열 반환
- 정적 라이브러리(.a) 지원
- 공유 라이브러리(.so) 지원
- 런타임 동적 로딩 지원 (dlopen, dlsym)

## 3. 개발 환경

- 운영체제: Linux (Ubuntu)
- 프로그래밍 언어: C
- 컴파일러: GCC
- 빌드 도구: GNU Make, GNU ar
- 라이브러리 형식: .a, .so

## 4. 프로젝트 구조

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

## 5. API 설명

### uuidx_generate

```c
#include "uuidx.h"
#include <stdio.h>

int uuidx_generate(char* output, size_t size);
```

UUID v4를 생성하여 문자열 형태로 반환합니다.

**매개변수**
- `output`: 생성된 UUID를 저장할 버퍼
- `size`: 버퍼의 크기 (최소 37바이트)

**반환값**
- 0: 성공
- -1: 실패

**사용 예제**

```c
char uuid[37];

if (uuidx_generate(uuid, sizeof(uuid)) == 0) {
    printf("%s\n", uuid);
}
```

## 6. 빌드 및 테스트

### 필요한 도구

GNU Make, C11을 지원하는 C 컴파일러, GNU ar가 필요합니다. Ubuntu에서는 다음 명령으로 설치할 수 있습니다.

```bash
sudo apt update
sudo apt install build-essential -y
```

### 빌드 및 테스트

```bash
make        # 정적/공유 라이브러리와 테스트 프로그램 빌드
make test   # 테스트 프로그램 빌드 및 실행
make clean  # 빌드 결과물 삭제
```

빌드 결과물은 `build/` 디렉터리에 생성됩니다.

- `build/libuuidx.a`: 정적 라이브러리
- `build/libuuidx.so`: 공유 라이브러리
- `build/test`: 테스트 프로그램
- `build/runtime`: 런타임 동적 로딩 예제 프로그램

### 런타임 동적 로딩

런타임 예제는 `dlopen()`과 `dlsym()`을 사용해 공유 라이브러리를 불러옵니다.

```bash
make
./build/runtime
```

## 7. 실행 결과 예시

```text
Generated UUID: 550e8400-e29b-41d4-a716-446655440000
```

※ 위 UUID는 출력 형식을 보여주기 위한 예시입니다.

## 8. 구현 방식

UUID v4는 난수 기반 UUID 생성 방식입니다.

UUID는 총 128비트(16바이트)로 구성되며, UUID v4와 Variant 규격에 맞게 특정 비트를 설정합니다.

생성된 UUID는 다음 형식의 문자열로 변환됩니다.

```text
xxxxxxxx-xxxx-4xxx-yxxx-xxxxxxxxxxxx
```

## 9. 작성자

- 프로젝트명: libuuidx
- 작성자: JungSeokHyeon
- 과목: 시스템 프로그래밍
- 언어: C
- 플랫폼: Linux (Ubuntu)

## 10. 라이선스

이 프로젝트는 MIT 라이선스를 따릅니다.

저작권 표시와 허가 안내를 포함하는 조건으로, 상업적 이용을 포함해 소프트웨어를 사용, 수정, 배포할 수 있습니다. 자세한 내용은 [LICENSE](LICENSE) 파일을 참고하세요.
