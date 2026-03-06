#include <tvdcm/tvdcm.h>
#include <iostream>
#include <vector>
#include <filesystem>
#include <fstream>
#include <string>

int main(int argc, char* argv[]) {
    std::cout << "=================================================\n";
    std::cout << "DCM Creator: 태그 통합 및 이미지 생성 버전\n";
    std::cout << "=================================================\n\n";

    // 1. 실행 인자 확인 (기존처럼 XML, RAW 경로 받음)
    if (argc < 3) {
        std::cout << "사용법: example_02_memory.exe <XML_PATH> <RAW_PATH>\n";
        return 1;
    }

    std::string xmlPath = argv[1];
    std::string rawPath = argv[2];

    // 2. 실제 RAW 파일 읽기
    std::ifstream rawFile(rawPath, std::ios::binary | std::ios::ate);
    if (!rawFile.is_open()) {
        std::cerr << "❌ RAW 파일을 찾을 수 없습니다: " << rawPath << "\n";
        return 1;
    }
    std::streamsize fileSize = rawFile.tellg();
    rawFile.seekg(0, std::ios::beg);
    std::vector<uint8_t> pixelData(fileSize);
    rawFile.read(reinterpret_cast<char*>(pixelData.data()), fileSize);
    rawFile.close();

    // -------------------------------------------------------
    // 3. DICOM 메타데이터 구성 (기존 코드의 태그들 통합)
    // -------------------------------------------------------
    tvdcm::DicomMetadata metadata;

    // --- 하드코딩 태그 (장비 고정값) ---
    metadata.set(tvdcm::tags::SOP_CLASS_UID,         "1.2.840.10008.5.1.4.1.1.1.1");
    metadata.set(tvdcm::tags::MANUFACTURER,          "TECHVALLEY");
    metadata.set(tvdcm::tags::MANUFACTURER_MODEL,    "TVX-IL600CT");
    metadata.set(tvdcm::tags::DEVICE_SERIAL_NUMBER,  "IL600CT-240124");
    metadata.set(tvdcm::tags::DETECTOR_TYPE,         "SCINTILLATOR");
    metadata.set(tvdcm::tags::IMAGER_PIXEL_SPACING,  "0.1");
    metadata.set(tvdcm::tags::PIXEL_SPACING,         "0.035");
    metadata.set(tvdcm::tags::SAMPLES_PER_PIXEL,     "1");
    metadata.set(tvdcm::tags::PHOTOMETRIC_INTERP,    "MONOCHROME2");
    metadata.set(tvdcm::tags::BITS_ALLOCATED,        "16");
    metadata.set(tvdcm::tags::BITS_STORED,           "16");
    metadata.set(tvdcm::tags::HIGH_BIT,              "15");
    metadata.set(tvdcm::tags::PIXEL_REPRESENTATION,  "0");
    metadata.set(tvdcm::tags::SOURCE_TYPE,           "POINT");
    metadata.set(tvdcm::tags::SOURCE_ISOTOPE_NAME,   "Tube(COMET)");
    metadata.set(tvdcm::tags::IMAGE_TYPE,            "ORIGINAL\\PRIMARY");

    // --- 이미지 크기 설정 (성공했던 수치 고정) ---
    metadata.set(tvdcm::tags::ROWS,    "3720");
    metadata.set(tvdcm::tags::COLUMNS, "3740");

    // --- 동적 정보 (검체/작업자 정보) ---
    std::string barcode = "F220-001";
    std::string serialNo = "SN-00001";
    metadata.set(tvdcm::tags::PATIENT_NAME,    barcode);
    metadata.set(tvdcm::tags::PATIENT_ID,      serialNo);
    metadata.set(tvdcm::tags::OPERATORS_NAME,  "Kim Jong Suk");

    // --- 촬영 파라미터 ---
    metadata.set(tvdcm::tags::KVP,             "80");
    metadata.set(tvdcm::tags::EXPOSURE_TIME,   "2000");
    metadata.set(tvdcm::tags::EXPOSURE,        "60");

    // --- 윈도우 레벨 (이미지 밝기 최적화) ---
    metadata.set(tvdcm::DicomTag{0x0028, 0x1050}, "32768"); // Window Center
    metadata.set(tvdcm::DicomTag{0x0028, 0x1051}, "65535"); // Window Width

    // --- 자동 생성 태그 (UID 및 날짜) ---
    metadata.set(tvdcm::tags::ACQUISITION_DATE,    tvdcm::TvDcmCreator::currentDate());
    metadata.set(tvdcm::tags::ACQUISITION_TIME,    tvdcm::TvDcmCreator::currentTime());
    metadata.set(tvdcm::tags::SOP_INSTANCE_UID,    tvdcm::TvDcmCreator::generateUID());
    metadata.set(tvdcm::tags::STUDY_INSTANCE_UID,  tvdcm::TvDcmCreator::generateUID());
    metadata.set(tvdcm::tags::SERIES_INSTANCE_UID, tvdcm::TvDcmCreator::generateUID());

    // 4. SDK 설정
    tvdcm::SdkConfig config;
    config.autoFixSeriesUid = true;
    config.verbose = true;
    tvdcm::TvDcmCreator creator(config);

    // 5. 출력 파일명 설정
    std::string outputPath = "Final_FullTags_Result.dcm";

    // 6. 생성 실행
    std::cout << "[처리중] 모든 태그를 포함한 DCM 파일을 생성 중...\n";
    auto result = creator.createFromMemory(metadata, pixelData, outputPath);

    if (result.isSuccess()) {
        std::cout << "=================================================\n";
        std::cout << "✅ 성공! 태그가 포함된 DICOM 파일이 생성되었습니다.\n";
        std::cout << "   파일명: " << outputPath << "\n";
        std::cout << "   해상도: 3720 x 3740\n";
        std::cout << "=================================================\n";
    } else {
        std::cerr << "❌ 생성 실패: " << result.message << "\n";
    }

    return 0;
}
// /**
//  * @file main.cpp
//  * @brief 예제 02: 메모리 기반 DCM 생성 (고객사 SDK 통합 시나리오)
//  *
//  * 고객사 C++ 프로그램에서 촬영 직후 메모리에 있는 픽셀 데이터와
//  * 태그 정보를 직접 전달하여 DCM 파일을 생성하는 시나리오입니다.
//  *
//  * 이 방식이 미팅에서 논의된 "SDK 방식"에 해당합니다.
//  *
//  * @author MS-ykmin
//  */

// #include <tvdcm/tvdcm.h>
// #include <iostream>
// #include <vector>
// #include <filesystem>

// int main() {
//     std::cout << "=================================================\n";
//     std::cout << "예제 02: 메모리 기반 DCM 생성 (SDK 통합 방식)\n";
//     std::cout << "=================================================\n\n";

//     // -------------------------------------------------------
//     // 1. 고객사 장비에서 촬영 후 얻은 데이터 (시뮬레이션)
//     // -------------------------------------------------------

//     // 실제 환경에서는 장비 SDK에서 이 데이터를 제공
//     const uint16_t ROWS    = 3720;
//     const uint16_t COLUMNS = 3740;
//     const uint16_t BITS    = 16;

//     // 픽셀 데이터 (실제 환경: 장비 버퍼에서 복사)
//     std::vector<uint8_t> pixelData(
//         static_cast<size_t>(ROWS) * COLUMNS * (BITS / 8), 0x80
//     );

//     // 바코드 정보 (실제 환경: 바코드 스캐너에서 읽음)
//     std::string barcode    = "F220-001";
//     std::string serialNo   = "SN-00001";
//     std::string shotNumber = "0001";

//     // 작업자 정보 (실제 환경: 로그인 정보)
//     std::string operatorName = "Kim Jong Suk";

//     // -------------------------------------------------------
//     // 2. DICOM 메타데이터 구성
//     // -------------------------------------------------------
//     tvdcm::DicomMetadata metadata;

//     // --- 하드코딩 태그 (13개) - 장비 고정값 ---
//     metadata.set(tvdcm::tags::SOP_CLASS_UID,        "1.2.840.10008.5.1.4.1.1.1.1");
//     metadata.set(tvdcm::tags::MANUFACTURER,          "TECHVALLEY");
//     metadata.set(tvdcm::tags::MANUFACTURER_MODEL,    "TVX-IL600CT");
//     metadata.set(tvdcm::tags::DEVICE_SERIAL_NUMBER,  "IL600CT-240124");
//     metadata.set(tvdcm::tags::DETECTOR_TYPE,         "SCINTILLATOR");
//     metadata.set(tvdcm::tags::IMAGER_PIXEL_SPACING,  "0.1");
//     metadata.set(tvdcm::tags::PIXEL_SPACING,         "0.035");
//     metadata.set(tvdcm::tags::SAMPLES_PER_PIXEL,     "1");
//     metadata.set(tvdcm::tags::PHOTOMETRIC_INTERP,    "MONOCHROME2");
//     metadata.set(tvdcm::tags::BITS_ALLOCATED,        "16");
//     metadata.set(tvdcm::tags::SOURCE_TYPE,           "POINT");
//     metadata.set(tvdcm::tags::SOURCE_ISOTOPE_NAME,   "Tube(COMET)");
//     metadata.set(tvdcm::tags::IMAGE_TYPE,            "ORIGINAL\\PRIMARY");

//     // --- 동적 태그 (3개) - 작업자/바코드 입력 ---
//     metadata.set(tvdcm::tags::PATIENT_NAME,  barcode);       // 검체명 (바코드)
//     metadata.set(tvdcm::tags::PATIENT_ID,    serialNo);      // 시리얼 번호
//     metadata.set(tvdcm::tags::OPERATORS_NAME, operatorName); // 작업자

//     // --- 자동 생성 태그 ---
//     metadata.set(tvdcm::tags::ACQUISITION_DATE, tvdcm::TvDcmCreator::currentDate());
//     metadata.set(tvdcm::tags::ACQUISITION_TIME, tvdcm::TvDcmCreator::currentTime());
//     metadata.set(tvdcm::tags::SOP_INSTANCE_UID,    tvdcm::TvDcmCreator::generateUID());
//     metadata.set(tvdcm::tags::STUDY_INSTANCE_UID,  tvdcm::TvDcmCreator::generateUID());
//     metadata.set(tvdcm::tags::SERIES_INSTANCE_UID, tvdcm::TvDcmCreator::generateUID());

//     // --- 이미지 크기 (장비에서 자동 수집) ---
//     metadata.set(tvdcm::tags::ROWS,    std::to_string(ROWS));
//     metadata.set(tvdcm::tags::COLUMNS, std::to_string(COLUMNS));

//     // --- 촬영 파라미터 (장비 SDK에서 자동 수집) ---
//     metadata.set(tvdcm::tags::KVP,           "80");
//     metadata.set(tvdcm::tags::EXPOSURE_TIME, "2000");
//     metadata.set(tvdcm::tags::EXPOSURE,      "60");

//     // Study ID (폴더 구조: 날짜_바코드_시리얼_샷번호)
//     std::string studyId = tvdcm::TvDcmCreator::currentDate()
//                         + "_" + barcode
//                         + "_" + serialNo
//                         + "_" + shotNumber;
//     metadata.set(tvdcm::tags::STUDY_ID, studyId);

//     // -------------------------------------------------------
//     // 3. SDK 설정
//     // -------------------------------------------------------
//     tvdcm::SdkConfig config;
//     config.autoFixSeriesUid = true;
//     config.autoFixExposure  = true;
//     config.verbose          = true;

//     tvdcm::TvDcmCreator creator(config);

//     // -------------------------------------------------------
//     // 4. 검증 (선택적)
//     // -------------------------------------------------------
//     std::cout << "[1/3] 메타데이터 검증 중...\n";
//     auto report = creator.validate(metadata);

//     if (report.hasErrors()) {
//         std::cerr << "❌ 검증 실패:\n";
//         for (const auto& e : report.errors) {
//             std::cerr << "  [ERROR] " << e.message << "\n";
//             std::cerr << "         → " << e.suggestion << "\n";
//         }
//         return 1;
//     }

//     if (report.hasWarnings()) {
//         std::cout << "⚠️  경고:\n";
//         for (const auto& w : report.warnings) {
//             std::cout << "  [WARN] " << w.message << "\n";
//         }
//     } else {
//         std::cout << "  ✅ 모든 검증 통과\n";
//     }

//     // -------------------------------------------------------
//     // 5. 출력 경로 설정 (폴더 구조: \날짜\바코드_시리얼_샷번호\)
//     // -------------------------------------------------------
//     std::string date = tvdcm::TvDcmCreator::currentDate();
//     std::string folderName = barcode + "_" + serialNo + "_" + shotNumber;
//     std::filesystem::path outputDir = std::filesystem::path(date) / folderName;
//     std::filesystem::create_directories(outputDir);

//     std::filesystem::path outputPath = outputDir / (folderName + ".dcm");

//     // -------------------------------------------------------
//     // 6. DCM 파일 생성
//     // -------------------------------------------------------
//     std::cout << "\n[2/3] DCM 파일 생성 중...\n";
//     std::cout << "  출력 경로: " << outputPath.string() << "\n";

//     auto result = creator.createFromMemory(metadata, pixelData, outputPath);

//     if (!result.isSuccess()) {
//         std::cerr << "❌ 오류: " << result.message << "\n";
//         return 1;
//     }

//     // -------------------------------------------------------
//     // 7. 결과 출력
//     // -------------------------------------------------------
//     auto fileSize = std::filesystem::file_size(outputPath);
//     std::cout << "\n[3/3] 완료!\n";
//     std::cout << "=================================================\n";
//     std::cout << "✅ DCM 파일 생성 성공!\n";
//     std::cout << "   파일:     " << outputPath.string() << "\n";
//     std::cout << "   크기:     " << fileSize << " bytes\n";
//     std::cout << "   이미지:   " << ROWS << " x " << COLUMNS << "\n";
//     std::cout << "   검체:     " << barcode << "\n";
//     std::cout << "   작업자:   " << operatorName << "\n";
//     std::cout << "   날짜:     " << date << "\n";
//     std::cout << "=================================================\n";

//     return 0;
// }
