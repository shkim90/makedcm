# XML과 RAW 파일로 DICOM 파일 생성하기

## 빠른 시작

### 1. 필수 라이브러리 설치
```bash
pip install pydicom
```

### 2. 스크립트 실행
```bash
python3 create_dcm_from_xml_raw.py <xml_file> <raw_file> <output_dcm>
```

### 3. 예시
```bash
python3 create_dcm_from_xml_raw.py 250808_DICONDE.xml 250808_DICONDE.raw output.dcm
```

---

## 파일 구조

### 입력 파일

1. **XML 파일** (`250808_DICONDE.xml`)
   - DICOM 메타데이터를 포함
   - 태그 형식: `(그룹,요소)` 예: `(0008,0016)`
   - 환자 정보, 장비 정보, 촬영 파라미터 등 포함

2. **RAW 파일** (`250808_DICONDE.raw`)
   - 순수 픽셀 데이터 (바이너리)
   - 크기: Rows × Columns × (Bits Allocated / 8) bytes
   - 이 예시: 3720 × 3740 × 2 = 27,825,600 bytes

### 출력 파일

- **DCM 파일** (`output.dcm`)
  - 표준 DICOM 형식
  - 메타데이터 + 픽셀 데이터 포함
  - DICOM 뷰어에서 열람 가능

---

## 주요 기능

✓ XML에서 DICOM 태그 자동 파싱  
✓ RAW 픽셀 데이터 읽기  
✓ 표준 DICOM 파일 생성  
✓ Transfer Syntax: Explicit VR Little Endian  
✓ 원본 DCM과 픽셀 데이터 완전 일치 검증 완료

---

## 상세 문서

자세한 구조 분석 및 기술 문서는 `DCM_파일_생성_구조_분석.md`를 참조하세요.

---

## 문제 해결

### XML 파싱 오류
- XML 파일이 `<DicomMetadata>`로 시작하고 `</DicomMetadata>`로 끝나는지 확인
- XML 형식이 올바른지 확인

### 픽셀 데이터 크기 불일치
- RAW 파일 크기 = Rows × Columns × (Bits Allocated / 8)
- XML의 Rows, Columns, Bits Allocated 값 확인

### pydicom 설치 오류
```bash
sudo pip3 install pydicom
```

---

## 라이선스

이 스크립트는 교육 및 연구 목적으로 자유롭게 사용할 수 있습니다.
