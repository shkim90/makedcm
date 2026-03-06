#!/bin/bash
# Techvalley DCM Creator 프로젝트 초기 셋업 스크립트

echo "=========================================="
echo "Techvalley DCM Creator 프로젝트 셋업"
echo "=========================================="

# 프로젝트 폴더 생성
PROJECT_NAME="techvalley-dcm-creator"
echo "프로젝트 폴더 생성: $PROJECT_NAME"
mkdir -p $PROJECT_NAME
cd $PROJECT_NAME

# 폴더 구조 생성
echo "폴더 구조 생성 중..."
mkdir -p src
mkdir -p tests
mkdir -p data/samples
mkdir -p data/templates
mkdir -p docs
mkdir -p scripts

# src 파일 생성
touch src/__init__.py
touch src/xml_parser.py
touch src/validator.py
touch src/dicom_builder.py
touch src/dcm_creator.py
touch src/cli.py

# tests 파일 생성
touch tests/__init__.py
touch tests/test_xml_parser.py
touch tests/test_validator.py
touch tests/test_dicom_builder.py
touch tests/test_integration.py

# docs 파일 생성
touch docs/API.md
touch docs/DEVELOPMENT.md
touch docs/PAVEL_VALIDATION.md

# .gitignore 생성
cat > .gitignore << 'EOF'
# Python
__pycache__/
*.py[cod]
*$py.class
*.so
.Python
venv/
env/
ENV/
.venv

# IDE
.vscode/
.idea/
*.swp
*.swo
*~

# OS
.DS_Store
Thumbs.db

# Project specific
*.dcm
*.raw
data/samples/*.dcm
data/samples/*.raw
test_output/
output/

# Testing
.pytest_cache/
.coverage
htmlcov/

# Distribution
dist/
build/
*.egg-info/
EOF

# requirements.txt 생성
cat > requirements.txt << 'EOF'
pydicom>=3.0.0
click>=8.0.0
pytest>=7.0.0
pytest-cov>=4.0.0
EOF

# requirements-dev.txt 생성
cat > requirements-dev.txt << 'EOF'
-r requirements.txt
black>=23.0.0
flake8>=6.0.0
mypy>=1.0.0
EOF

# README.md 생성
cat > README.md << 'EOF'
# Techvalley DCM Creator

Pavel 검증 기준을 준수하는 XML to DICOM 변환 도구

## 빠른 시작

### 설치

```bash
# 가상환경 생성
python -m venv venv
source venv/bin/activate  # Windows: venv\Scripts\activate

# 패키지 설치
pip install -r requirements.txt

# 개발 모드 설치
pip install -e .
```

### 사용법

```bash
# DCM 파일 생성
dcm-creator create input.xml input.raw output.dcm

# XML 검증만 수행
dcm-creator validate input.xml

# 도움말
dcm-creator --help
```

## 개발

### 테스트 실행

```bash
pytest tests/
```

### 코드 포맷팅

```bash
black src/ tests/
```

## 문서

- [API 문서](docs/API.md)
- [개발 가이드](docs/DEVELOPMENT.md)
- [Pavel 검증 기준](docs/PAVEL_VALIDATION.md)

## 라이선스

Techvalley 프로젝트
EOF

# setup.py 생성
cat > setup.py << 'EOF'
from setuptools import setup, find_packages

with open("README.md", "r", encoding="utf-8") as fh:
    long_description = fh.read()

with open("requirements.txt", "r", encoding="utf-8") as fh:
    requirements = [line.strip() for line in fh if line.strip() and not line.startswith("#")]

setup(
    name="techvalley-dcm-creator",
    version="1.0.0",
    author="Techvalley",
    description="Pavel-validated XML to DICOM converter",
    long_description=long_description,
    long_description_content_type="text/markdown",
    packages=find_packages(),
    install_requires=requirements,
    entry_points={
        "console_scripts": [
            "dcm-creator=src.cli:cli",
        ],
    },
    python_requires=">=3.11",
    classifiers=[
        "Development Status :: 4 - Beta",
        "Intended Audience :: Healthcare Industry",
        "Topic :: Scientific/Engineering :: Medical Science Apps.",
        "Programming Language :: Python :: 3.11",
    ],
)
EOF

# .cursorrules 생성
cat > .cursorrules << 'EOF'
# Techvalley DCM Creator 프로젝트 규칙

## 코딩 스타일
- Python 3.11+ 사용
- Type hints 필수 (모든 함수 시그니처)
- Docstring (Google 스타일) 필수
- PEP 8 준수
- Black 포맷터 사용

## 네이밍 규칙
- 클래스: PascalCase (예: XMLParser, PavelValidator)
- 함수/변수: snake_case (예: parse_xml, validation_errors)
- 상수: UPPER_SNAKE_CASE (예: MAX_FILE_SIZE)
- Private: _leading_underscore (예: _internal_method)

## 검증 규칙
- Pavel 검증 기준 준수 (180_500_N_8F.xml 표준)
- 모든 검증 오류는 ValidationError 클래스 사용
- 경고(warning)와 오류(error) 명확히 구분
- 검증 실패 시 상세한 메시지 제공

## 오류 처리
- 사용자 친화적인 오류 메시지
- 오류 발생 시 복구 방법 제시
- 로깅 레벨 적절히 사용 (DEBUG, INFO, WARNING, ERROR)

## 테스트
- 모든 public 메서드는 테스트 작성 필수
- pytest 사용
- 테스트 커버리지 80% 이상 유지
- 단위 테스트와 통합 테스트 분리

## 문서화
- 모든 public API는 docstring 필수
- 복잡한 로직은 인라인 주석 추가
- README.md 최신 상태 유지

## DICOM 관련
- pydicom 라이브러리 사용
- Transfer Syntax: Explicit VR Little Endian
- SOP Class UID: 1.2.840.10008.5.1.4.1.1.1.1 (Digital X-Ray)
- UID 생성 시 pydicom.uid.generate_uid() 사용

## Pavel 검증 체크리스트
1. Series Instance UID에 .S 없음
2. Detector Type 대문자 (SCINTILLATOR)
3. Acquisition Date YYYYMMDD 형식
4. Image Type ORIGINAL\PRIMARY 형식
5. Photometric Interpretation MONOCHROME2 (철자 확인)
6. Rows/Columns 순서 확인
7. Pixel Spacing mm 단위 (0.035)
8. Exposure Current 정수
9. NONE, FALSE 값 제거
10. XML 닫는 태그 확인
EOF

# scripts/build.sh 생성
cat > scripts/build.sh << 'EOF'
#!/bin/bash
# 빌드 스크립트

echo "Building Techvalley DCM Creator..."

# 테스트 실행
echo "Running tests..."
pytest tests/ -v

# 코드 포맷팅 체크
echo "Checking code formatting..."
black --check src/ tests/

# 타입 체크
echo "Running type checks..."
mypy src/

# 빌드
echo "Building package..."
python setup.py sdist bdist_wheel

echo "Build complete!"
EOF

chmod +x scripts/build.sh

# scripts/test.sh 생성
cat > scripts/test.sh << 'EOF'
#!/bin/bash
# 테스트 스크립트

echo "Running tests..."
pytest tests/ -v --cov=src --cov-report=html --cov-report=term

echo "Test coverage report generated in htmlcov/index.html"
EOF

chmod +x scripts/test.sh

# Git 초기화
echo "Git 초기화 중..."
git init
git add .
git commit -m "Initial project setup"

echo ""
echo "=========================================="
echo "프로젝트 셋업 완료!"
echo "=========================================="
echo ""
echo "다음 단계:"
echo "1. cd $PROJECT_NAME"
echo "2. python -m venv venv"
echo "3. source venv/bin/activate  # Windows: venv\\Scripts\\activate"
echo "4. pip install -r requirements.txt"
echo "5. Cursor에서 프로젝트 폴더 열기"
echo ""
echo "샘플 파일 복사:"
echo "- data/samples/에 180_500_N_8F.xml 복사"
echo "- data/samples/에 sample.raw 복사"
echo ""
