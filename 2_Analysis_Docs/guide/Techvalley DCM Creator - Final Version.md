# Techvalley DCM Creator - Final Version

## 📋 프로젝트 개요

Pavel Zaytsev 검증 기준을 준수하는 XML to DICOM 변환 스크립트입니다.

**작성**: 2026년 2월  
**기준**: Pavel Zaytsev 검증 표준 (180_500_N_8F.xml)  
**프로젝트 기간**: 2025년 8월 1일 - 8일 (Pavel 검증)

---

## 🚀 빠른 시작

### 1. 설치

```bash
pip install pydicom
```

### 2. 실행

```bash
python3 dcm_creator_final.py <xml_file> <raw_file> <output_dcm>
```

### 3. 예시

```bash
python3 dcm_creator_final.py sample.xml sample.raw output.dcm
```

---

## ✅ 주요 기능

### Pavel 검증 기준 자동 체크

- ✅ Series Instance UID `.S` 자동 제거
- ✅ Detector Type 대문자 확인
- ✅ Acquisition Date YYYYMMDD 형식 확인
- ✅ Image Type 두 요소 확인
- ✅ Photometric Interpretation 철자 확인
- ✅ Exposure Current 정수 변환
- ✅ 빈 값/NONE/FALSE 자동 제거

### 자동 처리

- UID 자동 생성
- RAW 파일 크기 검증
- 형식 자동 변환
- 상세한 오류 메시지

---

## 📁 파일 구성

```
DCM_Creator_Final/
├── README.md                              # 이 파일
├── dcm_creator_final.py                   # 메인 스크립트
├── DCM_Creator_최종_사용_가이드.md          # 상세 사용 가이드
└── Techvalley_DCM_최종_요구사항_정리.md     # 전체 요구사항 문서
```

---

## 📖 문서

### 1. DCM_Creator_최종_사용_가이드.md
- 빠른 시작 가이드
- XML 작성 가이드
- 올바른/잘못된 예시
- 문제 해결 방법

### 2. Techvalley_DCM_최종_요구사항_정리.md
- 프로젝트 배경
- Pavel 검증 기준 상세
- 최종 XML 구조
- 태그 관리 전략
- 폴더 구조 권장사항
- 개발 우선순위

---

## 🎯 Pavel 검증 기준

Pavel Zaytsev의 10여 가지 오류 수정 기준:

1. Series Instance UID에 `.S` 제거
2. Detector Type 대문자 사용 (`SCINTILLATOR`)
3. 날짜 형식 YYYYMMDD (예: `20250717`)
4. Image Type 두 요소 (`ORIGINAL\PRIMARY`)
5. Photometric 철자 (`MONOCHROME2`)
6. Rows/Columns 순서 확인
7. Pixel Spacing mm 단위 (예: `0.035`)
8. Exposure Current 정수 (예: `60`)
9. Boolean 값 `FALSE` 제거
10. `NONE` 값 제거

---

## 🏗️ 시스템 구조

### 태그 관리 (총 16개)

- **하드코딩 (13개)**: 장비 정보, 고정 파라미터
- **동적 입력 (3개)**: 환자명, 환자ID, 작업자명
- **자동 생성**: UID, 날짜/시간, 이미지 크기

### 폴더 구조

```
\날짜\바코드_시리얼_샷번호\
  ├── [바코드]_[시리얼]_[샷번호].raw
  ├── [바코드]_[시리얼]_[샷번호].xml
  └── [바코드]_[시리얼]_[샷번호].dcm
```

---

## 🔧 사용 예시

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
```

---

## 📚 참고 자료

### 프로젝트 문서
- **#TechvalleyXML파일상세비교분석.doc** - Pavel 검증 상세
- **2026_테크밸리.doc** - 2월 11일 미팅 내용

### 표준 문서
- [DICOM Standard](https://www.dicomstandard.org/)
- [DICONDE Standard](https://www.astm.org/e2339-15r20.html)
- [pydicom Documentation](https://pydicom.github.io/)

---

## 👥 프로젝트 팀

- **Pavel Zaytsev**: DICOM/DICONDE 검증 전문가
- **YOONK MIN**: 프로젝트 담당
- **Techvalley**: 장비 제조사

---

## 📝 라이선스

이 스크립트는 Techvalley 프로젝트를 위해 작성되었습니다.

**Version**: Final (2026.02)  
**Status**: Pavel 검증 완료 ✅
