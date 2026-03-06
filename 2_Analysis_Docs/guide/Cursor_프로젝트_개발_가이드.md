# Techvalley DCM Creator - Cursor 프로젝트 개발 가이드

## 📋 프로젝트 개요

**목표**: 180_500_N_8F.xml을 표준으로 하는 CLI 기반 DCM 생성 도구 개발

**1차 목표**: XML + RAW → DCM 변환 CLI 도구  
**2차 목표**: GUI 버전 (향후)  
**3차 목표**: SDK 통합 (향후)

---

## 🚀 Cursor로 프로젝트 시작하기

### Step 1: 프로젝트 폴더 생성

```bash
# 프로젝트 폴더 생성
mkdir techvalley-dcm-creator
cd techvalley-dcm-creator

# Git 초기화
git init

# Python 가상환경 생성
python -m venv venv
source venv/bin/activate  # Windows: venv\Scripts\activate

# 기본 패키지 설치
pip install pydicom
pip freeze > requirements.txt
```

### Step 2: 프로젝트 구조 생성

```
techvalley-dcm-creator/
├── .gitignore
├── README.md
├── requirements.txt
├── setup.py
├── src/
│   ├── __init__.py
│   ├── dcm_creator.py          # 메인 로직
│   ├── xml_parser.py            # XML 파싱
│   ├── validator.py             # Pavel 검증 로직
│   ├── dicom_builder.py         # DICOM 생성
│   └── cli.py                   # CLI 인터페이스
├── tests/
│   ├── __init__.py
│   ├── test_xml_parser.py
│   ├── test_validator.py
│   └── test_dicom_builder.py
├── data/
│   ├── samples/                 # 샘플 파일
│   │   ├── 180_500_N_8F.xml    # Pavel 검증 표준
│   │   └── sample.raw
│   └── templates/               # XML 템플릿
│       └── standard_template.xml
├── docs/
│   ├── API.md
│   ├── DEVELOPMENT.md
│   └── PAVEL_VALIDATION.md
└── scripts/
    ├── build.sh
    └── test.sh
```

### Step 3: Cursor에서 프로젝트 열기

1. Cursor 실행
2. `File` > `Open Folder` > `techvalley-dcm-creator` 선택
3. Python 인터프리터 설정: `venv/bin/python` 선택

---

## 📝 1차 개발: CLI 버전

### 기능 명세

#### 필수 기능
1. **XML 파싱**: XML 파일에서 DICOM 태그 추출
2. **Pavel 검증**: 10여 가지 검증 규칙 적용
3. **RAW 읽기**: 픽셀 데이터 읽기 및 크기 검증
4. **DCM 생성**: DICOM 파일 생성 및 저장
5. **오류 처리**: 상세한 오류 메시지 출력

#### 선택 기능
1. **배치 변환**: 여러 파일 동시 변환
2. **XML 템플릿 생성**: 표준 XML 템플릿 생성
3. **검증 리포트**: 검증 결과 리포트 출력

### CLI 인터페이스 설계

```bash
# 기본 사용법
dcm-creator create <xml_file> <raw_file> <output_dcm>

# 옵션
dcm-creator create input.xml input.raw output.dcm \
  --validate-only          # 검증만 수행
  --skip-validation        # 검증 건너뛰기
  --verbose                # 상세 로그 출력
  --report output.json     # 검증 리포트 저장

# 배치 변환
dcm-creator batch <input_dir> <output_dir>

# XML 템플릿 생성
dcm-creator template <output_xml> \
  --patient-name "Welding Plate" \
  --patient-id "UT-12340" \
  --operator "Kim Jong Suk"

# 검증만 수행
dcm-creator validate <xml_file>
```

---

## 🏗️ 코드 구조 설계

### 1. `src/xml_parser.py`

```python
"""XML 파싱 모듈"""
from typing import Dict
import xml.etree.ElementTree as ET

class XMLParser:
    """DICOM XML 파서"""
    
    def parse(self, xml_file: str) -> Dict[int, str]:
        """XML 파일에서 DICOM 태그 추출"""
        pass
    
    def validate_structure(self, xml_file: str) -> bool:
        """XML 구조 검증"""
        pass
```

### 2. `src/validator.py`

```python
"""Pavel 검증 규칙 모듈"""
from typing import Dict, List, Tuple

class ValidationError:
    """검증 오류"""
    def __init__(self, tag: str, message: str, severity: str):
        self.tag = tag
        self.message = message
        self.severity = severity  # 'error' or 'warning'

class PavelValidator:
    """Pavel 검증 기준 구현"""
    
    def validate(self, tags: Dict[int, str]) -> Tuple[List[ValidationError], List[ValidationError]]:
        """
        태그 검증
        Returns: (errors, warnings)
        """
        pass
    
    def check_series_uid(self, uid: str) -> bool:
        """Series UID에 .S 체크"""
        pass
    
    def check_detector_type(self, detector_type: str) -> bool:
        """Detector Type 대문자 체크"""
        pass
    
    def check_acquisition_date(self, date: str) -> bool:
        """날짜 형식 체크 (YYYYMMDD)"""
        pass
```

### 3. `src/dicom_builder.py`

```python
"""DICOM 파일 생성 모듈"""
import pydicom
from typing import Dict

class DICOMBuilder:
    """DICOM 파일 빌더"""
    
    def __init__(self, tags: Dict[int, str], pixel_data: bytes):
        self.tags = tags
        self.pixel_data = pixel_data
    
    def build(self) -> pydicom.Dataset:
        """DICOM Dataset 생성"""
        pass
    
    def save(self, output_file: str):
        """DICOM 파일 저장"""
        pass
```

### 4. `src/dcm_creator.py`

```python
"""메인 DCM Creator 클래스"""
from .xml_parser import XMLParser
from .validator import PavelValidator
from .dicom_builder import DICOMBuilder

class DCMCreator:
    """DCM Creator 메인 클래스"""
    
    def __init__(self, validate: bool = True):
        self.parser = XMLParser()
        self.validator = PavelValidator()
        self.validate_enabled = validate
    
    def create(self, xml_file: str, raw_file: str, output_file: str):
        """DCM 파일 생성"""
        # 1. XML 파싱
        tags = self.parser.parse(xml_file)
        
        # 2. 검증
        if self.validate_enabled:
            errors, warnings = self.validator.validate(tags)
            if errors:
                raise ValueError("Validation failed")
        
        # 3. RAW 읽기
        with open(raw_file, 'rb') as f:
            pixel_data = f.read()
        
        # 4. DICOM 생성
        builder = DICOMBuilder(tags, pixel_data)
        builder.save(output_file)
```

### 5. `src/cli.py`

```python
"""CLI 인터페이스"""
import click
from .dcm_creator import DCMCreator

@click.group()
def cli():
    """Techvalley DCM Creator CLI"""
    pass

@cli.command()
@click.argument('xml_file')
@click.argument('raw_file')
@click.argument('output_file')
@click.option('--validate-only', is_flag=True)
@click.option('--skip-validation', is_flag=True)
@click.option('--verbose', is_flag=True)
def create(xml_file, raw_file, output_file, validate_only, skip_validation, verbose):
    """Create DCM file from XML and RAW"""
    creator = DCMCreator(validate=not skip_validation)
    creator.create(xml_file, raw_file, output_file)

if __name__ == '__main__':
    cli()
```

---

## 🎯 Cursor 개발 워크플로우

### Phase 1: 프로젝트 셋업 (1일)

1. **폴더 구조 생성**
   - Cursor에서 파일 트리 생성
   - `.gitignore`, `README.md`, `requirements.txt` 작성

2. **기본 파일 생성**
   ```
   Cursor에서 Ctrl+Shift+P (Cmd+Shift+P on Mac)
   > "Create New File"
   
   각 모듈 파일 생성:
   - src/xml_parser.py
   - src/validator.py
   - src/dicom_builder.py
   - src/dcm_creator.py
   - src/cli.py
   ```

3. **샘플 데이터 준비**
   - `data/samples/` 폴더에 180_500_N_8F.xml 복사
   - 샘플 RAW 파일 준비

### Phase 2: 핵심 로직 구현 (2-3일)

#### Day 1: XML 파싱 + 검증

**Cursor 사용법**:
```
1. xml_parser.py 열기
2. Cursor Chat (Ctrl+L) 열기
3. 프롬프트 입력:

"XMLParser 클래스를 구현해줘. 
- XML 파일에서 DICOM 태그를 파싱
- 태그 형식: (0008,0016) -> 0x00080016
- 빈 값, NONE, FALSE는 제외
- 반환: Dict[int, str] (태그 hex -> 값)"

4. 생성된 코드 검토 및 수정
5. Cursor Composer (Ctrl+Shift+I)로 여러 파일 동시 편집
```

**구현 순서**:
1. `XMLParser.parse()` 구현
2. `XMLParser.validate_structure()` 구현
3. `PavelValidator` 각 검증 메서드 구현
4. 단위 테스트 작성

#### Day 2: DICOM 생성

**Cursor 프롬프트 예시**:
```
"DICOMBuilder 클래스를 구현해줘.
- pydicom 사용
- FileMetaDataset 생성
- Transfer Syntax: Explicit VR Little Endian
- 모든 태그 추가
- PixelData 추가
- 파일 저장"
```

#### Day 3: CLI 통합

**Cursor 프롬프트 예시**:
```
"click 라이브러리를 사용한 CLI 구현해줘.
- create 명령: XML + RAW -> DCM
- validate 명령: XML 검증만
- template 명령: XML 템플릿 생성
- 옵션: --verbose, --skip-validation"
```

### Phase 3: 테스트 및 디버깅 (1-2일)

1. **단위 테스트 작성**
   ```python
   # tests/test_xml_parser.py
   def test_parse_valid_xml():
       parser = XMLParser()
       tags = parser.parse('data/samples/180_500_N_8F.xml')
       assert len(tags) > 0
   ```

2. **통합 테스트**
   ```bash
   python -m pytest tests/
   ```

3. **실제 파일로 테스트**
   ```bash
   python src/cli.py create \
     data/samples/180_500_N_8F.xml \
     data/samples/sample.raw \
     output.dcm
   ```

### Phase 4: 문서화 및 패키징 (1일)

1. **README.md 작성**
2. **API 문서 작성** (`docs/API.md`)
3. **setup.py 작성** (pip 설치 가능하도록)

---

## 💡 Cursor 활용 팁

### 1. Cursor Chat 활용

**좋은 프롬프트 예시**:
```
"src/validator.py에서 check_acquisition_date 메서드를 구현해줘.
- 입력: 날짜 문자열
- 검증: YYYYMMDD 형식 (정규식 사용)
- 반환: bool
- 예시: '20250717' -> True, '2025717' -> False"
```

**나쁜 프롬프트 예시**:
```
"날짜 체크하는 함수 만들어줘"  # 너무 모호함
```

### 2. Cursor Composer 활용

**여러 파일 동시 편집**:
```
Ctrl+Shift+I (Cmd+Shift+I on Mac)

프롬프트:
"xml_parser.py, validator.py, dcm_creator.py를 수정해서
모든 클래스에 로깅 기능을 추가해줘.
- logging 모듈 사용
- INFO 레벨로 주요 단계 로깅
- ERROR 레벨로 오류 로깅"
```

### 3. Cursor Tab (자동완성) 활용

- 함수 시그니처 작성 후 Tab으로 구현부 자동 생성
- 주석 작성 후 Tab으로 코드 자동 생성

### 4. Cursor Rules 설정

`.cursorrules` 파일 생성:
```
# Techvalley DCM Creator 프로젝트 규칙

## 코딩 스타일
- Python 3.11+ 사용
- Type hints 필수
- Docstring (Google 스타일) 필수
- PEP 8 준수

## 네이밍
- 클래스: PascalCase
- 함수/변수: snake_case
- 상수: UPPER_SNAKE_CASE

## 검증 규칙
- Pavel 검증 기준 준수
- 모든 검증 오류는 ValidationError 사용
- 경고와 오류 구분

## 테스트
- 모든 public 메서드는 테스트 작성
- pytest 사용
- 커버리지 80% 이상
```

---

## 📦 setup.py 예시

```python
from setuptools import setup, find_packages

setup(
    name='techvalley-dcm-creator',
    version='1.0.0',
    description='Pavel-validated XML to DICOM converter',
    author='Techvalley',
    packages=find_packages(),
    install_requires=[
        'pydicom>=3.0.0',
        'click>=8.0.0',
    ],
    entry_points={
        'console_scripts': [
            'dcm-creator=src.cli:cli',
        ],
    },
    python_requires='>=3.11',
)
```

설치 후 사용:
```bash
pip install -e .
dcm-creator create input.xml input.raw output.dcm
```

---

## 🧪 테스트 전략

### 단위 테스트

```python
# tests/test_validator.py
import pytest
from src.validator import PavelValidator

def test_check_series_uid_with_s():
    validator = PavelValidator()
    assert not validator.check_series_uid("1.2.3.4.5.S")

def test_check_series_uid_without_s():
    validator = PavelValidator()
    assert validator.check_series_uid("1.2.3.4.5")

def test_check_detector_type_uppercase():
    validator = PavelValidator()
    assert validator.check_detector_type("SCINTILLATOR")

def test_check_detector_type_lowercase():
    validator = PavelValidator()
    assert not validator.check_detector_type("Scintillator")
```

### 통합 테스트

```python
# tests/test_integration.py
import os
from src.dcm_creator import DCMCreator

def test_create_dcm_from_standard_xml():
    creator = DCMCreator()
    creator.create(
        'data/samples/180_500_N_8F.xml',
        'data/samples/sample.raw',
        'test_output.dcm'
    )
    assert os.path.exists('test_output.dcm')
    assert os.path.getsize('test_output.dcm') > 0
```

---

## 🚀 배포 계획

### 1차 배포: CLI 버전 (현재)
- Python 패키지로 배포
- pip install 가능

### 2차 배포: GUI 버전 (향후)
- PyQt6 또는 Tkinter 사용
- 드래그 앤 드롭 지원
- 실시간 검증 결과 표시

### 3차 배포: SDK 통합 (향후)
- 장비 SDK와 통합
- 실시간 DCM 생성
- 자동 폴더 관리

---

## 📚 참고 자료

### 프로젝트 문서
- **180_500_N_8F.xml**: Pavel 검증 표준 XML
- **dcm_creator_final.py**: 현재 작동하는 스크립트
- **Techvalley_DCM_최종_요구사항_정리.md**: 전체 요구사항

### 외부 문서
- [pydicom Documentation](https://pydicom.github.io/)
- [Click Documentation](https://click.palletsprojects.com/)
- [pytest Documentation](https://docs.pytest.org/)

---

## ✅ 체크리스트

### 프로젝트 셋업
- [ ] 폴더 구조 생성
- [ ] Git 초기화
- [ ] 가상환경 생성
- [ ] requirements.txt 작성
- [ ] .gitignore 작성
- [ ] README.md 작성

### 코드 구현
- [ ] XMLParser 구현
- [ ] PavelValidator 구현
- [ ] DICOMBuilder 구현
- [ ] DCMCreator 구현
- [ ] CLI 구현

### 테스트
- [ ] 단위 테스트 작성
- [ ] 통합 테스트 작성
- [ ] 실제 파일로 테스트
- [ ] 오류 케이스 테스트

### 문서화
- [ ] API 문서 작성
- [ ] 사용 가이드 작성
- [ ] 개발 가이드 작성

### 배포
- [ ] setup.py 작성
- [ ] pip 설치 테스트
- [ ] 배포 스크립트 작성

---

## 🎯 다음 단계

1. **프로젝트 셋업** (오늘)
   - 폴더 구조 생성
   - 기본 파일 생성
   - Cursor에서 프로젝트 열기

2. **핵심 로직 구현** (2-3일)
   - XML 파싱
   - Pavel 검증
   - DICOM 생성

3. **CLI 통합** (1일)
   - click 기반 CLI
   - 옵션 처리
   - 오류 처리

4. **테스트 및 디버깅** (1-2일)
   - 단위 테스트
   - 통합 테스트
   - 실제 파일 테스트

5. **문서화 및 배포** (1일)
   - README 작성
   - setup.py 작성
   - 배포 준비

**총 예상 기간**: 5-7일
