# Techvalley DCM Creator 최종 사용 가이드

## 개요

Pavel Zaytsev 검증 기준을 준수하는 XML to DICOM 변환 스크립트입니다.

---

## 빠른 시작

### 1. 필수 라이브러리 설치

```bash
pip install pydicom
```

### 2. 스크립트 실행

```bash
python3 dcm_creator_final.py <xml_file> <raw_file> <output_dcm>
```

### 3. 예시

```bash
python3 dcm_creator_final.py sample.xml sample.raw output.dcm
```

---

## 주요 기능

### ✅ Pavel 검증 기준 자동 체크

스크립트는 다음 항목을 자동으로 검증합니다:

1. **Series Instance UID**: `.S` 포함 여부 체크 및 자동 제거
2. **Detector Type**: 대문자 사용 확인 (예: `SCINTILLATOR`)
3. **Acquisition Date**: YYYYMMDD 형식 확인 (예: `20250717`)
4. **Image Type**: 두 요소 포함 확인 (예: `ORIGINAL\PRIMARY`)
5. **Photometric Interpretation**: 철자 확인 (예: `MONOCHROME2`)
6. **Exposure Current**: 정수 변환 권장
7. **빈 값/NONE/FALSE**: 자동 제거

### ✅ 자동 처리 기능

- **UID 생성**: 누락된 UID 자동 생성
- **데이터 검증**: RAW 파일 크기와 이미지 크기 일치 확인
- **형식 변환**: `ORIGINAL/PRIMARY` → `ORIGINAL\PRIMARY` 자동 변환
- **정수 변환**: Exposure Current 소수점 자동 반올림

---

## 실행 예시

### 성공 케이스

```bash
$ python3 dcm_creator_final.py sample.xml sample.raw output.dcm
================================================================================
Techvalley DCM Creator - Pavel 검증 기준 준수
================================================================================
[1/5] XML 파일 파싱 중: sample.xml
  -> 27개의 유효한 DICOM 태그 발견
[2/5] Pavel 검증 기준에 따른 태그 검증 중...
  ✅ 모든 검증 통과
[3/5] RAW 파일 읽기 중: sample.raw
  -> 27,825,600 bytes 읽음
[4/5] DICOM Dataset 생성 중...
  - 이미지 크기: 3720 x 3740
  - Bits Allocated: 16
  - Pixel Data: 27,825,600 bytes ✅
[5/5] DICOM 파일 저장 중: output.dcm
  -> 저장 완료! (27,826,586 bytes)

================================================================================
✅ DCM 파일 생성 성공!
================================================================================
출력 파일: output.dcm
파일 크기: 27,826,586 bytes
```

### 검증 오류 케이스

```bash
$ python3 dcm_creator_final.py bad_sample.xml sample.raw output.dcm
================================================================================
Techvalley DCM Creator - Pavel 검증 기준 준수
================================================================================
[1/5] XML 파일 파싱 중: bad_sample.xml
  -> 27개의 유효한 DICOM 태그 발견
[2/5] Pavel 검증 기준에 따른 태그 검증 중...
  ❌ 3개의 오류 발견:
     - Series Instance UID에 '.S'가 포함되어 있습니다
     - Detector Type은 대문자여야 합니다: Scintillator
     - Acquisition Date 형식 오류 (YYYYMMDD 필요): 2025717

❌ 오류 발생: XML 검증 실패. 위 오류를 수정하세요.
```

---

## XML 파일 작성 가이드

### 기본 구조

```xml
<DicomMetadata>
  <DicomTag>
    <Tag>(0008,0016)</Tag><!-- SOP Class UID -->
    <Value>1.2.840.10008.5.1.4.1.1.1.1</Value>
  </DicomTag>
  <!-- ... 추가 태그들 ... -->
</DicomMetadata>
```

### 필수 체크리스트

#### ✅ 올바른 예시

```xml
<!-- 1. Detector Type: 대문자 -->
<DicomTag>
  <Tag>(0018,7004)</Tag>
  <Value>SCINTILLATOR</Value>
</DicomTag>

<!-- 2. Acquisition Date: YYYYMMDD -->
<DicomTag>
  <Tag>(0008,0022)</Tag>
  <Value>20250717</Value>
</DicomTag>

<!-- 3. Image Type: 두 요소 -->
<DicomTag>
  <Tag>(0008,0008)</Tag>
  <Value>ORIGINAL\PRIMARY</Value>
</DicomTag>

<!-- 4. Photometric: 올바른 철자 -->
<DicomTag>
  <Tag>(0028,0004)</Tag>
  <Value>MONOCHROME2</Value>
</DicomTag>

<!-- 5. Series UID: .S 없음 -->
<DicomTag>
  <Tag>(0020,000E)</Tag>
  <Value>1.2.392.200036.9123.100.121.20250717000123</Value>
</DicomTag>

<!-- 6. Exposure: 정수 -->
<DicomTag>
  <Tag>(0018,1152)</Tag>
  <Value>60</Value>
</DicomTag>

<!-- 7. Pixel Spacing: mm 단위 -->
<DicomTag>
  <Tag>(0028,0030)</Tag>
  <Value>0.035</Value>
</DicomTag>
```

#### ❌ 잘못된 예시

```xml
<!-- 1. Detector Type: 소문자 (오류) -->
<DicomTag>
  <Tag>(0018,7004)</Tag>
  <Value>Scintillator</Value>
</DicomTag>

<!-- 2. Acquisition Date: 0 누락 (오류) -->
<DicomTag>
  <Tag>(0008,0022)</Tag>
  <Value>2025717</Value>
</DicomTag>

<!-- 3. Image Type: 단일 요소 (오류) -->
<DicomTag>
  <Tag>(0008,0008)</Tag>
  <Value>ORIGINAL</Value>
</DicomTag>

<!-- 4. Photometric: 철자 오류 -->
<DicomTag>
  <Tag>(0028,0004)</Tag>
  <Value>MONOCROME2</Value>
</DicomTag>

<!-- 5. Series UID: .S 포함 (오류) -->
<DicomTag>
  <Tag>(0020,000E)</Tag>
  <Value>1.2.392.200036.9123.100.121.20250717000123.S</Value>
</DicomTag>

<!-- 6. Exposure: 소수점 (경고) -->
<DicomTag>
  <Tag>(0018,1152)</Tag>
  <Value>60.1</Value>
</DicomTag>

<!-- 7. Pixel Spacing: μm 단위 (오류) -->
<DicomTag>
  <Tag>(0028,0030)</Tag>
  <Value>35</Value>
</DicomTag>

<!-- 8. 빈 값 (자동 제거됨) -->
<DicomTag>
  <Tag>(0008,0050)</Tag>
  <Value>NONE</Value>
</DicomTag>
```

### XML 닫는 태그 확인

**중요**: XML 파일은 반드시 `</DicomMetadata>`로 끝나야 합니다.

```xml
<DicomMetadata>
  <!-- 태그들... -->
</DicomMetadata>  <!-- 이 태그 필수! -->
```

---

## 태그 관리 전략

### 하드코딩 태그 (13개) - 고정값

| 태그 | 이름 | 고정값 |
|------|------|--------|
| (0008,0016) | SOP Class UID | 1.2.840.10008.5.1.4.1.1.1.1 |
| (0008,0070) | Manufacturer | TECHVALLEY |
| (0008,1090) | Manufacturer's Model Name | TVX-IL600CT |
| (0018,1000) | Device Serial Number | IL600CT-240124 |
| (0018,7004) | Detector Type | SCINTILLATOR |
| (0018,1164) | Imager Pixel Spacing | 0.1 |
| (0028,0030) | Pixel Spacing | 0.035 |
| (0028,0A04) | Pixel Spacing Calibration Description | 2.5 |
| (0028,0002) | Samples per Pixel | 1 |
| (0028,0004) | Photometric Interpretation | MONOCHROME2 |
| (0028,0100) | Bits Allocated | 16 |
| (300A,0214) | Source Type | POINT |
| (300A,0226) | Source Isotope Name | Tube(COMET) |

### 동적 태그 (3개) - 작업자 입력

| 태그 | 이름 | 입력 방법 |
|------|------|-----------|
| (0010,0010) | Patient's Name | 바코드 또는 작업 지시서 |
| (0010,0020) | Patient ID | 바코드 |
| (0008,1070) | Operators' Name | 로그인 정보 |

### 자동 생성 태그

- **(0008,0018)** SOP Instance UID: 자동 생성
- **(0020,000D)** Study Instance UID: 자동 생성
- **(0020,000E)** Series Instance UID: 자동 생성
- **(0008,0022)** Acquisition Date: 촬영 시점
- **(0008,0032)** Acquisition Time: 촬영 시점
- **(0028,0010)** Rows: RAW 파일 분석
- **(0028,0011)** Columns: RAW 파일 분석

---

## 폴더 구조 권장사항

```
\날짜\바코드_시리얼_샷번호\
  ├── [바코드]_[시리얼]_[샷번호].raw
  ├── [바코드]_[시리얼]_[샷번호].xml
  └── [바코드]_[시리얼]_[샷번호].dcm
```

**예시**:
```
\20260211\F210_001_0001\
  ├── F210_001_0001.raw
  ├── F210_001_0001.xml
  └── F210_001_0001.dcm
```

---

## 문제 해결

### XML 파싱 오류

**오류 메시지**:
```
XML 파싱 오류: no element found: line 109, column 13
```

**해결 방법**:
1. XML 파일 끝에 `</DicomMetadata>` 태그 확인
2. XML 형식 검증 (온라인 XML Validator 사용)

### RAW 파일 크기 불일치

**오류 메시지**:
```
RAW 파일 크기 불일치: 예상 27,825,600 bytes, 실제 10,000,000 bytes
```

**해결 방법**:
1. XML의 Rows, Columns 값 확인
2. RAW 파일이 손상되지 않았는지 확인
3. 계산: 예상 크기 = Rows × Columns × 2 bytes

### 검증 오류

**오류 메시지**:
```
Detector Type은 대문자여야 합니다: Scintillator
```

**해결 방법**:
1. XML 파일에서 해당 태그 찾기
2. 값을 대문자로 변경: `SCINTILLATOR`
3. 다시 실행

---

## 참고 자료

### 프로젝트 문서

- **Techvalley_DCM_최종_요구사항_정리.md** - 전체 요구사항
- **8월_vs_11월_DCM_변경사항_분석.md** - 버전 비교 분석
- **#TechvalleyXML파일상세비교분석.doc** - Pavel 검증 상세

### 표준 문서

- [DICOM Standard](https://www.dicomstandard.org/)
- [DICONDE Standard](https://www.astm.org/e2339-15r20.html)
- [pydicom Documentation](https://pydicom.github.io/)

### Pavel 검증 기준

Pavel Zaytsev의 권장사항:
- Series Instance UID에 S 추가하지 말 것
- Detector Type은 SCINTILLATOR 사용
- 날짜는 선행 0 사용 (20250717)
- Image Type은 ORIGINAL\PRIMARY 사용
- Exposure는 정수로 반올림

---

## 라이선스

이 스크립트는 Techvalley 프로젝트를 위해 작성되었으며, Pavel Zaytsev의 검증 기준을 준수합니다.

**작성**: 2026년 2월  
**기준**: Pavel Zaytsev 검증 표준 (180_500_N_8F.xml)
