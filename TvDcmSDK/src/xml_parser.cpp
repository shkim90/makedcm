/**
 * @file xml_parser.cpp
 * @brief XML 파서 구현
 *
 * tinyxml2를 사용하여 DICOM XML 메타데이터를 파싱합니다.
 * 파싱 규칙은 Pavel Zaytsev 검증 기준을 따릅니다.
 *
 * @author MS-ykmin
 */

#include "tvdcm/tvdcm.h"
#include "tinyxml2.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <fstream>
#include <sstream>

namespace tvdcm {

// ============================================================
// 내부 유틸리티
// ============================================================

static std::string toUpperCase(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return std::toupper(c); });
    return s;
}

static std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// ============================================================
// XmlParser 구현
// ============================================================

bool XmlParser::isSkippableValue(const std::string& value) {
    if (value.empty()) return true;
    std::string upper = toUpperCase(value);
    return (upper == "NONE" || upper == "FALSE");
}

DicomTag XmlParser::parseTagString(const std::string& tagStr) {
    // 형식: (0008,0016) 또는 0008,0016
    std::string clean = tagStr;
    // 괄호 제거
    clean.erase(std::remove(clean.begin(), clean.end(), '('), clean.end());
    clean.erase(std::remove(clean.begin(), clean.end(), ')'), clean.end());
    clean = trim(clean);

    // 쉼표로 분리
    size_t commaPos = clean.find(',');
    if (commaPos == std::string::npos) {
        throw std::invalid_argument("Invalid tag format: " + tagStr);
    }

    std::string groupStr   = clean.substr(0, commaPos);
    std::string elementStr = clean.substr(commaPos + 1);

    uint16_t group   = static_cast<uint16_t>(std::stoul(groupStr, nullptr, 16));
    uint16_t element = static_cast<uint16_t>(std::stoul(elementStr, nullptr, 16));

    return DicomTag{group, element};
}

Result XmlParser::parse(const std::filesystem::path& xmlPath, DicomMetadata& metadata) {
    // 파일 존재 확인
    if (!std::filesystem::exists(xmlPath)) {
        return Result::error(ErrorCode::XML_FILE_NOT_FOUND,
            "XML 파일을 찾을 수 없습니다: " + xmlPath.string());
    }

    // 파일 내용 읽기 (닫는 태그 누락 체크를 위해)
    std::ifstream file(xmlPath);
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();

    // 닫는 태그 확인
    if (content.find("</DicomMetadata>") == std::string::npos) {
        return Result::error(ErrorCode::XML_MISSING_CLOSING_TAG,
            "XML 닫는 태그 </DicomMetadata> 가 누락되었습니다. "
            "파일 끝에 </DicomMetadata>를 추가하세요.");
    }

    // tinyxml2로 파싱
    tinyxml2::XMLDocument doc;
    tinyxml2::XMLError err = doc.LoadFile(xmlPath.string().c_str());
    if (err != tinyxml2::XML_SUCCESS) {
        return Result::error(ErrorCode::XML_PARSE_ERROR,
            "XML 파싱 오류: " + std::string(doc.ErrorStr()));
    }

    // 루트 태그 확인
    tinyxml2::XMLElement* root = doc.RootElement();
    if (!root || std::string(root->Name()) != "DicomMetadata") {
        return Result::error(ErrorCode::XML_INVALID_ROOT_TAG,
            "XML 루트 태그가 <DicomMetadata>가 아닙니다.");
    }

    // DicomTag 요소 순회
    metadata.tags.clear();
    int parsedCount = 0;
    int skippedCount = 0;

    for (tinyxml2::XMLElement* dicomTag = root->FirstChildElement("DicomTag");
         dicomTag != nullptr;
         dicomTag = dicomTag->NextSiblingElement("DicomTag"))
    {
        tinyxml2::XMLElement* tagElem   = dicomTag->FirstChildElement("Tag");
        tinyxml2::XMLElement* valueElem = dicomTag->FirstChildElement("Value");

        if (!tagElem || !valueElem) continue;

        const char* tagText   = tagElem->GetText();
        const char* valueText = valueElem->GetText();

        if (!tagText) continue;

        std::string tagStr   = trim(tagText);
        std::string valueStr = valueText ? trim(valueText) : "";

        // 건너뛸 값 필터링
        if (isSkippableValue(valueStr)) {
            ++skippedCount;
            continue;
        }

        try {
            DicomTag tag = parseTagString(tagStr);
            metadata.set(tag, valueStr);
            ++parsedCount;
        } catch (const std::exception& e) {
            // 잘못된 태그 형식은 경고 후 건너뜀
            ++skippedCount;
        }
    }

    return Result::ok();
}

} // namespace tvdcm
