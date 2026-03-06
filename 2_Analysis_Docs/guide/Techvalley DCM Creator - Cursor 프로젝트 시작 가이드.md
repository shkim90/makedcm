# Techvalley DCM Creator - Cursor 프로젝트 시작 가이드

## 🎯 프로젝트 목표

**1차 목표**: 180_500_N_8F.xml을 표준으로 하는 CLI 기반 DCM 생성 도구 개발

---

## 🚀 빠른 시작 (5분)

### Step 1: 프로젝트 셋업 스크립트 실행

```bash
# 이 폴더에서 실행
cd /path/to/your/workspace
bash setup_project.sh
```

이 스크립트는 자동으로:
- ✅ 프로젝트 폴더 구조 생성
- ✅ 필요한 파일들 생성 (.gitignore, requirements.txt, setup.py 등)
- ✅ Git 초기화
- ✅ 기본 문서 생성

### Step 2: 가상환경 설정

```bash
cd techvalley-dcm-creator
python -m venv venv
source venv/bin/activate  # Windows: venv\Scripts\activate
pip install -r requirements.txt
```

### Step 3: Cursor에서 프로젝트 열기

1. Cursor 실행
2. `File` > `Open Folder`
3. `techvalley-dcm-creator` 폴더 선택
4. Python 인터프리터: `venv/bin/python` 선택

### Step 4: 샘플 파일 준비

```bash
# 180_500_N_8F.xml과 샘플 RAW 파일을 복사
cp /path/to/180_500_N_8F.xml data/samples/
cp /path/to/sample.raw data/samples/
```

---

## 📁 생성된 프로젝트 구조

```
techvalley-dcm-creator/
├── .gitignore              # Git 제외 파일
├── .cursorrules            # Cursor AI 규칙
├── README.md               # 프로젝트 README
├── requirements.txt        # Python 패키지
├── setup.py                # 패키지 설정
├── src/                    # 소스 코드
│   ├── xml_parser.py       # XML 파싱
│   ├── validator.py        # Pavel 검증
│   ├── dicom_builder.py    # DICOM 생성
│   ├── dcm_creator.py      # 메인 로직
│   └── cli.py              # CLI 인터페이스
├── tests/                  # 테스트 코드
├── data/                   # 데이터 폴더
│   ├── samples/            # 샘플 파일
│   └── templates/          # XML 템플릿
├── docs/                   # 문서
└── scripts/                # 빌드/테스트 스크립트
```

---

## 📚 문서

### 1. Cursor_프로젝트_개발_가이드.md
**전체 개발 가이드**
- 프로젝트 구조 설계
- 1차 CLI 버전 기능 명세
- 코드 구조 설계
- Phase별 개발 워크플로우
- Cursor 활용 팁
- 테스트 전략

### 2. Cursor_프롬프트_가이드.md
**Cursor AI 프롬프트 가이드**
- Phase별 프롬프트 예시
- 클래스 구현 프롬프트
- 테스트 작성 프롬프트
- 리팩토링 프롬프트
- 좋은/나쁜 프롬프트 예시
- 실전 예시

---

## 🎯 개발 로드맵

### Phase 1: 프로젝트 셋업 (완료 ✅)
- [x] 폴더 구조 생성
- [x] 기본 파일 생성
- [x] Git 초기화

### Phase 2: 핵심 로직 구현 (2-3일)
- [ ] XMLParser 구현
- [ ] PavelValidator 구현
- [ ] DICOMBuilder 구현
- [ ] DCMCreator 통합

### Phase 3: CLI 구현 (1일)
- [ ] Click 기반 CLI
- [ ] create 명령
- [ ] validate 명령
- [ ] template 명령

### Phase 4: 테스트 (1-2일)
- [ ] 단위 테스트
- [ ] 통합 테스트
- [ ] 실제 파일 테스트

### Phase 5: 문서화 및 배포 (1일)
- [ ] API 문서
- [ ] 사용 가이드
- [ ] 패키징

**총 예상 기간**: 5-7일

---

## 💡 Cursor 개발 시작하기

### 첫 번째 작업: XMLParser 구현

1. **Cursor에서 `src/xml_parser.py` 열기**

2. **Cursor Chat (Ctrl+L) 열고 프롬프트 입력**:
   ```
   src/xml_parser.py 파일에 XMLParser 클래스를 구현해줘.
   
   요구사항:
   1. XML 파일에서 DICOM 태그를 파싱하는 parse() 메서드
      - 입력: xml_file (str)
      - 출력: Dict[int, str] (태그 hex 값 -> 문자열 값)
      - 태그 형식: (0008,0016) -> 0x00080016으로 변환
      
   2. XML 구조를 검증하는 validate_structure() 메서드
      - 루트 태그가 <DicomMetadata>인지 확인
      
   3. 제외할 값들:
      - 빈 문자열
      - "NONE" (대소문자 무관)
      - "FALSE" (대소문자 무관)
   
   Type hints, Google 스타일 docstring, 오류 처리 포함
   ```

3. **생성된 코드 검토 및 테스트**

4. **다음 단계**: `Cursor_프롬프트_가이드.md` 참고

---

## 🔧 개발 도구

### 필수 도구
- **Python 3.11+**
- **Cursor IDE**
- **Git**

### Python 패키지
- `pydicom>=3.0.0` - DICOM 파일 처리
- `click>=8.0.0` - CLI 프레임워크
- `pytest>=7.0.0` - 테스트 프레임워크

### 개발 도구
- `black` - 코드 포맷터
- `flake8` - 린터
- `mypy` - 타입 체커

---

## 📖 참고 자료

### 프로젝트 문서
- **180_500_N_8F.xml** - Pavel 검증 표준 XML
- **dcm_creator_final.py** - 현재 작동하는 스크립트 (참고용)
- **Techvalley_DCM_최종_요구사항_정리.md** - 전체 요구사항

### 외부 문서
- [pydicom Documentation](https://pydicom.github.io/)
- [Click Documentation](https://click.palletsprojects.com/)
- [pytest Documentation](https://docs.pytest.org/)
- [DICOM Standard](https://www.dicomstandard.org/)

---

## 🎓 Cursor 사용 팁

### Cursor Chat (Ctrl+L)
단일 파일 작업에 최적
- 클래스 구현
- 함수 작성
- 버그 수정

### Cursor Composer (Ctrl+Shift+I)
여러 파일 동시 작업
- 전체 시스템 통합
- 공통 기능 추가
- 리팩토링

### Cursor Tab
자동완성
- 함수 시그니처 작성 후 Tab
- 주석 작성 후 Tab

### .cursorrules
프로젝트 규칙 정의
- 코딩 스타일
- 네이밍 규칙
- 검증 기준

---

## ✅ 체크리스트

### 시작 전
- [ ] setup_project.sh 실행
- [ ] 가상환경 생성 및 활성화
- [ ] 패키지 설치
- [ ] Cursor에서 프로젝트 열기
- [ ] 샘플 파일 준비

### 개발 중
- [ ] .cursorrules 읽기
- [ ] Cursor_프롬프트_가이드.md 참고
- [ ] 각 클래스마다 테스트 작성
- [ ] Git 커밋 자주 하기

### 완료 후
- [ ] 모든 테스트 통과
- [ ] 실제 파일로 테스트
- [ ] 문서 작성
- [ ] setup.py로 설치 테스트

---

## 🆘 도움말

### 문제 발생 시

1. **Cursor_프로젝트_개발_가이드.md** 참고
2. **Cursor_프롬프트_가이드.md**에서 유사한 예시 찾기
3. **dcm_creator_final.py** 참고 (작동하는 버전)
4. Cursor Chat에 오류 메시지와 함께 질문

### 좋은 질문 방법

```
[파일명]에서 [오류]가 발생해.

오류 메시지:
[오류 메시지 붙여넣기]

입력 데이터:
[데이터 붙여넣기]

원인을 찾고 수정해줘.
```

---

## 🎉 시작하기

```bash
# 1. 프로젝트 생성
bash setup_project.sh

# 2. 가상환경 설정
cd techvalley-dcm-creator
python -m venv venv
source venv/bin/activate

# 3. 패키지 설치
pip install -r requirements.txt

# 4. Cursor에서 열기
# File > Open Folder > techvalley-dcm-creator

# 5. 개발 시작!
# Cursor_프롬프트_가이드.md를 열고 첫 번째 프롬프트 실행
```

**행운을 빕니다! 🚀**
