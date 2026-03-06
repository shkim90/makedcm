cmake_minimum_required(VERSION 3.16)
project(TvDcmSDK CXX)

# C++ 17 표준 설정
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. 한글 인코딩 깨짐 방지 (가장 중요! 수많은 빨간 에러의 원인 해결)
if(MSVC)
    add_compile_options(/utf-8)
endif()

# 2. 필수 라이브러리 불러오기 (vcpkg에서 설치한 것들)
find_package(DCMTK CONFIG REQUIRED)
find_package(tinyxml2 CONFIG REQUIRED)

# 3. TvDcmSDK를 DLL(SHARED) 라이브러리로 명확히 지정
add_library(tvdcm SHARED
    src/tvdcm_creator.cpp
    src/dicom_builder.cpp
    src/xml_parser.cpp
    src/validator.cpp
)

# DLL Export 매크로 정의 (inconsistent dll linkage 에러 해결)
target_compile_definitions(tvdcm PRIVATE TVDCM_EXPORTS)

# 헤더 파일(.h) 위치 지정 및 라이브러리 연결
target_include_directories(tvdcm PUBLIC include)
target_link_libraries(tvdcm PRIVATE DCMTK::DCMTK tinyxml2::tinyxml2)

# 4. 예제 실행 파일 만들기 (고객사 메모리 통합 방식)
add_executable(example_02_memory examples/02_memory_create/main.cpp)
target_link_libraries(example_02_memory PRIVATE tvdcm)