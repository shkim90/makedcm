/**
 * @file tvdcm_creator.cpp
 * @brief TvDcmCreator 메인 클래스 구현
 *
 * @author MS-ykmin
 */

#include "tvdcm/tvdcm.h"

#include <dcmtk/dcmdata/dcuid.h>
#include <dcmtk/ofstd/ofstd.h>

#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace tvdcm {

// ============================================================
// PIMPL 구현체
// ============================================================
struct TvDcmCreator::Impl {
    SdkConfig    config;
    XmlParser    parser;
    PavelValidator validator;
    DicomBuilder builder;

    explicit Impl(SdkConfig cfg)
        : config(cfg)
        , builder(cfg)
    {}
};

// ============================================================
// TvDcmCreator 구현
// ============================================================

TvDcmCreator::TvDcmCreator(SdkConfig config)
    : pImpl_(std::make_unique<Impl>(config))
{}

TvDcmCreator::~TvDcmCreator() = default;

TvDcmCreator::TvDcmCreator(TvDcmCreator&&) noexcept = default;
TvDcmCreator& TvDcmCreator::operator=(TvDcmCreator&&) noexcept = default;

// ----------------------------------------------------------
// 핵심 API
// ----------------------------------------------------------

Result TvDcmCreator::createFromFiles(
    const std::filesystem::path& xmlPath,
    const std::filesystem::path& rawPath,
    const std::filesystem::path& outputPath)
{
    // 1. XML 파싱
    DicomMetadata metadata;
    auto parseResult = pImpl_->parser.parse(xmlPath, metadata);
    if (!parseResult.isSuccess()) return parseResult;

    // 2. Pavel 검증
    if (!pImpl_->config.skipValidation) {
        auto report = pImpl_->validator.validate(metadata);
        if (report.hasErrors()) {
            std::string msg = "검증 실패:\n";
            for (const auto& e : report.errors) {
                msg += "  [ERROR] " + e.message + "\n";
                msg += "         → " + e.suggestion + "\n";
            }
            return Result::error(ErrorCode::VALIDATION_SERIES_UID_SUFFIX, msg);
        }
    }

    // 3. RAW 파일 읽기
    if (!std::filesystem::exists(rawPath)) {
        return Result::error(ErrorCode::RAW_FILE_NOT_FOUND,
            "RAW 파일을 찾을 수 없습니다: " + rawPath.string());
    }

    std::ifstream rawFile(rawPath, std::ios::binary);
    std::vector<uint8_t> pixelData{ std::istreambuf_iterator<char>(rawFile), std::istreambuf_iterator<char>() };

    // 4. DICOM 생성 및 저장
    return pImpl_->builder.build(metadata, pixelData, outputPath);
}

Result TvDcmCreator::createFromMemory(
    const DicomMetadata& metadata,
    const std::vector<uint8_t>& pixelData,
    const std::filesystem::path& outputPath)
{
    // 검증
    if (!pImpl_->config.skipValidation) {
        auto report = pImpl_->validator.validate(metadata);
        if (report.hasErrors()) {
            std::string msg = "검증 실패:\n";
            for (const auto& e : report.errors)
                msg += "  [ERROR] " + e.message + "\n";
            return Result::error(ErrorCode::VALIDATION_SERIES_UID_SUFFIX, msg);
        }
    }

    return pImpl_->builder.build(metadata, pixelData, outputPath);
}

Result TvDcmCreator::createToBuffer(
    const DicomMetadata& metadata,
    const std::vector<uint8_t>& pixelData,
    std::vector<uint8_t>& outBuffer)
{
    if (!pImpl_->config.skipValidation) {
        auto report = pImpl_->validator.validate(metadata);
        if (report.hasErrors()) {
            std::string msg = "검증 실패:\n";
            for (const auto& e : report.errors)
                msg += "  [ERROR] " + e.message + "\n";
            return Result::error(ErrorCode::VALIDATION_SERIES_UID_SUFFIX, msg);
        }
    }

    return pImpl_->builder.buildToBuffer(metadata, pixelData, outBuffer);
}

Result TvDcmCreator::parseXml(
    const std::filesystem::path& xmlPath,
    DicomMetadata& metadata)
{
    return pImpl_->parser.parse(xmlPath, metadata);
}

ValidationReport TvDcmCreator::validate(const DicomMetadata& metadata) {
    return pImpl_->validator.validate(metadata);
}

ValidationReport TvDcmCreator::validateXmlFile(const std::filesystem::path& xmlPath) {
    DicomMetadata metadata;
    auto result = pImpl_->parser.parse(xmlPath, metadata);
    if (!result.isSuccess()) {
        ValidationReport report;
        report.errors.push_back({
            ValidationSeverity::ERROR,
            DicomTag{0, 0},
            result.message,
            "XML 파일을 수정하세요."
        });
        return report;
    }
    return pImpl_->validator.validate(metadata);
}

// ----------------------------------------------------------
// 유틸리티
// ----------------------------------------------------------

std::string TvDcmCreator::version() {
    return TVDCM_VERSION_STRING;
}

std::string TvDcmCreator::generateUID() {
    char uid[128];
    dcmGenerateUniqueIdentifier(uid, SITE_INSTANCE_UID_ROOT);
    return std::string(uid);
}

std::string TvDcmCreator::currentDate() {
    auto now = std::chrono::system_clock::now();
    auto t   = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y%m%d");
    return oss.str();
}

std::string TvDcmCreator::currentTime() {
    auto now = std::chrono::system_clock::now();
    auto t   = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm, "%H%M%S");
    return oss.str();
}

} // namespace tvdcm
