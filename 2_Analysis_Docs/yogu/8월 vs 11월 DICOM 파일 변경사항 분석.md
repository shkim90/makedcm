# 8월 vs 11월 DICOM 파일 변경사항 분석

## 개요

이 문서는 2025년 8월 버전 (`output_250808.dcm`)과 11월 최종 버전 (`251105_Final_00001.dcm`)의 DICOM 파일을 비교 분석하여 XML 구조의 변경사항을 파악합니다.

---

## 주요 변경사항 요약

| 항목 | 8월 버전 | 11월 버전 | 변경 내용 |
|------|----------|-----------|-----------|
| **이미지 크기** | 3720 × 3740 | 4260 × 4260 | 해상도 증가 (약 30% 증가) |
| **Pixel Data 크기** | 27,825,600 bytes | 36,295,200 bytes | 약 8.5MB 증가 |
| **총 태그 수** | 32개 | 40개 | 8개 순증가 (9개 추가, 1개 제거) |
| **Patient Name** | Welding Plate | Regulating Wing | 검체명 변경 |
| **Patient ID** | UT-12340 | F210 | 검체 ID 변경 |

---

## 1. 새로 추가된 태그 (9개)

11월 버전에서 DICOM 표준 준수를 위해 추가된 태그들입니다.

| 태그 | VR | 이름 | 값 | 설명 |
|------|----|----|-----|------|
| **(0008,0005)** | CS | Specific Character Set | ISO_IR 192 | UTF-8 문자 인코딩 지원 |
| **(0008,0020)** | DA | Study Date | 20251104 | 검사 날짜 (2025년 11월 4일) |
| **(0008,0030)** | TM | Study Time | 131601.000870 | 검사 시간 (13:16:01) |
| **(0008,0050)** | SH | Accession Number | (빈 값) | 접수 번호 (향후 사용 가능) |
| **(0008,0090)** | PN | Referring Physician's Name | (빈 값) | 의뢰 의사 이름 (향후 사용 가능) |
| **(0010,0030)** | DA | Patient's Birth Date | (빈 값) | 환자 생년월일 (향후 사용 가능) |
| **(0010,0040)** | CS | Patient's Sex | O | 성별 (O = Other/Object) |
| **(0020,0011)** | IS | Series Number | 1 | 시리즈 번호 |
| **(0020,0013)** | IS | Instance Number | 1 | 인스턴스 번호 |

### 중요 추가 사항

**1. Specific Character Set (0008,0005)**
- **의미**: 한글 등 다국어 지원을 위한 UTF-8 인코딩 설정
- **영향**: 한글 이름이 올바르게 표시되도록 함

**2. Study Date/Time (0008,0020, 0008,0030)**
- **의미**: DICOM 표준 필수 태그로, 검사 수행 날짜와 시간
- **영향**: PACS 시스템에서 검사 시간 기준 정렬 및 검색 가능

**3. Series/Instance Number (0020,0011, 0020,0013)**
- **의미**: 멀티 시리즈/멀티 이미지 환경에서 순서 관리
- **영향**: 여러 이미지를 순서대로 관리 가능

---

## 2. 제거된 태그 (1개)

| 태그 | VR | 이름 | 8월 값 | 제거 이유 |
|------|----|----|--------|-----------|
| **(0028,0008)** | IS | Number of Frames | 1 | 단일 프레임 이미지에서는 선택적 태그 |

**제거 영향**: 단일 프레임 이미지에서는 필수가 아니므로 제거해도 문제없음.

---

## 3. 값이 변경된 태그 (14개)

### 3.1 데이터 변경 (실제 검체 및 촬영 정보 변경)

| 태그 | 이름 | 8월 값 | 11월 값 | 변경 이유 |
|------|------|--------|---------|-----------|
| **(0010,0010)** | Patient's Name | Welding Plate | Regulating Wing | 다른 검체 |
| **(0010,0020)** | Patient ID | UT-12340 | F210 | 다른 검체 ID |
| **(0028,0010)** | Rows | 3720 | 4260 | 해상도 증가 |
| **(0028,0011)** | Columns | 3740 | 4260 | 해상도 증가 |

### 3.2 UID 변경 (새로운 인스턴스)

| 태그 | 이름 | 변경 내용 |
|------|------|-----------|
| **(0008,0018)** | SOP Instance UID | 새로운 고유 ID 생성 |
| **(0020,000D)** | Study Instance UID | 새로운 Study ID |
| **(0020,000E)** | Series Instance UID | 새로운 Series ID |

### 3.3 촬영 파라미터 변경

| 태그 | 이름 | 8월 값 | 11월 값 | 분석 |
|------|------|--------|---------|------|
| **(0018,0060)** | KVP | 80 kV | 0 | ⚠️ 값이 0으로 설정됨 (데이터 오류 가능성) |
| **(0018,1150)** | Exposure Time | 2000 ms | 0 | ⚠️ 값이 0으로 설정됨 (데이터 오류 가능성) |
| **(0018,1152)** | Exposure | 60 | 0 | ⚠️ 값이 0으로 설정됨 (데이터 오류 가능성) |

**⚠️ 주의**: 11월 버전에서 촬영 파라미터(KVP, Exposure Time, Exposure)가 모두 0으로 설정되어 있습니다. 이는:
- 실제 촬영 데이터가 입력되지 않았거나
- 테스트 데이터일 가능성
- XML 생성 시 기본값으로 설정되었을 가능성

### 3.4 날짜/시간 형식 변경

| 태그 | 이름 | 8월 값 | 11월 값 | 분석 |
|------|------|--------|---------|------|
| **(0008,0022)** | Acquisition Date | 20250717 (정상) | 6553518865535 | ⚠️ 비정상적인 값 (오버플로우 가능성) |
| **(0008,0032)** | Acquisition Time | 134625 (정상) | 497920000.000000 | ⚠️ 비정상적인 값 (오버플로우 가능성) |

**⚠️ 주의**: Acquisition Date/Time 값이 비정상적입니다. DICOM 표준 형식:
- Date: YYYYMMDD (예: 20250717)
- Time: HHMMSS.FFFFFF (예: 134625.000000)

### 3.5 형식 변경

| 태그 | 이름 | 8월 값 | 11월 값 | 분석 |
|------|------|--------|---------|------|
| **(0008,0008)** | Image Type | ['ORIGINAL', 'PRIMARY'] | ORIGINAL/PRIMARY | 리스트에서 슬래시 구분 문자열로 변경 |
| **(0028,0030)** | Pixel Spacing | [0.035, 0.035] | [3.5e-002, 3.5e-002] | 과학적 표기법 사용 (값은 동일) |

---

## 4. 값이 동일한 태그 (17개)

다음 태그들은 8월과 11월 버전에서 동일한 값을 유지합니다.

| 태그 | 이름 | 값 |
|------|------|----|
| (0008,0016) | SOP Class UID | 1.2.840.10008.5.1.4.1.1.1.1 |
| (0008,0070) | Manufacturer | TECHVALLEY |
| (0008,1070) | Operators' Name | Kim Jong Suk |
| (0008,1090) | Manufacturer's Model Name | TVX-IL600CT |
| (0018,1000) | Device Serial Number | IL600CT-240124 |
| (0018,1164) | Imager Pixel Spacing | [0.1, 0.1] |
| (0018,7004) | Detector Type | SCINTILLATOR |
| (0020,0010) | Study ID | TV-NDT-DR-001 |
| (0028,0002) | Samples per Pixel | 1 |
| (0028,0004) | Photometric Interpretation | MONOCHROME2 |
| (0028,0100) | Bits Allocated | 16 |
| (0028,0101) | Bits Stored | 16 |
| (0028,0102) | High Bit | 15 |
| (0028,0103) | Pixel Representation | 0 |
| (0028,0A04) | Pixel Spacing Calibration Description | 2.5 |
| (300A,0214) | Source Type | POINT |
| (300A,0226) | Source Isotope Name | Tube(COMET) |

---

## 5. XML 구조 변경사항

### 5.1 8월 XML 구조 (27개 태그)

```xml
<DicomMetadata>
  <DicomTag>
    <Tag>(0008,0016)</Tag><!-- SOP Class UID -->
    <Value>1.2.840.10008.5.1.4.1.1.1.1</Value>
  </DicomTag>
  <!-- ... 26개 태그 더 ... -->
</DicomMetadata>
```

**특징**:
- 최소한의 필수 태그만 포함
- 문자 인코딩 미지정
- Study Date/Time 미포함 (Acquisition Date/Time만 사용)

### 5.2 11월 XML 구조 (40개 태그)

```xml
<DicomMetadata>
  <DicomTag>
    <Tag>(0008,0005)</Tag><!-- Specific Character Set -->
    <Value>ISO_IR 192</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0008,0008)</Tag><!-- Image Type -->
    <Value>ORIGINAL/PRIMARY</Value>
  </DicomTag>
  <!-- ... 38개 태그 더 ... -->
</DicomMetadata>
```

**특징**:
- DICOM 표준 준수를 위한 추가 태그 포함
- UTF-8 문자 인코딩 명시
- Study Date/Time 추가
- Series/Instance Number 추가
- 빈 값 태그도 포함 (향후 확장 가능)

---

## 6. 권장 사항

### 6.1 데이터 품질 개선

**⚠️ 즉시 수정 필요**:

1. **Acquisition Date/Time 수정**
   ```xml
   <!-- 현재 (오류) -->
   <Tag>(0008,0022)</Tag><!-- Acquisition Date -->
   <Value>6553518865535</Value>
   
   <!-- 수정 필요 -->
   <Tag>(0008,0022)</Tag><!-- Acquisition Date -->
   <Value>20251104</Value>  <!-- YYYYMMDD 형식 -->
   ```

2. **촬영 파라미터 입력**
   ```xml
   <!-- 현재 (오류) -->
   <Tag>(0018,0060)</Tag><!-- KVP -->
   <Value>0</Value>
   
   <!-- 수정 필요 -->
   <Tag>(0018,0060)</Tag><!-- KVP -->
   <Value>80</Value>  <!-- 실제 촬영 전압 -->
   ```

### 6.2 XML 템플릿 개선

**11월 버전 기준 표준 XML 템플릿**:

```xml
<DicomMetadata>
  <!-- 문자 인코딩 (필수) -->
  <DicomTag>
    <Tag>(0008,0005)</Tag><!-- Specific Character Set -->
    <Value>ISO_IR 192</Value>
  </DicomTag>
  
  <!-- 이미지 타입 (필수) -->
  <DicomTag>
    <Tag>(0008,0008)</Tag><!-- Image Type -->
    <Value>ORIGINAL/PRIMARY</Value>
  </DicomTag>
  
  <!-- SOP Class/Instance UID (필수) -->
  <DicomTag>
    <Tag>(0008,0016)</Tag><!-- SOP Class UID -->
    <Value>1.2.840.10008.5.1.4.1.1.1.1</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0008,0018)</Tag><!-- SOP Instance UID -->
    <Value>[자동 생성 UID]</Value>
  </DicomTag>
  
  <!-- 검사 날짜/시간 (필수) -->
  <DicomTag>
    <Tag>(0008,0020)</Tag><!-- Study Date -->
    <Value>YYYYMMDD</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0008,0022)</Tag><!-- Acquisition Date -->
    <Value>YYYYMMDD</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0008,0030)</Tag><!-- Study Time -->
    <Value>HHMMSS.FFFFFF</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0008,0032)</Tag><!-- Acquisition Time -->
    <Value>HHMMSS.FFFFFF</Value>
  </DicomTag>
  
  <!-- 장비 정보 -->
  <DicomTag>
    <Tag>(0008,0070)</Tag><!-- Manufacturer -->
    <Value>TECHVALLEY</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0008,1070)</Tag><!-- Operators' Name -->
    <Value>[작업자 이름]</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0008,1090)</Tag><!-- Manufacturer's Model Name -->
    <Value>TVX-IL600CT</Value>
  </DicomTag>
  
  <!-- 환자/검체 정보 -->
  <DicomTag>
    <Tag>(0010,0010)</Tag><!-- Patient's Name -->
    <Value>[검체명]</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0010,0020)</Tag><!-- Patient ID -->
    <Value>[검체 ID]</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0010,0040)</Tag><!-- Patient's Sex -->
    <Value>O</Value>
  </DicomTag>
  
  <!-- 촬영 파라미터 -->
  <DicomTag>
    <Tag>(0018,0060)</Tag><!-- KVP -->
    <Value>[실제 전압값]</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0018,1000)</Tag><!-- Device Serial Number -->
    <Value>IL600CT-240124</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0018,1150)</Tag><!-- Exposure Time -->
    <Value>[실제 노출시간]</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0018,1152)</Tag><!-- Exposure -->
    <Value>[실제 노출량]</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0018,1164)</Tag><!-- Imager Pixel Spacing -->
    <Value>0.1</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0018,7004)</Tag><!-- Detector Type -->
    <Value>SCINTILLATOR</Value>
  </DicomTag>
  
  <!-- Study/Series 정보 -->
  <DicomTag>
    <Tag>(0020,000D)</Tag><!-- Study Instance UID -->
    <Value>[자동 생성 UID]</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0020,000E)</Tag><!-- Series Instance UID -->
    <Value>[자동 생성 UID]</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0020,0010)</Tag><!-- Study ID -->
    <Value>TV-NDT-DR-001</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0020,0011)</Tag><!-- Series Number -->
    <Value>1</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0020,0013)</Tag><!-- Instance Number -->
    <Value>1</Value>
  </DicomTag>
  
  <!-- 이미지 정보 -->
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
    <Value>[이미지 높이]</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0028,0011)</Tag><!-- Columns -->
    <Value>[이미지 너비]</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0028,0030)</Tag><!-- Pixel Spacing -->
    <Value>0.035</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0028,0100)</Tag><!-- Bits Allocated -->
    <Value>16</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0028,0101)</Tag><!-- Bits Stored -->
    <Value>16</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0028,0102)</Tag><!-- High Bit -->
    <Value>15</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0028,0103)</Tag><!-- Pixel Representation -->
    <Value>0</Value>
  </DicomTag>
  <DicomTag>
    <Tag>(0028,0A04)</Tag><!-- Pixel Spacing Calibration Description -->
    <Value>2.5</Value>
  </DicomTag>
  
  <!-- 선원 정보 -->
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

---

## 7. 결론

### 주요 개선 사항
1. ✅ DICOM 표준 준수도 향상 (32개 → 40개 태그)
2. ✅ UTF-8 문자 인코딩 지원 추가
3. ✅ Study Date/Time 추가로 PACS 호환성 향상
4. ✅ Series/Instance Number 추가로 멀티 이미지 관리 가능

### 해결 필요 사항
1. ⚠️ Acquisition Date/Time 값 오류 수정 필요
2. ⚠️ 촬영 파라미터(KVP, Exposure Time, Exposure) 실제 값 입력 필요
3. ⚠️ 데이터 검증 프로세스 추가 권장

### XML 구조 분석 결론
11월 버전의 XML 구조는 8월 버전보다 **DICOM 표준에 더 가까워졌으며**, 추가된 태그들은 대부분 **PACS 시스템 호환성**과 **데이터 관리**를 위한 필수 태그들입니다. 다만, 일부 데이터 값의 오류를 수정하면 완전한 표준 준수가 가능합니다.
