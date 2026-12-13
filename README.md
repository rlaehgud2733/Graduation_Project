# OmniEngine

C++20과 DirectX 11로 만든 **2D 게임 엔진**과, 그 엔진으로 만든 액션 게임 데모입니다.

1. [실행 방법](#1-실행-방법)
2. [조작법](#2-조작법)
3. [에디터 사용법](#3-에디터-사용법)
4. [작동 방식](#4-작동-방식)
5. [폴더 구성](#5-폴더-구성)
6. [외부 라이브러리](#6-외부-라이브러리)

---

## 1. 실행 방법

**필요 환경**

- Windows 10 이상, DirectX 11 지원 그래픽카드
- Visual Studio 2022 (`C++를 사용한 데스크톱 개발` 설치)

**순서**

1. `Veritas.sln`을 엽니다.
2. 플랫폼을 `x64`로 바꾸고, 구성을 고릅니다.

   | 구성 | 실행되는 것 |
   |---|---|
   | `Debug` | 게임 + 에디터 |
   | `Release` | 게임만 |

3. `Engine` 프로젝트를 우클릭해 **시작 프로젝트로 설정**합니다.
4. <kbd>Ctrl</kbd> + <kbd>F5</kbd>로 실행합니다.

<details>
<summary><b>실행이 안 될 때</b></summary>

- **`unity_AATTCMLSZW3XG0X7.cpp`를 찾을 수 없다는 오류**
  솔루션 탐색기의 `60. Platform_` 프로젝트에서 이 파일을 제거하고 다시 빌드합니다. 자동 생성 파일이라 없어도 됩니다.
- **폴더를 옮긴 뒤 리소스를 찾지 못함**
  리소스 경로는 빌드할 때 정해지므로 다시 빌드합니다.

</details>

---

## 2. 조작법

**게임**

| 키 | 동작 |
|---|---|
| <kbd>←</kbd> <kbd>→</kbd> | 이동 |
| <kbd>Alt</kbd> | 점프 |
| <kbd>Ctrl</kbd> | 공격 |
| <kbd>Shift</kbd> | 스킬 |

**화면**

| 키 | 동작 |
|---|---|
| <kbd>F1</kbd> | 시작 화면으로 전환 |
| <kbd>F2</kbd> | 게임 화면으로 전환 |
| 우클릭 + 드래그 | 카메라 회전 |
| 우클릭 + <kbd>W</kbd> <kbd>A</kbd> <kbd>S</kbd> <kbd>D</kbd> | 카메라 이동 |

---

## 3. 에디터 사용법

`Debug`로 실행하면 세 개의 창이 나타납니다.

| 창 | 역할 |
|---|---|
| **Hierarchy** | 현재 씬에 있는 오브젝트 목록 |
| **Inspector** | 선택한 대상의 속성 확인과 수정 |
| **Assets** | 씬, 머티리얼, 텍스처 목록 |

**하고 싶은 작업별 방법**

| 작업 | 방법 |
|---|---|
| 씬 만들기 | Assets 빈 곳 우클릭 → `Create` → `Scene` |
| 씬 열기 | Assets에서 씬 더블클릭 |
| 오브젝트 만들기 | Hierarchy 빈 곳 우클릭 → `Create` → `GameObject` |
| 컴포넌트 추가 | 오브젝트 선택 → Inspector의 `AddComponent` → 이름 검색 |
| 이름 변경 | Inspector 맨 위 칸에 입력 후 <kbd>Enter</kbd> |
| 삭제 | 대상 우클릭 → `Delete` |
| 이미지 추가 | `80. Assets/Resources_/Textures_`에 파일을 넣고 다시 실행 |
| **저장** | <kbd>Ctrl</kbd> + <kbd>S</kbd> |

> Transform 컴포넌트와 텍스처는 에디터에서 삭제할 수 없습니다.

---

## 4. 작동 방식

### 오브젝트 구조

씬 안에 오브젝트가 있고, 오브젝트에 **컴포넌트를 붙여** 기능을 만듭니다.

```
Scene
└─ GameObject
   └─ Component
```

| 컴포넌트 | 기능 |
|---|---|
| Transform | 위치, 회전, 크기 |
| Renderer | 이미지 출력 |
| Animator | 2D 애니메이션 |
| Sounder | 소리 재생 |
| Rigidbody | 속도, 중력, 마찰 |
| CircleCollider, RactangleCollider | 충돌 |
| Player, Enemy 등 | 데모 게임 동작 |

### 한 프레임의 흐름

프로그램이 켜져 있는 동안 아래 과정을 반복합니다.

1. 시간 갱신
2. 충돌 검사
3. 씬 업데이트
4. 씬 그리기
5. 에디터 창 그리기 (`Debug`만)
6. 입력 상태 갱신
7. 화면 출력
8. 예약된 오브젝트 생성, 삭제 처리

### 저장과 속성 표시

- **저장**: 씬과 머티리얼은 XML 형식의 `.meta` 파일로 저장되고, 실행할 때 다시 불러옵니다.
- **속성 표시**: 리플렉션에 등록한 멤버 변수는 Inspector에 자동으로 나타납니다.

---

## 5. 폴더 구성

```
Veritas.sln
├─ 70. OmniEngine
│  ├─ 70. Engine       엔진, 에디터, 게임 코드
│  └─ 80. Assets       씬, 이미지, 사운드
└─ 90. Modules         엔진이 사용하는 공용 모듈
```

폴더 앞 숫자는 계층입니다. **숫자가 클수록 기반이 되는 코드**입니다.

**공용 모듈** (`90. Modules`)

| 모듈 | 역할 |
|---|---|
| 90. Foundation | 컨테이너, 문자열, 수학 등 기본 기능 |
| 80. SmartPtrs | 스마트 포인터 |
| 80. StringInterning | 같은 문자열을 한 번만 저장해 빠르게 비교 |
| 70. Reflection | 클래스와 멤버 변수 정보 조회 |
| 60. Platform | 윈도우 창 관리 |
| 50. Graphics | DirectX 11 장치와 화면 출력 |
| 50. Input | 키보드, 마우스 입력 |
| 50. Time | 프레임 시간 계산 |

**엔진 코드** (`70. OmniEngine/70. Engine/70. Sources`)

| 폴더 | 역할 |
|---|---|
| 13. Main | 프로그램 시작점, 메인 루프 |
| 16. Client | 데모 게임 (플레이어, 적) |
| 25. Objects | 씬, 오브젝트, 컴포넌트, 리소스 |
| 30. Systems | 렌더링, 충돌, 리소스, 사운드, 이벤트 관리 |
| 35. Lows | 버퍼, 셰이더, 텍스처 |
| 42. UIs | Inspector, Assets 창 |

---

## 6. 외부 라이브러리

| 라이브러리 | 용도 |
|---|---|
| Dear ImGui | 에디터 UI |
| TinyXML2 | 씬, 머티리얼 저장 |
| DirectXTex | 이미지 불러오기 |
| SimpleMath | 벡터, 행렬 계산 |
| FMOD | 사운드 재생 |
