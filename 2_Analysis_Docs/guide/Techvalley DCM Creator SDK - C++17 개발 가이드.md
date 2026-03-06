# Techvalley DCM Creator SDK - C++17 개발 가이드

**작성**: MS-ykmin  
**버전**: 1.0.0  
**기준**: Pavel Zaytsev 검증 표준 (180_500_N_8F.xml)

---

## 1. 개요

### 1.1 SDK 목적

고객사(Techvalley)의 C++17 기반 촬영 프로그램에 통합하여, 촬영 직후 DICOM 파일을 생성할 수 있도록 하는 SDK입니다.

### 1.2 핵심 의존성

| 라이브러리 | 버전 | 역할 | 라이선스 |
|-----------|------|------|---------|
| **DCMTK** | 3.6.8+ | DICOM 파일 생성/저장 | BSD-like |
| **tinyxml2** | 9.0+ | XML 파싱 | zlib |
| **C++17 STL** | - | 파일시스템, optional 등 | - |

### 1.3 지원 플랫폼

| 플랫폼 | 컴파일러 | 상태 |
|--------|---------|------|
| Windows 10/11 | MSVC 2019+ | ✅ 지원 |
| Windows 10/11 | MinGW-w64 | ✅ 지원 |
| Ubuntu 20.04+ | GCC 9+ | ✅ 지원 |
| macOS 11+ | Clang 12+ | ✅ 지원 |

---

## 2. 빌드 환경 설정

### 2.1 Windows (Visual Studio + vcpkg)

**Step 1: vcpkg 설치**
```powershell
git clone https://github.com/microsoft/vcpkg.git C:\vcpkg
cd C:\vcpkg
.\bootstrap-vcpkg.bat
.\vcpkg integrate install
```

**Step 2: 의존성 설치**
```powershell
# DCMTK 설치
.\vcpkg install dcmtk:x64-windows

# tinyxml2 설치
.\vcpkg install tinyxml2:x64-windows
```

**Step 3: CMake 빌드**
```powershell
cd TvDcmSDK
mkdir build && cd build

cmake .. ^
  -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake ^
  -DVCPKG_TARGET_TRIPLET=x64-windows ^
  -DCMAKE_BUILD_TYPE=Release

cmake --build . --config Release
```

### 2.2 Ubuntu/Debian

**Step 1: 의존성 설치**
```bash
sudo apt update
sudo apt install -y \
    build-essential \
    cmake \
    libdcmtk-dev \
    libtinyxml2-dev
```

**Step 2: CMake 빌드**
```bash
cd TvDcmSDK
mkdir build && cd build

cmake .. \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_CXX_STANDARD=17

make -j$(nproc)
```

### 2.3 macOS

**Step 1: Homebrew로 의존성 설치**
```bash
brew install dcmtk tinyxml2 cmake
```

**Step 2: CMake 빌드**
```bash
cd TvDcmSDK
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(sysctl -n hw.ncpu)
```

---

## 3. 고객사 프로젝트 통합 방법

### 3.1 CMake 통합 (권장)

고객사 `CMakeLists.txt`에 다음을 추가합니다:

```cmake
cmake_minimum_required(VERSION 3.16)
project(CustomerApp CXX)

set(CMAKE_CXX_STANDARD 17)

# TvDcmSDK 찾기
find_package(TvDcmSDK REQUIRED)

# 실행 파일
add_executable(my_app main.cpp)

# SDK 링크
target_link_libraries(my_app PRIVATE tvdcm::tvdcm)
```

빌드 시:
```bash
cmake .. -DTvDcmSDK_DIR=/path/to/TvDcmSDK/install/lib/cmake/TvDcmSDK
```

### 3.2 정적 라이브러리 직접 링크

SDK를 정적 라이브러리로 빌드한 경우:

```cmake
# 헤더 경로 추가
target_include_directories(my_app PRIVATE /path/to/TvDcmSDK/include)

# 라이브러리 링크
target_link_libraries(my_app PRIVATE
    /path/to/TvDcmSDK/build/libtvdcm.a
    dcmtk
    tinyxml2
)
```

---

## 4. API 사용법

### 4.1 기본 사용법 (XML + RAW → DCM)

```cpp
#include <tvdcm/tvdcm.h>

int main() {
    // SDK 생성 (기본 설정)
    tvdcm::TvDcmCreator creator;

    // DCM 파일 생성
    auto result = creator.createFromFiles(
        "180_500_N_8F.xml",   // XML 메타데이터
        "sample.raw",          // RAW 픽셀 데이터
        "output.dcm"           // 출력 DCM
    );

    if (!result.isSuccess()) {
        std::cerr << "오류: " << result.message << "\n";
        return 1;
    }

    return 0;
}
```

### 4.2 메모리 기반 생성 (SDK 통합 방식 - 권장)

촬영 직후 메모리에서 직접 DCM을 생성하는 방식입니다.

```cpp
#include <tvdcm/tvdcm.h>

// 고객사 촬영 프로그램에서 호출되는 콜백 함수 예시
void onImageCaptured(
    const uint8_t* pixelBuffer,
    size_t         bufferSize,
    uint16_t       rows,
    uint16_t       cols,
    const std::string& barcode,
    const std::string& operatorName)
{
    // 1. 픽셀 데이터 복사
    std::vector<uint8_t> pixelData(pixelBuffer, pixelBuffer + bufferSize);

    // 2. 메타데이터 구성
    tvdcm::DicomMetadata metadata;

    // 하드코딩 태그 (장비 고정값)
    metadata.set(tvdcm::tags::SOP_CLASS_UID,       "1.2.840.10008.5.1.4.1.1.1.1");
    metadata.set(tvdcm::tags::MANUFACTURER,         "TECHVALLEY");
    metadata.set(tvdcm::tags::MANUFACTURER_MODEL,   "TVX-IL600CT");
    metadata.set(tvdcm::tags::DEVICE_SERIAL_NUMBER, "IL600CT-240124");
    metadata.set(tvdcm::tags::DETECTOR_TYPE,        "SCINTILLATOR");
    metadata.set(tvdcm::tags::PIXEL_SPACING,        "0.035");
    metadata.set(tvdcm::tags::PHOTOMETRIC_INTERP,   "MONOCHROME2");
    metadata.set(tvdcm::tags::BITS_ALLOCATED,       "16");
    metadata.set(tvdcm::tags::IMAGE_TYPE,           "ORIGINAL\\PRIMARY");
    metadata.set(tvdcm::tags::SOURCE_ISOTOPE_NAME,  "Tube(COMET)");

    // 동적 태그 (바코드/작업자)
    metadata.set(tvdcm::tags::PATIENT_NAME,   barcode);
    metadata.set(tvdcm::tags::OPERATORS_NAME, operatorName);

    // 자동 생성 태그
    metadata.set(tvdcm::tags::ACQUISITION_DATE,    tvdcm::TvDcmCreator::currentDate());
    metadata.set(tvdcm::tags::ACQUISITION_TIME,    tvdcm::TvDcmCreator::currentTime());
    metadata.set(tvdcm::tags::SOP_INSTANCE_UID,    tvdcm::TvDcmCreator::generateUID());
    metadata.set(tvdcm::tags::STUDY_INSTANCE_UID,  tvdcm::TvDcmCreator::generateUID());
    metadata.set(tvdcm::tags::SERIES_INSTANCE_UID, tvdcm::TvDcmCreator::generateUID());
    metadata.set(tvdcm::tags::ROWS,    std::to_string(rows));
    metadata.set(tvdcm::tags::COLUMNS, std::to_string(cols));

    // 3. DCM 생성
    tvdcm::TvDcmCreator creator;
    auto result = creator.createFromMemory(
        metadata, pixelData,
        std::filesystem::path("output") / (barcode + ".dcm")
    );

    if (!result.isSuccess()) {
        // 오류 처리
        std::cerr << result.message << "\n";
    }
}
```

### 4.3 검증만 수행

```cpp
#include <tvdcm/tvdcm.h>

void validateXmlFile(const std::string& xmlPath) {
    tvdcm::TvDcmCreator creator;
    auto report = creator.validateXmlFile(xmlPath);

    if (report.hasErrors()) {
        std::cout << "❌ 검증 실패 (" << report.errors.size() << "개 오류):\n";
        for (const auto& e : report.errors) {
            std::cout << "  [ERROR] " << e.message << "\n";
            std::cout << "         → " << e.suggestion << "\n";
        }
    }

    if (report.hasWarnings()) {
        std::cout << "⚠️  경고 (" << report.warnings.size() << "개):\n";
        for (const auto& w : report.warnings) {
            std::cout << "  [WARN] " << w.message << "\n";
        }
    }

    if (report.isValid()) {
        std::cout << "✅ 모든 검증 통과\n";
    }
}
```

### 4.4 SDK 설정 커스터마이징

```cpp
#include <tvdcm/tvdcm.h>

// 커스텀 설정
tvdcm::SdkConfig config;
config.skipValidation   = false;  // Pavel 검증 활성화 (기본값)
config.autoFixSeriesUid = true;   // .S 자동 제거 (기본값)
config.autoFixExposure  = true;   // Exposure 정수 변환 (기본값)
config.verbose          = true;   // 상세 로그 출력

tvdcm::TvDcmCreator creator(config);
```

---

## 5. 프로젝트 구조

```
TvDcmSDK/
├── CMakeLists.txt              # 최상위 빌드 설정
├── include/
│   └── tvdcm/
│       └── tvdcm.h             # 공개 API (단일 헤더)
├── src/
│   ├── xml_parser.cpp          # XML 파싱 구현
│   ├── validator.cpp           # Pavel 검증 구현
│   ├── dicom_builder.cpp       # DICOM 생성 구현 (DCMTK)
│   └── tvdcm_creator.cpp       # 메인 클래스 구현
├── examples/
│   ├── 01_basic_create/        # 기본 파일 생성
│   └── 02_memory_create/       # 메모리 기반 생성 (SDK 통합)
├── tests/                      # 단위 테스트
├── cmake/                      # CMake 설정 파일
├── docs/                       # 문서
└── third_party/
    └── tinyxml2/               # XML 파서 (서브모듈)
```

---

## 6. Pavel 검증 기준

SDK는 다음 검증을 자동으로 수행합니다:

| 번호 | 태그 | 검증 내용 | 심각도 |
|------|------|-----------|--------|
| 1 | (0020,000E) | Series UID 끝에 `.S` 없음 | ERROR |
| 2 | (0018,7004) | Detector Type 대문자 | ERROR |
| 3 | (0008,0022) | 날짜 형식 YYYYMMDD | ERROR |
| 4 | (0008,0008) | Image Type 두 요소 포함 | ERROR |
| 5 | (0028,0004) | Photometric `MONOCHROME2` 철자 | ERROR |
| 6 | (0018,1152) | Exposure Current 정수 | WARNING |
| 7 | (0028,0030) | Pixel Spacing mm 단위 확인 | WARNING |

---

## 7. 태그 관리 전략

### 7.1 하드코딩 태그 (13개) - 장비 고정값

| 태그 | 이름 | 고정값 |
|------|------|--------|
| (0008,0016) | SOP Class UID | 1.2.840.10008.5.1.4.1.1.1.1 |
| (0008,0070) | Manufacturer | TECHVALLEY |
| (0008,1090) | Manufacturer Model | TVX-IL600CT |
| (0018,1000) | Device Serial Number | IL600CT-240124 |
| (0018,7004) | Detector Type | SCINTILLATOR |
| (0018,1164) | Imager Pixel Spacing | 0.1 |
| (0028,0030) | Pixel Spacing | 0.035 |
| (0028,0A04) | Pixel Spacing Calibration | 2.5 |
| (0028,0002) | Samples Per Pixel | 1 |
| (0028,0004) | Photometric Interpretation | MONOCHROME2 |
| (0028,0100) | Bits Allocated | 16 |
| (300A,0214) | Source Type | POINT |
| (300A,0226) | Source Isotope Name | Tube(COMET) |

### 7.2 동적 태그 (3개) - 작업자/바코드 입력

| 태그 | 이름 | 입력 방법 |
|------|------|-----------|
| (0010,0010) | Patient Name | 바코드 스캔 |
| (0010,0020) | Patient ID | 바코드 스캔 |
| (0008,1070) | Operators Name | 로그인 정보 |

### 7.3 자동 생성 태그

| 태그 | 이름 | 생성 방법 |
|------|------|-----------|
| (0008,0018) | SOP Instance UID | `generateUID()` |
| (0020,000D) | Study Instance UID | `generateUID()` |
| (0020,000E) | Series Instance UID | `generateUID()` |
| (0008,0022) | Acquisition Date | `currentDate()` |
| (0008,0032) | Acquisition Time | `currentTime()` |
| (0028,0010) | Rows | 장비에서 수집 |
| (0028,0011) | Columns | 장비에서 수집 |

---

## 8. 폴더 구조 권장사항

```
\날짜\바코드_시리얼_샷번호\
  ├── [바코드]_[시리얼]_[샷번호].raw   # 원본 픽셀 데이터
  ├── [바코드]_[시리얼]_[샷번호].xml   # DICOM 메타데이터
  └── [바코드]_[시리얼]_[샷번호].dcm   # 최종 DICOM 파일
```

**예시**:
```
\20260211\F220_001_0001\
  ├── F220_001_0001.raw
  ├── F220_001_0001.xml
  └── F220_001_0001.dcm
```

---

## 9. 오류 코드 참조

| 코드 | 의미 | 해결 방법 |
|------|------|-----------|
| `XML_FILE_NOT_FOUND` | XML 파일 없음 | 파일 경로 확인 |
| `XML_PARSE_ERROR` | XML 형식 오류 | XML 유효성 검사 |
| `XML_MISSING_CLOSING_TAG` | `</DicomMetadata>` 누락 | 닫는 태그 추가 |
| `VALIDATION_SERIES_UID_SUFFIX` | Series UID에 `.S` | UID 수정 |
| `VALIDATION_DETECTOR_TYPE_CASE` | Detector Type 소문자 | 대문자로 변경 |
| `VALIDATION_DATE_FORMAT` | 날짜 형식 오류 | YYYYMMDD 형식 사용 |
| `RAW_FILE_NOT_FOUND` | RAW 파일 없음 | 파일 경로 확인 |
| `RAW_SIZE_MISMATCH` | RAW 크기 불일치 | Rows×Columns×2 확인 |
| `DICOM_SAVE_ERROR` | 저장 실패 | 경로/권한 확인 |

---

## 10. Cursor 개발 시작하기

### 10.1 프로젝트 열기

1. Cursor 실행
2. `File` > `Open Folder` > `TvDcmSDK` 선택

### 10.2 첫 번째 빌드

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
cmake --build .
```

### 10.3 Cursor 프롬프트 예시

**XML 파서 개선**:
```
src/xml_parser.cpp의 XmlParser::parse() 메서드를 개선해줘.
- 더 상세한 오류 메시지 추가
- 파싱 진행 상황 로깅 추가
- 태그 개수 통계 출력
```

**검증 규칙 추가**:
```
src/validator.cpp에 새로운 검증 규칙을 추가해줘.
- Rows와 Columns가 0이 아닌지 확인
- KVP 값이 유효한 범위인지 확인 (0-500 kV)
- Acquisition Date가 미래 날짜가 아닌지 확인
```

---

## 11. 참고 자료

- [DCMTK 공식 문서](https://support.dcmtk.org/docs/)
- [DCMTK GitHub](https://github.com/DCMTK/dcmtk)
- [tinyxml2 GitHub](https://github.com/leethomason/tinyxml2)
- [DICOM Standard](https://www.dicomstandard.org/)
- [Pavel 검증 기준](../docs/PAVEL_VALIDATION.md)
