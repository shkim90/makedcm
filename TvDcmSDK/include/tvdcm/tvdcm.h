/**
 * @file tvdcm.h
 * @brief Techvalley DCM Creator SDK - 공개 API
 *
 * C++17 기반 DICOM 파일 생성 SDK
 * Pavel Zaytsev 검증 기준 준수 (180_500_N_8F.xml 표준)
 *
 * @author MS-ykmin
 * @version 1.0.0
 */

#pragma once

#include <string>
#include <vector>
#include <map>
#include <optional>
#include <filesystem>
#include <stdexcept>
#include <cstdint>

// ============================================================
// SDK 버전 정보
// ============================================================
#define TVDCM_VERSION_MAJOR 1
#define TVDCM_VERSION_MINOR 0
#define TVDCM_VERSION_PATCH 0
#define TVDCM_VERSION_STRING "1.0.0"

// ============================================================
// DLL Export/Import (Windows)
// ============================================================
#ifdef _WIN32
  #ifdef TVDCM_EXPORTS
    #define TVDCM_API __declspec(dllexport)
  #else
    #define TVDCM_API __declspec(dllimport)
  #endif
#else
  #define TVDCM_API __attribute__((visibility("default")))
#endif

namespace tvdcm {

// ============================================================
// 타입 정의
// ============================================================

/// DICOM 태그 (Group, Element)
struct DicomTag {
    uint16_t group;
    uint16_t element;

    constexpr DicomTag(uint16_t g, uint16_t e) : group(g), element(e) {}
    constexpr uint32_t toUint32() const {
        return (static_cast<uint32_t>(group) << 16) | element;
    }
    bool operator<(const DicomTag& other) const {
        return toUint32() < other.toUint32();
    }
};

/// 자주 사용하는 DICOM 태그 상수
namespace tags {
    // SOP 정보
    constexpr DicomTag SOP_CLASS_UID         {0x0008, 0x0016};
    constexpr DicomTag SOP_INSTANCE_UID      {0x0008, 0x0018};
    // 촬영 정보
    constexpr DicomTag IMAGE_TYPE            {0x0008, 0x0008};
    constexpr DicomTag ACQUISITION_DATE      {0x0008, 0x0022};
    constexpr DicomTag ACQUISITION_TIME      {0x0008, 0x0032};
    // 장비 정보
    constexpr DicomTag MANUFACTURER          {0x0008, 0x0070};
    constexpr DicomTag OPERATORS_NAME        {0x0008, 0x1070};
    constexpr DicomTag MANUFACTURER_MODEL    {0x0008, 0x1090};
    // 환자/검체 정보
    constexpr DicomTag PATIENT_NAME          {0x0010, 0x0010};
    constexpr DicomTag PATIENT_ID            {0x0010, 0x0020};
    // 장비 파라미터
    constexpr DicomTag KVP                   {0x0018, 0x0060};
    constexpr DicomTag DEVICE_SERIAL_NUMBER  {0x0018, 0x1000};
    constexpr DicomTag EXPOSURE_TIME         {0x0018, 0x1150};
    constexpr DicomTag EXPOSURE              {0x0018, 0x1152};
    constexpr DicomTag IMAGER_PIXEL_SPACING  {0x0018, 0x1164};
    constexpr DicomTag DETECTOR_TYPE         {0x0018, 0x7004};
    // Study/Series 정보
    constexpr DicomTag STUDY_INSTANCE_UID    {0x0020, 0x000D};
    constexpr DicomTag SERIES_INSTANCE_UID   {0x0020, 0x000E};
    constexpr DicomTag STUDY_ID              {0x0020, 0x0010};
    // 이미지 정보
    constexpr DicomTag SAMPLES_PER_PIXEL     {0x0028, 0x0002};
    constexpr DicomTag PHOTOMETRIC_INTERP    {0x0028, 0x0004};
    constexpr DicomTag ROWS                  {0x0028, 0x0010};
    constexpr DicomTag COLUMNS               {0x0028, 0x0011};
    constexpr DicomTag PIXEL_SPACING         {0x0028, 0x0030};
    constexpr DicomTag BITS_ALLOCATED        {0x0028, 0x0100};
    constexpr DicomTag BITS_STORED           {0x0028, 0x0101};
    constexpr DicomTag HIGH_BIT              {0x0028, 0x0102};
    constexpr DicomTag PIXEL_REPRESENTATION  {0x0028, 0x0103};
    // 픽셀 데이터
    constexpr DicomTag PIXEL_DATA            {0x7FE0, 0x0010};
    // RT/소스 정보
    constexpr DicomTag SOURCE_TYPE           {0x300A, 0x0214};
    constexpr DicomTag SOURCE_ISOTOPE_NAME   {0x300A, 0x0226};
}

// ============================================================
// 오류 코드
// ============================================================
enum class ErrorCode {
    SUCCESS = 0,
    // XML 관련
    XML_FILE_NOT_FOUND,
    XML_PARSE_ERROR,
    XML_MISSING_CLOSING_TAG,
    XML_INVALID_ROOT_TAG,
    // 검증 관련
    VALIDATION_SERIES_UID_SUFFIX,       // .S 포함
    VALIDATION_DETECTOR_TYPE_CASE,      // 소문자 사용
    VALIDATION_DATE_FORMAT,             // YYYYMMDD 형식 오류
    VALIDATION_IMAGE_TYPE_FORMAT,       // 두 요소 미포함
    VALIDATION_PHOTOMETRIC_TYPO,        // MONOCROME2 오타
    VALIDATION_EXPOSURE_NOT_INTEGER,    // 소수점 사용
    // RAW 파일 관련
    RAW_FILE_NOT_FOUND,
    RAW_SIZE_MISMATCH,
    // DICOM 생성 관련
    DICOM_BUILD_ERROR,
    DICOM_SAVE_ERROR,
    // 일반
    INVALID_ARGUMENT,
    UNKNOWN_ERROR
};

/// 오류 결과
struct Result {
    ErrorCode code;
    std::string message;

    bool isSuccess() const { return code == ErrorCode::SUCCESS; }
    static Result ok() { return {ErrorCode::SUCCESS, ""}; }
    static Result error(ErrorCode c, std::string msg) { return {c, std::move(msg)}; }
};

// ============================================================
// 검증 결과
// ============================================================
enum class ValidationSeverity { ERROR, WARNING };

struct ValidationIssue {
    ValidationSeverity severity;
    DicomTag           tag;
    std::string        message;
    std::string        suggestion;  // 수정 방법 제안
};

struct ValidationReport {
    std::vector<ValidationIssue> errors;
    std::vector<ValidationIssue> warnings;

    bool hasErrors()   const { return !errors.empty(); }
    bool hasWarnings() const { return !warnings.empty(); }
    bool isValid()     const { return errors.empty(); }
};

// ============================================================
// DICOM 메타데이터 (XML 파싱 결과)
// ============================================================
struct DicomMetadata {
    std::map<DicomTag, std::string> tags;

    /// 태그 값 조회
    std::optional<std::string> get(const DicomTag& tag) const {
        auto it = tags.find(tag);
        if (it != tags.end()) return it->second;
        return std::nullopt;
    }

    /// 태그 값 설정
    void set(const DicomTag& tag, std::string value) {
        tags[tag] = std::move(value);
    }

    /// 태그 존재 여부
    bool has(const DicomTag& tag) const {
        return tags.count(tag) > 0;
    }
};

// ============================================================
// SDK 설정
// ============================================================
struct SdkConfig {
    bool skipValidation    = false;   ///< Pavel 검증 건너뛰기
    bool autoFixSeriesUid  = true;    ///< Series UID .S 자동 제거
    bool autoFixExposure   = true;    ///< Exposure 정수 자동 변환
    bool verbose           = false;   ///< 상세 로그 출력
};

// ============================================================
// 메인 SDK 클래스
// ============================================================

/**
 * @brief TvDcmCreator - DCM 파일 생성 SDK 메인 클래스
 *
 * 사용 예시:
 * @code
 * tvdcm::TvDcmCreator creator;
 * auto result = creator.createFromFiles("input.xml", "input.raw", "output.dcm");
 * if (!result.isSuccess()) {
 *     std::cerr << result.message << std::endl;
 * }
 * @endcode
 */
class TVDCM_API TvDcmCreator {
public:
    explicit TvDcmCreator(SdkConfig config = {});
    ~TvDcmCreator();

    // 복사/이동 금지 (PIMPL 패턴)
    TvDcmCreator(const TvDcmCreator&) = delete;
    TvDcmCreator& operator=(const TvDcmCreator&) = delete;
    TvDcmCreator(TvDcmCreator&&) noexcept;
    TvDcmCreator& operator=(TvDcmCreator&&) noexcept;

    // ----------------------------------------------------------
    // 핵심 API
    // ----------------------------------------------------------

    /**
     * @brief XML + RAW 파일로부터 DCM 파일 생성
     * @param xmlPath   XML 메타데이터 파일 경로
     * @param rawPath   RAW 픽셀 데이터 파일 경로
     * @param outputPath 출력 DCM 파일 경로
     * @return 성공/실패 결과
     */
    Result createFromFiles(
        const std::filesystem::path& xmlPath,
        const std::filesystem::path& rawPath,
        const std::filesystem::path& outputPath
    );

    /**
     * @brief 메타데이터 + 픽셀 데이터로부터 DCM 파일 생성 (메모리 버전)
     * @param metadata  DICOM 메타데이터
     * @param pixelData 픽셀 데이터 (RAW bytes)
     * @param outputPath 출력 DCM 파일 경로
     * @return 성공/실패 결과
     */
    Result createFromMemory(
        const DicomMetadata& metadata,
        const std::vector<uint8_t>& pixelData,
        const std::filesystem::path& outputPath
    );

    /**
     * @brief DCM 파일을 메모리 버퍼로 생성 (파일 저장 없이)
     * @param metadata  DICOM 메타데이터
     * @param pixelData 픽셀 데이터 (RAW bytes)
     * @param outBuffer 출력 버퍼
     * @return 성공/실패 결과
     */
    Result createToBuffer(
        const DicomMetadata& metadata,
        const std::vector<uint8_t>& pixelData,
        std::vector<uint8_t>& outBuffer
    );

    // ----------------------------------------------------------
    // XML 파싱 API
    // ----------------------------------------------------------

    /**
     * @brief XML 파일 파싱
     * @param xmlPath XML 파일 경로
     * @param metadata 파싱 결과 저장
     * @return 성공/실패 결과
     */
    Result parseXml(
        const std::filesystem::path& xmlPath,
        DicomMetadata& metadata
    );

    // ----------------------------------------------------------
    // 검증 API
    // ----------------------------------------------------------

    /**
     * @brief Pavel 검증 기준으로 메타데이터 검증
     * @param metadata 검증할 메타데이터
     * @return 검증 리포트
     */
    ValidationReport validate(const DicomMetadata& metadata);

    /**
     * @brief XML 파일 검증 (파싱 + 검증)
     * @param xmlPath XML 파일 경로
     * @return 검증 리포트
     */
    ValidationReport validateXmlFile(const std::filesystem::path& xmlPath);

    // ----------------------------------------------------------
    // 유틸리티 API
    // ----------------------------------------------------------

    /// SDK 버전 반환
    static std::string version();

    /// 새 UID 생성
    static std::string generateUID();

    /// 현재 날짜 반환 (YYYYMMDD)
    static std::string currentDate();

    /// 현재 시간 반환 (HHMMSS)
    static std::string currentTime();

private:
    struct Impl;
    std::unique_ptr<Impl> pImpl_;
};

// ============================================================
// XML 파서 (독립 사용 가능)
// ============================================================
class TVDCM_API XmlParser {
public:
    XmlParser() = default;

    /**
     * @brief XML 파일 파싱
     * @param xmlPath XML 파일 경로
     * @param metadata 파싱 결과
     * @return 성공/실패 결과
     */
    Result parse(const std::filesystem::path& xmlPath, DicomMetadata& metadata);

private:
    static bool isSkippableValue(const std::string& value);
    static DicomTag parseTagString(const std::string& tagStr);
};

// ============================================================
// Pavel 검증기 (독립 사용 가능)
// ============================================================
class TVDCM_API PavelValidator {
public:
    PavelValidator() = default;

    /// 전체 검증 수행
    ValidationReport validate(const DicomMetadata& metadata);

private:
    void checkSeriesUid(const DicomMetadata& m, ValidationReport& report);
    void checkDetectorType(const DicomMetadata& m, ValidationReport& report);
    void checkAcquisitionDate(const DicomMetadata& m, ValidationReport& report);
    void checkImageType(const DicomMetadata& m, ValidationReport& report);
    void checkPhotometricInterpretation(const DicomMetadata& m, ValidationReport& report);
    void checkExposureCurrent(const DicomMetadata& m, ValidationReport& report);
    void checkPixelSpacing(const DicomMetadata& m, ValidationReport& report);
};

// ============================================================
// DICOM 빌더 (독립 사용 가능)
// ============================================================
class TVDCM_API DicomBuilder {
public:
    explicit DicomBuilder(SdkConfig config = {});

    /**
     * @brief DICOM 파일 생성
     * @param metadata DICOM 메타데이터
     * @param pixelData 픽셀 데이터
     * @param outputPath 출력 경로
     * @return 성공/실패 결과
     */
    Result build(
        const DicomMetadata& metadata,
        const std::vector<uint8_t>& pixelData,
        const std::filesystem::path& outputPath
    );

    /**
     * @brief DICOM 파일을 버퍼로 생성
     */
    Result buildToBuffer(
        const DicomMetadata& metadata,
        const std::vector<uint8_t>& pixelData,
        std::vector<uint8_t>& outBuffer
    );

private:
    SdkConfig config_;
    Result validatePixelDataSize(const DicomMetadata& metadata,
                                  const std::vector<uint8_t>& pixelData);
};

} // namespace tvdcm
