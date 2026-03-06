# Cursor 프롬프트 가이드 - DCM Creator 개발

## 📋 개요

Cursor AI를 효과적으로 활용하여 DCM Creator를 개발하기 위한 프롬프트 가이드입니다.

---

## 🎯 Phase별 프롬프트

### Phase 1: XML Parser 구현

#### 1-1. XMLParser 클래스 기본 구조

**Cursor Chat (Ctrl+L)**:
```
src/xml_parser.py 파일에 XMLParser 클래스를 구현해줘.

요구사항:
1. XML 파일에서 DICOM 태그를 파싱하는 parse() 메서드
   - 입력: xml_file (str)
   - 출력: Dict[int, str] (태그 hex 값 -> 문자열 값)
   - 태그 형식: (0008,0016) -> 0x00080016으로 변환
   
2. XML 구조를 검증하는 validate_structure() 메서드
   - 루트 태그가 <DicomMetadata>인지 확인
   - 닫는 태그 </DicomMetadata> 존재 확인
   
3. 제외할 값들:
   - 빈 문자열
   - "NONE" (대소문자 무관)
   - "FALSE" (대소문자 무관)

4. 코딩 스타일:
   - Type hints 사용
   - Google 스타일 docstring
   - 오류 처리 포함

예시 XML:
<DicomMetadata>
  <DicomTag>
    <Tag>(0008,0016)</Tag>
    <Value>1.2.840.10008.5.1.4.1.1.1.1</Value>
  </DicomTag>
</DicomMetadata>
```

#### 1-2. 단위 테스트 작성

**Cursor Chat**:
```
tests/test_xml_parser.py 파일에 XMLParser 클래스의 단위 테스트를 작성해줘.

테스트 케이스:
1. test_parse_valid_xml: 정상적인 XML 파싱
2. test_parse_invalid_xml: 잘못된 XML 형식
3. test_parse_missing_closing_tag: 닫는 태그 누락
4. test_parse_empty_values: 빈 값 제외 확인
5. test_parse_none_values: NONE 값 제외 확인
6. test_parse_false_values: FALSE 값 제외 확인

pytest 사용, fixture로 샘플 XML 파일 준비
```

---

### Phase 2: Pavel Validator 구현

#### 2-1. PavelValidator 클래스

**Cursor Chat**:
```
src/validator.py 파일에 PavelValidator 클래스를 구현해줘.

Pavel 검증 기준 (180_500_N_8F.xml 표준):

1. check_series_uid(uid: str) -> bool
   - Series Instance UID에 '.S'가 포함되어 있으면 False
   - 예: "1.2.3.4.5.S" -> False, "1.2.3.4.5" -> True

2. check_detector_type(detector_type: str) -> bool
   - 모두 대문자여야 함
   - 예: "SCINTILLATOR" -> True, "Scintillator" -> False

3. check_acquisition_date(date: str) -> bool
   - YYYYMMDD 형식 (정규식: ^\d{8}$)
   - 예: "20250717" -> True, "2025717" -> False

4. check_image_type(image_type: str) -> bool
   - 두 요소를 포함해야 함 (\ 또는 / 구분자)
   - 예: "ORIGINAL\PRIMARY" -> True, "ORIGINAL" -> False

5. check_photometric_interpretation(photometric: str) -> bool
   - "MONOCHROME2" 철자 확인 (MONOCROME2는 오류)
   - 예: "MONOCHROME2" -> True, "MONOCROME2" -> False

6. check_exposure_current(exposure: str) -> bool
   - 정수여야 함 (소수점 없음)
   - 예: "60" -> True, "60.1" -> False

ValidationError 클래스도 함께 구현:
- tag: str (태그)
- message: str (오류 메시지)
- severity: str ('error' 또는 'warning')

validate(tags: Dict[int, str]) -> Tuple[List[ValidationError], List[ValidationError]]
메서드로 모든 검증 수행, (errors, warnings) 반환
```

#### 2-2. Validator 테스트

**Cursor Chat**:
```
tests/test_validator.py에 PavelValidator의 모든 검증 메서드에 대한 테스트를 작성해줘.

각 메서드당 최소 2개 테스트 (성공/실패 케이스)
pytest parametrize 사용해서 여러 케이스 한 번에 테스트
```

---

### Phase 3: DICOM Builder 구현

#### 3-1. DICOMBuilder 클래스

**Cursor Chat**:
```
src/dicom_builder.py 파일에 DICOMBuilder 클래스를 구현해줘.

요구사항:
1. __init__(tags: Dict[int, str], pixel_data: bytes)
   - 태그와 픽셀 데이터 저장

2. build() -> pydicom.Dataset
   - FileMetaDataset 생성
     - MediaStorageSOPClassUID: 1.2.840.10008.5.1.4.1.1.1.1
     - TransferSyntaxUID: ExplicitVRLittleEndian
   - FileDataset 생성 (preamble: 128 bytes NULL)
   - 모든 태그를 Dataset에 추가
   - 특수 처리:
     - Image Type: 문자열 -> 리스트 (\ 또는 / 구분)
     - Series UID: .S 제거
     - Exposure Current: 정수 변환
   - PixelData 추가

3. save(output_file: str)
   - DICOM 파일로 저장

pydicom 라이브러리 사용
Type hints, docstring 포함
```

#### 3-2. Builder 테스트

**Cursor Composer (Ctrl+Shift+I)**:
```
tests/test_dicom_builder.py와 data/samples/test_sample.xml을 생성해줘.

test_dicom_builder.py:
- test_build_dataset: Dataset 생성 테스트
- test_save_dicom: 파일 저장 테스트
- test_pixel_data_size: 픽셀 데이터 크기 검증

test_sample.xml:
- 최소한의 필수 태그만 포함
- 3x3 이미지 (18 bytes)
```

---

### Phase 4: DCMCreator 메인 클래스

#### 4-1. DCMCreator 통합

**Cursor Chat**:
```
src/dcm_creator.py 파일에 DCMCreator 클래스를 구현해줘.

요구사항:
1. __init__(validate: bool = True)
   - XMLParser, PavelValidator, DICOMBuilder 인스턴스 생성
   
2. create(xml_file: str, raw_file: str, output_file: str) -> bool
   단계별 처리:
   [1/5] XML 파싱
   [2/5] Pavel 검증 (validate=True인 경우)
   [3/5] RAW 파일 읽기
   [4/5] DICOM Dataset 생성
   [5/5] DICOM 파일 저장
   
   각 단계마다 진행 상황 출력
   오류 발생 시 상세한 메시지와 함께 False 반환
   성공 시 True 반환

3. validate_only(xml_file: str) -> Tuple[List[ValidationError], List[ValidationError]]
   - XML 검증만 수행
   - (errors, warnings) 반환

로깅 추가 (logging 모듈)
```

---

### Phase 5: CLI 구현

#### 5-1. Click 기반 CLI

**Cursor Chat**:
```
src/cli.py 파일에 Click 기반 CLI를 구현해줘.

명령어:
1. create <xml_file> <raw_file> <output_file>
   옵션:
   --validate-only: 검증만 수행
   --skip-validation: 검증 건너뛰기
   --verbose: 상세 로그 출력
   --report <file>: 검증 리포트 JSON 저장

2. validate <xml_file>
   XML 검증만 수행, 결과를 표 형식으로 출력

3. template <output_xml>
   옵션:
   --patient-name <name>
   --patient-id <id>
   --operator <name>
   --rows <int>
   --columns <int>
   표준 XML 템플릿 생성

4. batch <input_dir> <output_dir>
   옵션:
   --pattern <glob>: 파일 패턴 (기본: *.xml)
   디렉토리 내 모든 XML+RAW 파일 일괄 변환

각 명령어에 help 메시지 추가
오류 처리 및 사용자 친화적인 메시지
```

#### 5-2. CLI 테스트

**Cursor Chat**:
```
tests/test_cli.py에 CLI 테스트를 작성해줘.

click.testing.CliRunner 사용
각 명령어별 테스트:
- test_create_command
- test_validate_command
- test_template_command
- test_batch_command
```

---

## 💡 고급 프롬프트 기법

### 1. 여러 파일 동시 수정

**Cursor Composer (Ctrl+Shift+I)**:
```
src/xml_parser.py, src/validator.py, src/dicom_builder.py, src/dcm_creator.py 파일에
로깅 기능을 추가해줘.

요구사항:
- logging 모듈 사용
- 각 클래스마다 logger 인스턴스 생성
- 주요 단계마다 INFO 레벨 로그
- 오류 발생 시 ERROR 레벨 로그
- 경고 발생 시 WARNING 레벨 로그

로그 포맷: "[클래스명] 메시지"
예: "[XMLParser] XML 파일 파싱 중: sample.xml"
```

### 2. 리팩토링

**Cursor Chat**:
```
src/validator.py의 PavelValidator 클래스를 리팩토링해줘.

개선 사항:
1. 각 검증 규칙을 별도의 Validator 클래스로 분리
   - SeriesUIDValidator
   - DetectorTypeValidator
   - AcquisitionDateValidator
   등

2. 공통 인터페이스 정의
   class BaseValidator(ABC):
       @abstractmethod
       def validate(self, value: str) -> ValidationResult

3. PavelValidator는 모든 Validator를 조합하는 Composite 패턴 사용

4. 각 Validator는 독립적으로 테스트 가능

기존 API는 유지 (하위 호환성)
```

### 3. 문서 생성

**Cursor Chat**:
```
docs/API.md 파일을 생성해줘.

내용:
1. 각 클래스의 public API 문서
2. 메서드 시그니처, 파라미터, 반환값
3. 사용 예시 코드
4. 주의사항

Markdown 형식, 코드 블록 포함
```

---

## 🎨 프롬프트 템플릿

### 클래스 구현 템플릿

```
[파일명] 파일에 [클래스명] 클래스를 구현해줘.

요구사항:
1. [메서드1 설명]
   - 입력: [타입]
   - 출력: [타입]
   - 동작: [설명]

2. [메서드2 설명]
   ...

코딩 스타일:
- Type hints 필수
- Google 스타일 docstring
- 오류 처리 포함
- 로깅 추가

참고:
[관련 파일이나 예시]
```

### 테스트 작성 템플릿

```
tests/[테스트 파일명]에 [클래스명]의 단위 테스트를 작성해줘.

테스트 케이스:
1. test_[케이스1]: [설명]
2. test_[케이스2]: [설명]
...

요구사항:
- pytest 사용
- fixture로 샘플 데이터 준비
- parametrize로 여러 케이스 테스트
- 커버리지 80% 이상
```

### 리팩토링 템플릿

```
[파일명]의 [클래스/함수명]을 리팩토링해줘.

개선 사항:
1. [개선1]
2. [개선2]
...

제약사항:
- 기존 API 유지 (하위 호환성)
- 테스트 통과 유지
- 성능 저하 없음
```

---

## 🚨 주의사항

### 좋은 프롬프트

✅ **구체적**
```
"check_acquisition_date 메서드를 구현해줘.
입력: 날짜 문자열
검증: YYYYMMDD 형식 (정규식 사용)
반환: bool
예시: '20250717' -> True, '2025717' -> False"
```

✅ **맥락 제공**
```
"Pavel 검증 기준에 따라 Series Instance UID를 검증하는 메서드를 구현해줘.
Pavel은 UID 끝에 '.S'가 붙으면 안 된다고 했어.
180_500_N_8F.xml을 참고해."
```

✅ **예시 포함**
```
"Image Type 검증 메서드를 구현해줘.
올바른 예시: 'ORIGINAL\PRIMARY', 'DERIVED\SECONDARY'
잘못된 예시: 'ORIGINAL', 'PRIMARY'"
```

### 나쁜 프롬프트

❌ **너무 모호함**
```
"날짜 체크하는 함수 만들어줘"
```

❌ **맥락 없음**
```
"검증 함수 만들어줘"
```

❌ **예시 없음**
```
"올바른 형식인지 확인해줘"
```

---

## 📚 참고 프롬프트 모음

### 디버깅

```
src/xml_parser.py의 parse() 메서드에서 오류가 발생해.
오류 메시지: [오류 메시지 붙여넣기]

입력 XML:
[XML 내용 붙여넣기]

원인을 찾고 수정해줘.
```

### 성능 개선

```
src/dicom_builder.py의 build() 메서드가 너무 느려.
프로파일링 결과: [결과 붙여넣기]

성능을 개선해줘. 특히:
1. 불필요한 반복문 제거
2. 메모리 사용량 최적화
3. 캐싱 추가
```

### 문서화

```
src/dcm_creator.py의 모든 public 메서드에
Google 스타일 docstring을 추가해줘.

포함 내용:
- 메서드 설명
- Args: 파라미터 설명
- Returns: 반환값 설명
- Raises: 발생 가능한 예외
- Example: 사용 예시
```

---

## 🎯 실전 예시

### 예시 1: XML Parser 구현

**프롬프트**:
```
src/xml_parser.py 파일을 생성하고 XMLParser 클래스를 구현해줘.

클래스 구조:
class XMLParser:
    def parse(self, xml_file: str) -> Dict[int, str]:
        """XML 파일에서 DICOM 태그를 파싱
        
        Args:
            xml_file: XML 파일 경로
            
        Returns:
            태그 hex 값 -> 문자열 값 딕셔너리
            예: {0x00080016: "1.2.840.10008.5.1.4.1.1.1.1"}
            
        Raises:
            FileNotFoundError: 파일이 없을 때
            ValueError: XML 형식 오류
        """
        pass
    
    def validate_structure(self, xml_file: str) -> bool:
        """XML 구조 검증"""
        pass

구현 세부사항:
1. xml.etree.ElementTree 사용
2. 루트 태그 <DicomMetadata> 확인
3. 각 <DicomTag> 요소에서 <Tag>와 <Value> 추출
4. 태그 형식 변환: "(0008,0016)" -> 0x00080016
5. 빈 값, "NONE", "FALSE" 제외
6. 오류 처리 및 로깅 포함

테스트 케이스도 함께 작성해줘 (tests/test_xml_parser.py)
```

**Cursor 응답**: (코드 생성)

**후속 프롬프트**:
```
좋아! 이제 로깅을 추가해줘.
- logging 모듈 사용
- logger 이름: "XMLParser"
- parse() 시작 시 INFO: "XML 파일 파싱 중: {xml_file}"
- 태그 발견 시 DEBUG: "{len(tags)}개의 태그 발견"
- 오류 발생 시 ERROR: "XML 파싱 오류: {error}"
```

### 예시 2: 전체 통합

**Cursor Composer (Ctrl+Shift+I)**:
```
src/xml_parser.py, src/validator.py, src/dicom_builder.py, src/dcm_creator.py, src/cli.py
파일들을 수정해서 전체 시스템을 통합해줘.

요구사항:
1. DCMCreator가 모든 컴포넌트를 조합
2. CLI에서 DCMCreator 사용
3. 각 단계마다 진행 상황 출력
4. 오류 발생 시 상세한 메시지
5. 성공 시 요약 정보 출력

출력 예시:
================================================================================
Techvalley DCM Creator - Pavel 검증 기준 준수
================================================================================
[1/5] XML 파일 파싱 중: input.xml
  -> 27개의 유효한 DICOM 태그 발견
[2/5] Pavel 검증 기준에 따른 태그 검증 중...
  ✅ 모든 검증 통과
[3/5] RAW 파일 읽기 중: input.raw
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

이 가이드를 참고하여 Cursor에서 효과적으로 개발하세요!
