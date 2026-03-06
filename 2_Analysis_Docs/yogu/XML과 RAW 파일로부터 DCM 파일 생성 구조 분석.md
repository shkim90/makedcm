# XML과 RAW 파일로부터 DCM 파일 생성 구조 분석

## 개요

이 문서는 XML 메타데이터 파일과 RAW 픽셀 데이터 파일로부터 DICOM (DCM) 파일을 생성하는 구조와 방법을 설명합니다.

---

## 파일 구조 분석

### 1. XML 파일 (250808_DICONDE.xml)

XML 파일은 DICOM 메타데이터를 구조화된 형식으로 저장합니다.

**구조:**
```xml
<DicomMetadata>
  <DicomTag>
    <Tag>(0008,0016)</Tag><!-- SOP Class UID -->
    <Value>1.2.840.10008.5.1.4.1.1.1.1</Value>
  </DicomTag>
  <!-- 추가 태그들... -->
</DicomMetadata>
```

**주요 포함 정보:**
- **환자/검체 정보**: Patient Name, Patient ID
- **장비 정보**: Manufacturer, Model Name, Device Serial Number
- **촬영 파라미터**: KVP, Exposure Time, Exposure Current
- **이미지 정보**: Rows, Columns, Bits Allocated, Pixel Spacing
- **Study/Series 정보**: Study Instance UID, Series Instance UID, Study ID
- **기타 DICOM 표준 태그들**

**태그 형식:**
- 태그는 `(그룹,요소)` 형식으로 표현됩니다 (예: `(0008,0016)`)
- 각 태그는 16진수 값으로 구성됩니다
- 주석으로 태그의 의미가 설명되어 있습니다

### 2. RAW 파일 (250808_DICONDE.raw)

RAW 파일은 순수 픽셀 데이터를 바이너리 형식으로 저장합니다.

**특징:**
- **파일 크기**: 27,825,600 bytes
- **계산**: 3720 (Rows) × 3740 (Columns) × 2 (Bytes per pixel) = 27,825,600 bytes
- **픽셀 형식**: 16-bit unsigned integer (Bits Allocated: 16)
- **바이트 순서**: Little Endian
- **압축**: 없음 (Raw 데이터)

### 3. DCM 파일 (output_250808.dcm)

DCM 파일은 DICOM 표준 형식으로, 메타데이터와 픽셀 데이터를 하나의 파일에 포함합니다.

**구조:**
1. **Preamble** (128 bytes): NULL 바이트로 채워진 헤더
2. **DICOM Prefix** (4 bytes): "DICM" 문자열
3. **File Meta Information**: Transfer Syntax, SOP Class UID 등
4. **Dataset**: 모든 DICOM 태그와 값
5. **Pixel Data**: 이미지 픽셀 데이터

---

## DCM 파일 생성 프로세스

### 단계별 과정

#### 1단계: XML 파싱
```python
import xml.etree.ElementTree as ET

tree = ET.parse(xml_file)
root = tree.getroot()

tags = {}
for dicom_tag in root.findall('DicomTag'):
    tag_str = dicom_tag.find('Tag').text  # (0008,0016)
    value_str = dicom_tag.find('Value').text
    
    # 태그를 16진수로 변환
    tag_hex = int(tag_str.replace('(', '').replace(')', '').replace(',', ''), 16)
    tags[tag_hex] = value_str
```

#### 2단계: RAW 파일 읽기
```python
with open(raw_file, 'rb') as f:
    pixel_data = f.read()
```

#### 3단계: DICOM Dataset 생성
```python
import pydicom
from pydicom.dataset import FileDataset, FileMetaDataset
from pydicom.uid import ExplicitVRLittleEndian

# File Meta Information 생성
file_meta = FileMetaDataset()
file_meta.MediaStorageSOPClassUID = "1.2.840.10008.5.1.4.1.1.1.1"
file_meta.MediaStorageSOPInstanceUID = pydicom.uid.generate_uid()
file_meta.TransferSyntaxUID = ExplicitVRLittleEndian
file_meta.ImplementationClassUID = pydicom.uid.generate_uid()

# Dataset 생성
ds = FileDataset(output_file, {}, file_meta=file_meta, preamble=b"\0" * 128)
ds.is_little_endian = True
ds.is_implicit_VR = False
```

#### 4단계: 태그 설정
```python
# XML에서 읽은 값들을 Dataset에 추가
ds.PatientName = tags.get(0x00100010)
ds.PatientID = tags.get(0x00100020)
ds.Rows = int(tags.get(0x00280010))
ds.Columns = int(tags.get(0x00280011))
ds.BitsAllocated = int(tags.get(0x00280100))
# ... 기타 태그들
```

#### 5단계: 픽셀 데이터 추가
```python
ds.PixelData = pixel_data
```

#### 6단계: DICOM 파일 저장
```python
ds.save_as(output_file, write_like_original=False)
```

---

## 주요 DICOM 태그 매핑

| 태그 | 이름 | 설명 | 예시 값 |
|------|------|------|---------|
| (0008,0008) | Image Type | 이미지 유형 | ORIGINAL\PRIMARY |
| (0008,0016) | SOP Class UID | DICOM 객체 클래스 | 1.2.840.10008.5.1.4.1.1.1.1 |
| (0008,0018) | SOP Instance UID | 고유 인스턴스 ID | 1.2.392.200036... |
| (0008,0022) | Acquisition Date | 촬영 날짜 | 20250717 |
| (0008,0032) | Acquisition Time | 촬영 시간 | 134625 |
| (0008,0070) | Manufacturer | 제조사 | TECHVALLEY |
| (0008,1070) | Operators' Name | 작업자 이름 | Kim Jong Suk |
| (0008,1090) | Manufacturer's Model Name | 모델명 | TVX-IL600CT |
| (0010,0010) | Patient's Name | 환자/검체명 | Welding Plate |
| (0010,0020) | Patient ID | 환자/검체 ID | UT-12340 |
| (0018,0060) | KVP | 관전압 (kV) | 80 |
| (0018,1000) | Device Serial Number | 장비 시리얼 번호 | IL600CT-240124 |
| (0018,1150) | Exposure Time | 노출 시간 (ms) | 2000 |
| (0018,1152) | Exposure | 노출량 | 60 |
| (0018,1164) | Imager Pixel Spacing | 이미저 픽셀 간격 (mm) | 0.1 |
| (0018,7004) | Detector Type | 검출기 유형 | SCINTILLATOR |
| (0020,000D) | Study Instance UID | Study 고유 ID | 1.2.392.200036... |
| (0020,000E) | Series Instance UID | Series 고유 ID | 1.2.392.200036... |
| (0020,0010) | Study ID | Study 식별자 | TV-NDT-DR-001 |
| (0028,0002) | Samples per Pixel | 픽셀당 샘플 수 | 1 |
| (0028,0004) | Photometric Interpretation | 광도 해석 | MONOCHROME2 |
| (0028,0008) | Number of Frames | 프레임 수 | 1 |
| (0028,0010) | Rows | 행 수 | 3720 |
| (0028,0011) | Columns | 열 수 | 3740 |
| (0028,0030) | Pixel Spacing | 픽셀 간격 (mm) | 0.035 |
| (0028,0100) | Bits Allocated | 할당된 비트 수 | 16 |
| (0028,0101) | Bits Stored | 저장된 비트 수 | 16 |
| (0028,0102) | High Bit | 최상위 비트 | 15 |
| (0028,0103) | Pixel Representation | 픽셀 표현 | 0 (unsigned) |
| (0028,0A04) | Pixel Spacing Calibration Description | 픽셀 간격 보정 설명 | 2.5 |
| (300A,0214) | Source Type | 선원 유형 | POINT |
| (300A,0226) | Source Isotope Name | 선원 동위원소 이름 | Tube(COMET) |

---

## 검증 결과

생성된 DCM 파일과 원본 DCM 파일을 비교한 결과:

| 항목 | 원본 DCM | 생성된 DCM | 일치 여부 |
|------|----------|------------|-----------|
| 파일 크기 | 27,826,596 bytes | 27,826,596 bytes | ✓ |
| 이미지 크기 | 3720 × 3740 | 3720 × 3740 | ✓ |
| Pixel Data 크기 | 27,825,600 bytes | 27,825,600 bytes | ✓ |
| Pixel Data 내용 | - | - | ✓ (완전 일치) |
| Patient Name | Welding Plate | Welding Plate | ✓ |
| Study ID | TV-NDT-DR-001 | TV-NDT-DR-001 | ✓ |

**결론**: XML과 RAW 파일로부터 생성한 DCM 파일이 원본과 픽셀 데이터까지 완벽하게 일치합니다.

---

## 사용 방법

### 필수 라이브러리 설치
```bash
pip install pydicom
```

### 스크립트 실행
```bash
python3 create_dcm_from_xml_raw.py <xml_file> <raw_file> <output_dcm>
```

### 예시
```bash
python3 create_dcm_from_xml_raw.py 250808_DICONDE.xml 250808_DICONDE.raw output.dcm
```

### 출력 예시
```
================================================================================
XML과 RAW 파일로부터 DICOM 파일 생성
================================================================================
XML 파일 파싱 중: 250808_DICONDE.xml
  -> 27개의 DICOM 태그 발견

RAW 파일 읽기 중: 250808_DICONDE.raw
  -> 27825600 bytes 읽음

이미지 정보:
  - 크기: 3720 x 3740
  - Bits Allocated: 16
  - 예상 픽셀 데이터 크기: 27825600 bytes

DICOM Dataset 생성 중...

DICOM 파일 저장 중: output.dcm
  -> 저장 완료!

================================================================================
생성 완료!
================================================================================

생성된 파일: output.dcm
파일 크기: 27826596 bytes
```

---

## 기술적 세부사항

### Transfer Syntax
- **사용된 Transfer Syntax**: Explicit VR Little Endian (1.2.840.10008.1.2.1)
- **특징**: 
  - VR (Value Representation)이 명시적으로 포함됨
  - Little Endian 바이트 순서
  - 압축 없음

### Pixel Data 형식
- **데이터 타입**: 16-bit unsigned integer
- **바이트 순서**: Little Endian
- **Photometric Interpretation**: MONOCHROME2 (높은 값 = 밝음)
- **샘플 수**: 1 (그레이스케일)

### SOP Class
- **SOP Class UID**: 1.2.840.10008.5.1.4.1.1.1.1
- **의미**: Digital X-Ray Image Storage - For Presentation
- **용도**: 비파괴 검사(NDT) 또는 의료 영상

---

## 주의사항

1. **XML 파일 형식**: XML 파일은 올바른 형식이어야 하며, 루트 태그 `<DicomMetadata>`로 시작하고 `</DicomMetadata>`로 끝나야 합니다.

2. **RAW 파일 크기**: RAW 파일의 크기는 `Rows × Columns × (Bits Allocated / 8)`과 정확히 일치해야 합니다.

3. **필수 태그**: DICOM 표준에 따라 일부 태그는 필수입니다. 최소한 다음 태그들이 포함되어야 합니다:
   - SOP Class UID
   - SOP Instance UID
   - Study Instance UID
   - Series Instance UID
   - Rows, Columns
   - Bits Allocated, Bits Stored
   - Photometric Interpretation

4. **UID 생성**: 새로운 DICOM 파일을 생성할 때는 고유한 UID를 생성해야 합니다.

---

## 응용 분야

이 방법은 다음과 같은 경우에 유용합니다:

- **비파괴 검사(NDT)**: 용접 검사, 재료 검사 등의 X-ray 이미지를 DICOM 형식으로 저장
- **의료 영상**: CT, DR, CR 등의 의료 영상 데이터 변환
- **데이터 마이그레이션**: 레거시 시스템의 이미지 데이터를 DICOM 표준으로 변환
- **커스텀 DICOM 생성**: 특정 장비나 소프트웨어에서 생성된 데이터를 DICOM으로 변환

---

## 참고 자료

- [DICOM Standard](https://www.dicomstandard.org/)
- [pydicom Documentation](https://pydicom.github.io/)
- [DICOM Tags Browser](https://dicom.innolitics.com/ciods)
