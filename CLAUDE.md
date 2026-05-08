# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## 프로젝트 개요

**ConsoleMVC-dongguen.lim-18028529** — `Item` 도메인을 대상으로 MVC 3계층 분리가 실제 동작하는지 검증하는 C++ 콘솔 앱.

## 빌드 방법

### CMake (권장)
```powershell
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
.\build\Debug\console-mvc.exe
```

### Visual Studio
- 솔루션 파일: `MVC.slnx` (Visual Studio 2022 v18)
- 프로젝트: `MVC_POC\MVC_POC.vcxproj`
- 언어 표준: C++20, 플랫폼 툴셋: v145
- 출력: Console 애플리케이션

## 아키텍처

### 계층 의존 방향 (단방향, 역방향 참조 금지)
```
main.cpp
  └─ MainController   ← 메뉴 루프, run() 진입점
       └─ ItemController  ← std::cin 입력 수집 → Service 호출 → View 출력
            ├─ ItemService    ← 비즈니스 로직, ID 자동 생성
            │    └─ ItemRepository  ← std::vector<Item> 메모리 저장소
            │         └─ Item       ← 순수 데이터 구조체 (id, name, value)
            └─ ItemView       ← std::cout 전용 출력, Service 직접 호출 금지
```

### 디렉토리 구조
```
src/
├── main.cpp
├── model/Item.h
├── repository/ItemRepository.h / .cpp
├── service/ItemService.h / .cpp
├── view/ItemView.h / .cpp
└── controller/ItemController.h / .cpp
             MainController.h / .cpp
```

### 핵심 제약사항
- `View`는 `Service`나 `Repository`를 직접 참조하지 않는다.
- `Repository`는 파일 저장 없이 메모리(`std::vector`)만 사용한다.
- `Model(Item)`은 순수 데이터 구조로만 작성하며 로직을 포함하지 않는다.

## 메뉴 구조
```
[1] 목록 조회  [2] 추가  [3] 수정  [4] 삭제  [0] 종료
```
