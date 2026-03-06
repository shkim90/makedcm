/**
 * @file dicom_builder.cpp
 * @brief DICOM 파일 생성 구현 (DCMTK 기반)
 *
 * DCMTK 라이브러리를 사용하여 DICOM 파일을 생성합니다.
 * Transfer Syntax: Explicit VR Little Endian
 *
 * @author MS-ykmin
 */

#include "tvdcm/tvdcm.h"

// DCMTK 헤더
#include <dcmtk/dcmdata/dcdatset.h>
#include <dcmtk/dcmdata/dcfilefo.h>
#include <dcmtk/dcmdata/dcdeftag.h>
#include <dcmtk/dcmdata/dcuid.h>
#include <dcmtk/dcmdata/dcvrus.h>
#include <dcmtk/dcmdata/dcvrui.h>
#include <dcmtk/dcmdata/dcvrlo.h>
#include <dcmtk/dcmdata/dcvrda.h>
#include <dcmtk/dcmdata/dcvrtm.h>
#include <dcmtk/dcmdata/dcvrds.h>
#include <dcmtk/dcmdata/dcvris.h>
#include <dcmtk/dcmdata/dcvrcs.h>
#include <dcmtk/dcmdata/dcvrpn.h>
#include <dcmtk/dcmdata/dcpixel.h>
#include <dcmtk/dcmdata/dcpxitem.h>
#include <dcmtk/dcmdata/dcxfer.h>
#include <dcmtk/ofstd/ofstring.h>
#include <dcmtk/dcmdata/dcmetinf.h>  // DcmMetaInfo 에러 해결용

#include <algorithm>
#include <cmath>
#include <sstream>

namespace tvdcm {

// ============================================================
// 내부 유틸리티
// ============================================================

/// DICOM 태그를 DcmTagKey로 변환
static DcmTagKey toDcmTagKey(const DicomTag& tag) {
    return DcmTagKey(tag.group, tag.element);
}

/// 문자열에서 Image Type 배열 파싱 (\ 또는 / 구분)
static std::vector<std::string> parseImageType(const std::string& value) {
    std::vector<std::string> parts;
    std::string delim = (value.find('\\') != std::string::npos) ? "\\" : "/";
    size_t pos = 0, found;
    while ((found = value.find(delim, pos)) != std::string::npos) {
        parts.push_back(value.substr(pos, found - pos));
        pos = found + 1;
    }
    parts.push_back(value.substr(pos));
    return parts;
}

/// Exposure 정수 변환
static std::string toIntegerString(const std::string& value) {
    try {
        double d = std::stod(value);
        return std::to_string(static_cast<long long>(std::round(d)));
    } catch (...) {
        return value;
    }
}

/// Series UID에서 .S 제거
static std::string removeSeriesUidSuffix(const std::string& uid) {
    if (uid.size() >= 2 && uid.substr(uid.size() - 2) == ".S") {
        return uid.substr(0, uid.size() - 2);
    }
    return uid;
}

// ============================================================
// DicomBuilder 구현
// ============================================================

DicomBuilder::DicomBuilder(SdkConfig config) : config_(config) {}

Result DicomBuilder::validatePixelDataSize(
    const DicomMetadata& metadata,
    const std::vector<uint8_t>& pixelData)
{
    auto rowsVal   = metadata.get(tags::ROWS);
    auto colsVal   = metadata.get(tags::COLUMNS);
    auto bitsVal   = metadata.get(tags::BITS_ALLOCATED);

    if (!rowsVal || !colsVal) {
        return Result::error(ErrorCode::INVALID_ARGUMENT,
            "Rows 또는 Columns 태그가 없습니다.");
    }

    try {
        uint32_t rows    = std::stoul(*rowsVal);
        uint32_t cols    = std::stoul(*colsVal);
        uint32_t bits    = bitsVal ? std::stoul(*bitsVal) : 16;
        uint32_t bytes   = bits / 8;
        uint64_t expected = static_cast<uint64_t>(rows) * cols * bytes;

        if (pixelData.size() != expected) {
            std::ostringstream oss;
            oss << "RAW 파일 크기 불일치: "
                << "예상 " << expected << " bytes, "
                << "실제 " << pixelData.size() << " bytes "
                << "(" << rows << " x " << cols << " x " << bytes << ")";
            return Result::error(ErrorCode::RAW_SIZE_MISMATCH, oss.str());
        }
    } catch (const std::exception& e) {
        return Result::error(ErrorCode::INVALID_ARGUMENT,
            "이미지 크기 파싱 오류: " + std::string(e.what()));
    }

    return Result::ok();
}

Result DicomBuilder::build(
    const DicomMetadata& metadata,
    const std::vector<uint8_t>& pixelData,
    const std::filesystem::path& outputPath)
{
    // 픽셀 데이터 크기 검증
    auto sizeCheck = validatePixelDataSize(metadata, pixelData);
    if (!sizeCheck.isSuccess()) return sizeCheck;

    // DICOM 파일 포맷 생성
    DcmFileFormat fileFormat;
    DcmDataset*   dataset = fileFormat.getDataset();

    // ----------------------------------------------------------
    // File Meta Information
    // ----------------------------------------------------------
    OFString sopClassUid = "1.2.840.10008.5.1.4.1.1.1.1"; // Digital X-Ray
    if (auto v = metadata.get(tags::SOP_CLASS_UID)) {
        sopClassUid = OFString(v->c_str());
    }

    OFString sopInstanceUid;
    if (auto v = metadata.get(tags::SOP_INSTANCE_UID)) {
        sopInstanceUid = OFString(v->c_str());
    } else {
        char uid[128];
        dcmGenerateUniqueIdentifier(uid, SITE_INSTANCE_UID_ROOT);
        sopInstanceUid = uid;
    }

    fileFormat.getMetaInfo()->putAndInsertString(
        DCM_MediaStorageSOPClassUID, sopClassUid.c_str());
    fileFormat.getMetaInfo()->putAndInsertString(
        DCM_MediaStorageSOPInstanceUID, sopInstanceUid.c_str());
    fileFormat.getMetaInfo()->putAndInsertString(
        DCM_TransferSyntaxUID, UID_LittleEndianExplicitTransferSyntax);

    // ----------------------------------------------------------
    // SOP Class & Instance
    // ----------------------------------------------------------
    dataset->putAndInsertString(DCM_SOPClassUID,    sopClassUid.c_str());
    dataset->putAndInsertString(DCM_SOPInstanceUID, sopInstanceUid.c_str());

    // ----------------------------------------------------------
    // Image Type
    // ----------------------------------------------------------
    if (auto v = metadata.get(tags::IMAGE_TYPE)) {
        auto parts = parseImageType(*v);
        // DCMTK는 CS 다중값을 \로 구분
        std::string joined;
        for (size_t i = 0; i < parts.size(); ++i) {
            if (i > 0) joined += "\\";
            joined += parts[i];
        }
        dataset->putAndInsertString(DCM_ImageType, joined.c_str());
    } else {
        dataset->putAndInsertString(DCM_ImageType, "ORIGINAL\\PRIMARY");
    }

    // ----------------------------------------------------------
    // 촬영 날짜/시간
    // ----------------------------------------------------------
    if (auto v = metadata.get(tags::ACQUISITION_DATE))
        dataset->putAndInsertString(DCM_AcquisitionDate, v->c_str());
    if (auto v = metadata.get(tags::ACQUISITION_TIME))
        dataset->putAndInsertString(DCM_AcquisitionTime, v->c_str());

    // ----------------------------------------------------------
    // 장비 정보
    // ----------------------------------------------------------
    if (auto v = metadata.get(tags::MANUFACTURER))
        dataset->putAndInsertString(DCM_Manufacturer, v->c_str());
    if (auto v = metadata.get(tags::OPERATORS_NAME))
        dataset->putAndInsertString(DCM_OperatorsName, v->c_str());
    if (auto v = metadata.get(tags::MANUFACTURER_MODEL))
        dataset->putAndInsertString(DCM_ManufacturerModelName, v->c_str());
    if (auto v = metadata.get(tags::DEVICE_SERIAL_NUMBER))
        dataset->putAndInsertString(DCM_DeviceSerialNumber, v->c_str());

    // ----------------------------------------------------------
    // 환자/검체 정보
    // ----------------------------------------------------------
    if (auto v = metadata.get(tags::PATIENT_NAME))
        dataset->putAndInsertString(DCM_PatientName, v->c_str());
    if (auto v = metadata.get(tags::PATIENT_ID))
        dataset->putAndInsertString(DCM_PatientID, v->c_str());

    // ----------------------------------------------------------
    // Study/Series 정보
    // ----------------------------------------------------------
    // Study UID
    OFString studyUid;
    if (auto v = metadata.get(tags::STUDY_INSTANCE_UID)) {
        studyUid = OFString(v->c_str());
    } else {
        char uid[128];
        dcmGenerateUniqueIdentifier(uid, SITE_STUDY_UID_ROOT);
        studyUid = uid;
    }
    dataset->putAndInsertString(DCM_StudyInstanceUID, studyUid.c_str());

    // Series UID (.S 자동 제거)
    OFString seriesUid;
    if (auto v = metadata.get(tags::SERIES_INSTANCE_UID)) {
        std::string uid = config_.autoFixSeriesUid ?
            removeSeriesUidSuffix(*v) : *v;
        seriesUid = OFString(uid.c_str());
    } else {
        seriesUid = studyUid; // Study UID와 동일하게 사용
    }
    dataset->putAndInsertString(DCM_SeriesInstanceUID, seriesUid.c_str());

    if (auto v = metadata.get(tags::STUDY_ID))
        dataset->putAndInsertString(DCM_StudyID, v->c_str());

    // ----------------------------------------------------------
    // X-ray 파라미터
    // ----------------------------------------------------------
    if (auto v = metadata.get(tags::KVP))
        dataset->putAndInsertString(DCM_KVP, v->c_str());
    if (auto v = metadata.get(tags::EXPOSURE_TIME))
        dataset->putAndInsertString(DCM_ExposureTime, v->c_str());
    if (auto v = metadata.get(tags::EXPOSURE)) {
        // Exposure 정수 자동 변환
        std::string expVal = config_.autoFixExposure ?
            toIntegerString(*v) : *v;
        dataset->putAndInsertString(DCM_Exposure, expVal.c_str());
    }

    // ----------------------------------------------------------
    // 검출기 정보
    // ----------------------------------------------------------
    if (auto v = metadata.get(tags::DETECTOR_TYPE))
        dataset->putAndInsertString(DCM_DetectorType, v->c_str());
    if (auto v = metadata.get(tags::IMAGER_PIXEL_SPACING)) {
        // DS 형식: "값\값" (행\열)
        std::string spacing = *v + "\\" + *v;
        dataset->putAndInsertString(DCM_ImagerPixelSpacing, spacing.c_str());
    }

    // ----------------------------------------------------------
    // 이미지 파라미터
    // ----------------------------------------------------------
    auto rowsVal = metadata.get(tags::ROWS);
    auto colsVal = metadata.get(tags::COLUMNS);

    if (rowsVal) {
        uint16_t rows = static_cast<uint16_t>(std::stoul(*rowsVal));
        dataset->putAndInsertUint16(DCM_Rows, rows);
    }
    if (colsVal) {
        uint16_t cols = static_cast<uint16_t>(std::stoul(*colsVal));
        dataset->putAndInsertUint16(DCM_Columns, cols);
    }

    if (auto v = metadata.get(tags::PIXEL_SPACING)) {
        std::string spacing = *v + "\\" + *v;
        dataset->putAndInsertString(DCM_PixelSpacing, spacing.c_str());
    }

    // Samples Per Pixel
    uint16_t samplesPerPixel = 1;
    if (auto v = metadata.get(tags::SAMPLES_PER_PIXEL))
        samplesPerPixel = static_cast<uint16_t>(std::stoul(*v));
    dataset->putAndInsertUint16(DCM_SamplesPerPixel, samplesPerPixel);

    // Photometric Interpretation
    if (auto v = metadata.get(tags::PHOTOMETRIC_INTERP))
        dataset->putAndInsertString(DCM_PhotometricInterpretation, v->c_str());
    else
        dataset->putAndInsertString(DCM_PhotometricInterpretation, "MONOCHROME2");

    // Bits
    uint16_t bitsAllocated = 16;
    if (auto v = metadata.get(tags::BITS_ALLOCATED))
        bitsAllocated = static_cast<uint16_t>(std::stoul(*v));
    dataset->putAndInsertUint16(DCM_BitsAllocated, bitsAllocated);
    dataset->putAndInsertUint16(DCM_BitsStored,    bitsAllocated);
    dataset->putAndInsertUint16(DCM_HighBit,       static_cast<uint16_t>(bitsAllocated - 1));
    dataset->putAndInsertUint16(DCM_PixelRepresentation, 0); // unsigned

    // ----------------------------------------------------------
    // RT 소스 정보
    // ----------------------------------------------------------
    if (auto v = metadata.get(tags::SOURCE_TYPE))
        dataset->putAndInsertString(DcmTagKey(0x300A, 0x0214), v->c_str());
    if (auto v = metadata.get(tags::SOURCE_ISOTOPE_NAME))
        dataset->putAndInsertString(DcmTagKey(0x300A, 0x0226), v->c_str());

    // ----------------------------------------------------------
    // Pixel Data
    // ----------------------------------------------------------
    dataset->putAndInsertUint8Array(
        DCM_PixelData,
        pixelData.data(),
        static_cast<unsigned long>(pixelData.size())
    );

    // ----------------------------------------------------------
    // 파일 저장
    // ----------------------------------------------------------
    OFCondition status = fileFormat.saveFile(
        outputPath.string().c_str(),
        EXS_LittleEndianExplicit
    );

    if (status.bad()) {
        return Result::error(ErrorCode::DICOM_SAVE_ERROR,
            "DICOM 파일 저장 실패: " + std::string(status.text()));
    }

    return Result::ok();
}

Result DicomBuilder::buildToBuffer(
    const DicomMetadata& metadata,
    const std::vector<uint8_t>& pixelData,
    std::vector<uint8_t>& outBuffer)
{
    // 임시 파일에 저장 후 읽기 (DCMTK는 직접 버퍼 출력 지원 제한적)
    auto tempPath = std::filesystem::temp_directory_path() / "tvdcm_temp.dcm";

    auto result = build(metadata, pixelData, tempPath);
    if (!result.isSuccess()) return result;

    std::ifstream file(tempPath, std::ios::binary);
    outBuffer.assign(
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>()
    );

    std::filesystem::remove(tempPath);
    return Result::ok();
}

} // namespace tvdcm
