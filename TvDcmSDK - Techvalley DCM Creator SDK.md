# TvDcmSDK - Techvalley DCM Creator SDK

**C++17 기반 DICOM 파일 생성 SDK**

> Pavel Zaytsev 검증 기준 준수 | 고객사 C++ 프로그램 통합용

---

## 📋 개요

고객사(Techvalley)의 **C++17 촬영 프로그램**에 통합하여, 촬영 직후 DICOM 파일을 생성하는 SDK입니다.

| 항목 | 내용 |
|------|------|
| 언어 | C++17 |
| 의존성 | DCMTK 3.6.8+, tinyxml2 9.0+ |
| 플랫폼 | Windows / Linux / macOS |
| 라이선스 | Techvalley 프로젝트 |
| 버전 | 1.0.0 |

---

## 🚀 빠른 시작

### 1. 의존성 설치

**Windows (vcpkg)**:
```powershell
vcpkg install dcmtk:x64-windows tinyxml2:x64-windows
```

**Ubuntu**:
```bash
sudo apt install libdcmtk-dev libtinyxml2-dev
```

### 2. 빌드

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

### 3. 사용

```cpp
#include <tvdcm/tvdcm.h>

tvdcm::TvDcmCreator creator;
auto result = creator.createFromFiles("input.xml", "input.raw", "output.dcm");
```

---

## 📁 프로젝트 구조

```
TvDcmSDK/
├── include/tvdcm/tvdcm.h       ← 단일 공개 헤더 (이것만 include)
├── src/                         ← 구현 파일
├── examples/
│   ├── 01_basic_create/         ← XML+RAW → DCM 기본 예제
│   └── 02_memory_create/        ← 메모리 기반 생성 (SDK 통합 방식)
├── docs/SDK_개발_가이드.md       ← 상세 개발 가이드
└── CMakeLists.txt
```

---

## 💡 두 가지 통합 방식

### 방식 A: XML + RAW 파일 방식 (Standalone)

```cpp
creator.createFromFiles("input.xml", "input.raw", "output.dcm");
```

### 방식 B: 메모리 직접 전달 방식 (SDK 통합 - 권장)

```cpp
tvdcm::DicomMetadata metadata;
metadata.set(tvdcm::tags::PATIENT_NAME, barcode);
// ... 태그 설정 ...

creator.createFromMemory(metadata, pixelBuffer, "output.dcm");
```

---

## 📚 문서

- **[SDK 개발 가이드](docs/SDK_개발_가이드.md)** - 빌드 환경, API, 통합 방법 상세
- **[예제 01](examples/01_basic_create/main.cpp)** - 기본 파일 생성
- **[예제 02](examples/02_memory_create/main.cpp)** - 메모리 기반 생성

---

**작성**: MS-ykmin | **버전**: 1.0.0
