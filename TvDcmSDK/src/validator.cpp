/**
 * @file validator.cpp
 * @brief Pavel Zaytsev 검증 기준 구현
 *
 * 2025년 8월 프로젝트에서 Pavel이 발견한 10여 가지 오류를
 * 자동으로 검증합니다.
 *
 * @author MS-ykmin
 */

#include "tvdcm/tvdcm.h"

#include <regex>
#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace tvdcm {

// ============================================================
// 내부 유틸리티
// ============================================================

static bool isAllUpperCase(const std::string& s) {
    return std::all_of(s.begin(), s.end(),
        [](unsigned char c) { return !std::isalpha(c) || std::isupper(c); });
}

static bool isInteger(const std::string& s) {
    try {
        size_t pos;
        double val = std::stod(s, &pos);
        if (pos != s.size()) return false;
        return val == static_cast<long long>(val);
    } catch (...) {
        return false;
    }
}

// ============================================================
// PavelValidator 구현
// ============================================================

ValidationReport PavelValidator::validate(const DicomMetadata& metadata) {
    ValidationReport report;

    checkSeriesUid(metadata, report);
    checkDetectorType(metadata, report);
    checkAcquisitionDate(metadata, report);
    checkImageType(metadata, report);
    checkPhotometricInterpretation(metadata, report);
    checkExposureCurrent(metadata, report);
    checkPixelSpacing(metadata, report);

    return report;
}

void PavelValidator::checkSeriesUid(const DicomMetadata& m, ValidationReport& report) {
    auto val = m.get(tags::SERIES_INSTANCE_UID);
    if (!val) return;

    if (val->size() >= 2 && val->substr(val->size() - 2) == ".S") {
        report.errors.push_back({
            ValidationSeverity::ERROR,
            tags::SERIES_INSTANCE_UID,
            "Series Instance UID 끝에 '.S'가 포함되어 있습니다: " + *val,
            "UID 끝의 '.S'를 제거하세요. Study UID와 동일하게 사용해도 됩니다."
        });
    }
}

void PavelValidator::checkDetectorType(const DicomMetadata& m, ValidationReport& report) {
    auto val = m.get(tags::DETECTOR_TYPE);
    if (!val) return;

    if (!isAllUpperCase(*val)) {
        report.errors.push_back({
            ValidationSeverity::ERROR,
            tags::DETECTOR_TYPE,
            "Detector Type이 대문자가 아닙니다: '" + *val + "'",
            "대문자로 변경하세요. 예: 'SCINTILLATOR'"
        });
    }
}

void PavelValidator::checkAcquisitionDate(const DicomMetadata& m, ValidationReport& report) {
    auto val = m.get(tags::ACQUISITION_DATE);
    if (!val) return;

    // YYYYMMDD 형식 검증 (정확히 8자리 숫자)
    static const std::regex dateRegex(R"(^\d{8}$)");
    if (!std::regex_match(*val, dateRegex)) {
        report.errors.push_back({
            ValidationSeverity::ERROR,
            tags::ACQUISITION_DATE,
            "Acquisition Date 형식 오류: '" + *val + "' (YYYYMMDD 필요)",
            "선행 0을 포함한 8자리 형식으로 작성하세요. 예: '20250717'"
        });
    }
}

void PavelValidator::checkImageType(const DicomMetadata& m, ValidationReport& report) {
    auto val = m.get(tags::IMAGE_TYPE);
    if (!val) return;

    // 두 요소 포함 여부 (\ 또는 / 구분자)
    bool hasBackslash = val->find('\\') != std::string::npos;
    bool hasSlash     = val->find('/') != std::string::npos;

    if (!hasBackslash && !hasSlash) {
        report.errors.push_back({
            ValidationSeverity::ERROR,
            tags::IMAGE_TYPE,
            "Image Type이 두 요소를 포함하지 않습니다: '" + *val + "'",
            "두 요소를 포함하세요. 예: 'ORIGINAL\\PRIMARY' 또는 'DERIVED\\SECONDARY'"
        });
    }
}

void PavelValidator::checkPhotometricInterpretation(const DicomMetadata& m, ValidationReport& report) {
    auto val = m.get(tags::PHOTOMETRIC_INTERP);
    if (!val) return;

    // MONOCROME2 오타 체크 (H 누락)
    if (val->find("MONOCROME") != std::string::npos) {
        report.errors.push_back({
            ValidationSeverity::ERROR,
            tags::PHOTOMETRIC_INTERP,
            "Photometric Interpretation 철자 오류: '" + *val + "'",
            "'MONOCHROME2'로 수정하세요. (MONOCROME → MONOCHROME, H 추가)"
        });
    }
}

void PavelValidator::checkExposureCurrent(const DicomMetadata& m, ValidationReport& report) {
    auto val = m.get(tags::EXPOSURE);
    if (!val) return;

    if (!isInteger(*val)) {
        report.warnings.push_back({
            ValidationSeverity::WARNING,
            tags::EXPOSURE,
            "Exposure Current가 정수가 아닙니다: '" + *val + "'",
            "정수로 반올림하세요. 예: '60.1' → '60'"
        });
    }
}

void PavelValidator::checkPixelSpacing(const DicomMetadata& m, ValidationReport& report) {
    auto val = m.get(tags::PIXEL_SPACING);
    if (!val) return;

    try {
        double spacing = std::stod(*val);
        // μm 단위로 입력된 경우 체크 (35 이상이면 mm가 아닌 μm일 가능성)
        if (spacing >= 1.0) {
            report.warnings.push_back({
                ValidationSeverity::WARNING,
                tags::PIXEL_SPACING,
                "Pixel Spacing 값이 큽니다: '" + *val + "' (mm 단위 확인 필요)",
                "단위가 μm이라면 mm로 변환하세요. 예: 35μm → 0.035mm"
            });
        }
    } catch (...) {}
}

} // namespace tvdcm
