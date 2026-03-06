# Techvalley DCM Creator 최종 요구사항 정리

## 문서 개요

이 문서는 2025년 8월 프로젝트와 2026년 2월 미팅을 기반으로 Techvalley DCM Creator의 최종 요구사항과 XML 구조를 정리합니다.

---

## 1. 프로젝트 배경

### 1.1 2025년 8월 프로젝트 (Pavel 검증)

**프로젝트 기간**: 2025년 8월 1일 - 8월 8일  
**담당**: YOONK MIN, Pavel Zaytsev

**핵심 결과**:
- 초기 XML 파일에서 **10여 가지 오류** 발견 및 수정
- Pavel 검증 완료 파일: **180_500_N_8F.xml** (권장)
- DCM 생성 성공: **output.dcm** (26.5 MB)
- 검사 대상: Welding Plate (UT-12340)

### 1.2 2026년 2월 미팅

**일자**: 2026년 2월 11일(수)

**주요 안건**:
- 어큐스크린 연동 방식
- DCM 변환 자동화
- 판정 및 분류 프로세스 설계

**핵심 결정사항**:
- **SDK 방식 권장**: 촬영 단계에서 직접 DCM 포맷으로 저장
- **태그 관리**: 총 16개 태그 중 13개는 하드코딩, 3개는 동적 입력
- **폴더 구조**: `\날짜\바코드_시리얼_샷번호\` 형식
- **판독 프로세스**: 판독자 직접 판정 (OK/NG)

---

## 2. Pavel 검증 기준 (DICOM/DICONDE 표준)

### 2.1 초기 XML 오류 목록

Pavel이 발견한 10여 가지 오류:

| 번호 | 태그 | 오류 내용 | 수정 방법 |
|------|------|-----------|-----------|
| 1 | (0020,000E) | Series Instance UID에 `.S` 포함 | `.S` 제거 |
| 2 | (0018,7004) | Detector Type 소문자 `Scintillator` | `SCINTILLATOR` 대문자 변경 |
| 3 | (0008,0022) | 날짜 형식 `2025717` | `20250717` (YYYYMMDD) |
| 4 | (0008,0008) | Image Type `ORIGINAL` | `ORIGINAL\PRIMARY` |
| 5 | (0028,0004) | Photometric 오타 `MONOCROME2` | `MONOCHROME2` |
| 6 | (0028,0010)/(0028,0011) | Rows/Columns 순서 교체 | 3720/3740 → 3720/3740 |
| 7 | (0028,0030) | Pixel Spacing 단위 `35` μm | `0.035` mm |
| 8 | (0018,1152) | Exposure Current `60.1` | `60` (정수) |
| 9 | (0028,0101)/(0028,0102)/(0028,0103) | Boolean 값 `FALSE` 3개 | 제거 또는 올바른 값 입력 |
| 10 | 7개 태그 | `NONE` 값 7개 | 제거 |

### 2.2 Pavel의 권장사항

```
- Do not append S to the Study Instance UID tag when creating the Series Instance UID tag; they may be equal
- Use SCINTILLATOR in the Detector Type tag
- Use leading zeros in dates, make 20250717 instead of 2025717
- Use ORIGINAL\PRIMARY in the Image Type tag
- Round the Exposure tag to integer
```

---

## 3. 최종 XML 구조 (180_500_N_8F.xml 기준)

### 3.1 필수 태그 (Pavel 검증 완료)

```xml
<DicomMetadata>
  <!-- SOP Class & Instance -->
  <DicomTag>
    <Tag>(0008,0016)</Tag><!-- SOP Class UID -->
    <Value>1.2.840.10008.5.1.4.1.1.1.1</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0008,0018)</Tag><!-- SOP Instance UID -->
    <Value>1.2.392.200036.9123.100.121.20250717000123.1</Value>
  </DicomTag>
  
  <!-- Operators -->
  <DicomTag>
    <Tag>(0008,1070)</Tag><!-- Operators' Name -->
    <Value>Kim Jong Suk</Value>
  </DicomTag>
  
  <!-- Study & Series UIDs -->
  <DicomTag>
    <Tag>(0020,000D)</Tag><!-- Study Instance UID -->
    <Value>1.2.392.200036.9123.100.121.20250717000123</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0020,000E)</Tag><!-- Series Instance UID -->
    <Value>1.2.392.200036.9123.100.121.20250717000123</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0020,0010)</Tag><!-- Study ID -->
    <Value>TV-NDT-DR-001</Value>
  </DicomTag>
  
  <!-- Patient/Component Info -->
  <DicomTag>
    <Tag>(0010,0010)</Tag><!-- Component Name (Patient's Name) -->
    <Value>Welding Plate</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0010,0020)</Tag><!-- Component Identifier (Patient ID) -->
    <Value>UT-12340</Value>
  </DicomTag>
  
  <!-- Manufacturer Info -->
  <DicomTag>
    <Tag>(0008,0070)</Tag><!-- Manufacturer -->
    <Value>TECHVALLEY</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0008,1090)</Tag><!-- Manufacturer's Model Name -->
    <Value>TVX-IL600CT</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0018,1000)</Tag><!-- Device Serial Number -->
    <Value>IL600CT-240124</Value>
  </DicomTag>
  
  <!-- Detector Info -->
  <DicomTag>
    <Tag>(0018,7004)</Tag><!-- Detector Type -->
    <Value>SCINTILLATOR</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0018,1164)</Tag><!-- Imager Pixel Spacing mm -->
    <Value>0.1</Value>
  </DicomTag>
  
  <!-- Image Info -->
  <DicomTag>
    <Tag>(0028,0030)</Tag><!-- Pixel Spacing mm/Pixel -->
    <Value>0.035</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0028,0A04)</Tag><!-- Pixel Spacing Calibration Description -->
    <Value>2.5</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0028,0002)</Tag><!-- Samples per Pixel -->
    <Value>1</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0028,0004)</Tag><!-- Photometric Interpretation -->
    <Value>MONOCHROME2</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0028,0010)</Tag><!-- Rows -->
    <Value>3720</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0028,0011)</Tag><!-- Columns -->
    <Value>3740</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0028,0100)</Tag><!-- Bits Allocated -->
    <Value>16</Value>
  </DicomTag>
  
  <!-- Acquisition Info -->
  <DicomTag>
    <Tag>(0008,0022)</Tag><!-- Acquisition Date YYYYMMDD -->
    <Value>20250717</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0008,0032)</Tag><!-- Acquisition Time HHMMSS -->
    <Value>134625</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0008,0008)</Tag><!-- Image Type -->
    <Value>ORIGINAL\PRIMARY</Value>
  </DicomTag>
  
  <!-- X-ray Parameters -->
  <DicomTag>
    <Tag>(0018,0060)</Tag><!-- KVP kV -->
    <Value>80</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0018,1150)</Tag><!-- Exposure Time mSec -->
    <Value>2000</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0018,1152)</Tag><!-- Exposure Current -->
    <Value>60</Value>
  </DicomTag>
  
  <!-- Source Info -->
  <DicomTag>
    <Tag>(300A,0214)</Tag><!-- Source Type -->
    <Value>POINT</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(300A,0226)</Tag><!-- Source Isotope Name -->
    <Value>Tube(COMET)</Value>
  </DicomTag>
</DicomMetadata>
```

### 3.2 태그 분류 (미팅 기준)

**총 16개 태그 관리**:

#### 하드코딩 태그 (13개) - 고정값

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

#### 동적 태그 (3개) - 작업자 입력

| 태그 | 이름 | 입력 방법 |
|------|------|-----------|
| (0010,0010) | Patient's Name | 바코드 또는 작업 지시서 |
| (0010,0020) | Patient ID | 바코드 |
| (0008,1070) | Operators' Name | 로그인 정보 또는 입력 |

#### 자동 생성 태그 (나머지)

- UID 태그: 자동 생성
- 날짜/시간: 촬영 시점 자동 기록
- 이미지 크기: RAW 파일 분석
- 촬영 파라미터: 장비에서 자동 수집 (SDK 사용 시)

---

## 4. 폴더 구조 및 파일 관리

### 4.1 폴더 구조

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

### 4.2 파일 저장 규칙

1. **Raw 파일**: 촬영 장비에서 생성된 원본 픽셀 데이터
2. **XML 파일**: DICOM 메타데이터 (태그 정보)
3. **DCM 파일**: XML + Raw를 결합한 최종 DICOM 파일

---

## 5. DCM 변환 프로세스

### 5.1 SDK 방식 (권장)

```
촬영 → [SDK] → DCM 직접 생성 → 저장
```

**장점**:
- 실시간성 높음
- 데이터 무결성 보장
- 촬영 파라미터 자동 수집

**단점**:
- 장비 제조사 SDK 제공 필요

### 5.2 Standalone 방식 (대안)

```
촬영 → Raw 저장 → [감시 프로그램] → XML 생성 → DCM 변환
```

**장점**:
- 구현 용이
- 장비 독립적

**단점**:
- 상시 실행 필요
- 지연 발생 가능성

---

## 6. 판독 및 판정 프로세스

### 6.1 판독 작업

1. **뷰어 실행**: 어큐스크린 뷰어
2. **영상 확인**: DCM 파일 4~8장 확인
3. **참고 자료**: 자동 검사 결과 PNG 이미지

### 6.2 판정 및 분류

```
판독자 판정 (OK/NG) → 폴더 이동 → 판정 코드 저장 → DB 기록
```

**폴더 이동**:
- OK: `\결과\OK\날짜\바코드_시리얼_샷번호\`
- NG: `\결과\NG\날짜\바코드_시리얼_샷번호\`

**DB 기록**:
- 날짜, 바코드, 시리얼, 샷번호
- 판정 결과 (OK/NG)
- 판독자 정보
- 판정 시간

---

## 7. 시스템 요구사항

### 7.1 안정성

- **재개 기능**: 변환 작업 중단 시 재개 가능 (Batch 처리)
- **상태 플래그**: 처리 중/완료/오류 상태 관리
- **로그 기록**: 모든 변환 작업 로그 저장

### 7.2 중복 방지

- **리소스 충돌**: 뷰어와 변환 프로그램 간 파일 잠금 방지
- **중복 변환**: 이미 변환된 파일 재변환 방지

### 7.3 성능

- **대용량 처리**: 4260×4260 이상 해상도 지원
- **배치 처리**: 여러 파일 동시 변환

---

## 8. 개발 우선순위

### Phase 1: 핵심 기능
1. ✅ XML → DCM 변환 스크립트 (완료)
2. ✅ Pavel 검증 기준 준수 (완료)
3. 🔄 동적 태그 입력 UI
4. 🔄 폴더 구조 자동 생성

### Phase 2: 자동화
1. 📋 감시 프로그램 (Standalone 방식)
2. 📋 배치 변환 기능
3. 📋 상태 플래그 관리

### Phase 3: 연동
1. 📋 어큐스크린 뷰어 연동
2. 📋 판정 프로세스 자동화
3. 📋 DB 연동 및 리포트

### Phase 4: SDK 통합
1. 📋 SDK 제공 여부 확인
2. 📋 SDK 연동 개발
3. 📋 실시간 DCM 생성

---

## 9. 주의사항 및 체크리스트

### 9.1 XML 생성 시 체크리스트

- [ ] Series Instance UID에 `.S` 없음
- [ ] Detector Type이 `SCINTILLATOR` (대문자)
- [ ] 날짜 형식이 `YYYYMMDD` (예: 20250717)
- [ ] Image Type이 `ORIGINAL\PRIMARY`
- [ ] Photometric Interpretation이 `MONOCHROME2`
- [ ] Rows/Columns 순서 확인
- [ ] Pixel Spacing 단위가 mm (예: 0.035)
- [ ] Exposure Current가 정수 (예: 60)
- [ ] `NONE` 또는 `FALSE` 값 제거
- [ ] XML 닫는 태그 `</DicomMetadata>` 확인

### 9.2 DCM 생성 시 체크리스트

- [ ] RAW 파일 크기 = Rows × Columns × 2 bytes
- [ ] Transfer Syntax: Explicit VR Little Endian
- [ ] UID 자동 생성 (중복 방지)
- [ ] 날짜/시간 자동 기록
- [ ] 파일명 규칙 준수

---

## 10. 참고 자료

### 10.1 프로젝트 파일

- **180_500_N_8F.xml** (3.2 KB) - Pavel 검증 완료 (권장)
- **output.dcm** (26.5 MB) - 생성 성공 샘플
- **DICONDE.xml** (3.2 KB) - Techvalley 제출본 (닫는 태그 누락)

### 10.2 문서

- **#TechvalleyXML파일상세비교분석.doc** - Pavel 검증 상세 분석
- **2026_테크밸리.doc** - 2월 11일 미팅 내용

### 10.3 표준 문서

- [DICOM Standard](https://www.dicomstandard.org/)
- [DICONDE Standard](https://www.astm.org/e2339-15r20.html)
- [pydicom Documentation](https://pydicom.github.io/)

---

## 11. 결론

본 문서는 2025년 8월 Pavel 검증 프로젝트와 2026년 2월 미팅을 종합하여 Techvalley DCM Creator의 최종 요구사항을 정리했습니다.

**핵심 포인트**:
1. **Pavel 검증 기준 준수**: 180_500_N_8F.xml을 표준으로 사용
2. **태그 관리**: 13개 하드코딩, 3개 동적 입력
3. **폴더 구조**: `\날짜\바코드_시리얼_샷번호\` 형식
4. **SDK 방식 권장**: 실시간 DCM 생성
5. **판독 프로세스**: 판독자 직접 판정 (OK/NG)

이 요구사항을 기반으로 안정적이고 표준을 준수하는 DCM Creator를 개발할 수 있습니다.
