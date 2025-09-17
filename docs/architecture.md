# Ford-Fulkerson 알고리즘 아키텍처 설계

## 1. 개요

### 1.1 프로젝트 소개
Ford-Fulkerson 알고리즘은 네트워크 유량 그래프에서 소스(source)에서 싱크(sink)까지의 최대 유량을 찾는 알고리즘입니다. 이 프로젝트는 C언어로 해당 알고리즘을 구현하며, 재사용 가능하고 확장 가능한 구조로 설계됩니다.

### 1.2 핵심 목표
- 효율적인 최대 유량 계산
- 모듈화된 코드 구조
- 명확한 인터페이스 제공
- 메모리 안전성 보장
- 다양한 입력 형태 지원

## 2. 시스템 아키텍처

### 2.1 전체 시스템 구조
```
┌─────────────────┐
│   Main Module   │
│   (main.c)      │
└─────────────────┘
         │
         ▼
┌─────────────────┐
│ Flow Network    │
│ Manager         │
│ (flow_network.c)│
└─────────────────┘
         │
    ┌────┴────┐
    ▼         ▼
┌─────────┐ ┌─────────┐
│ Graph   │ │ Path    │
│ Module  │ │ Finding │
│(graph.c)│ │(path.c) │
└─────────┘ └─────────┘
    │         │
    ▼         ▼
┌─────────────────┐
│   Utilities     │
│   (utils.c)     │
└─────────────────┘
```

### 2.2 계층별 역할
- **Application Layer**: 사용자 인터페이스 및 입출력 처리
- **Algorithm Layer**: Ford-Fulkerson 알고리즘 핵심 로직
- **Data Structure Layer**: 그래프 및 경로 관리
- **Utility Layer**: 공통 유틸리티 함수

## 3. 주요 컴포넌트

### 3.1 Graph 모듈 (graph.c/h)
```c
typedef struct Edge {
    int to;              // 목적지 정점
    int capacity;        // 용량
    int flow;           // 현재 유량
    struct Edge* next;   // 다음 간선
    struct Edge* reverse; // 역방향 간선
} Edge;

typedef struct Graph {
    int vertices;        // 정점 수
    Edge** adj_list;     // 인접 리스트
} Graph;
```

**주요 기능:**
- 그래프 생성 및 초기화
- 간선 추가/삭제
- 잔여 그래프 관리
- 메모리 해제

### 3.2 Path Finding 모듈 (path.c/h)
```c
typedef struct Path {
    int* vertices;       // 경로상의 정점들
    Edge** edges;        // 경로상의 간선들
    int length;          // 경로 길이
    int bottleneck;      // 병목 용량
} Path;
```

**주요 기능:**
- BFS/DFS를 통한 증가 경로 탐색
- 경로의 병목 용량 계산
- 경로 정보 저장 및 관리

### 3.3 Flow Network 모듈 (flow_network.c/h)
```c
typedef struct FlowNetwork {
    Graph* graph;        // 기본 그래프
    int source;          // 소스 정점
    int sink;           // 싱크 정점
    int max_flow;       // 최대 유량
} FlowNetwork;
```

**주요 기능:**
- 네트워크 초기화
- Ford-Fulkerson 알고리즘 실행
- 유량 업데이트
- 결과 반환

## 4. 데이터 구조 설계

### 4.1 그래프 표현
- **인접 리스트 방식** 사용으로 메모리 효율성 확보
- **양방향 간선** 구조로 역방향 경로 추적
- **동적 메모리 할당**으로 유연한 크기 조정

### 4.2 메모리 관리
```c
// 메모리 할당 및 해제 패턴
Graph* create_graph(int vertices);
void destroy_graph(Graph* graph);
Edge* create_edge(int to, int capacity);
void destroy_edge(Edge* edge);
```

## 5. 알고리즘 흐름

### 5.1 Ford-Fulkerson 알고리즘 수행 과정
```
1. 잔여 그래프 초기화 (모든 유량을 0으로 설정)
2. 소스에서 싱크까지의 증가 경로 탐색
3. 증가 경로가 존재하는 동안:
   a. 경로의 병목 용량 계산
   b. 경로상의 모든 간선에 병목 용량만큼 유량 추가
   c. 역방향 간선에 병목 용량만큼 용량 추가
   d. 새로운 증가 경로 탐색
4. 더 이상 증가 경로가 없으면 최대 유량 반환
```

### 5.2 핵심 함수 흐름도
```c
int ford_fulkerson(FlowNetwork* network) {
    int max_flow = 0;
    Path* path;

    while ((path = find_augmenting_path(network)) != NULL) {
        int bottleneck = calculate_bottleneck(path);
        update_flow(network, path, bottleneck);
        max_flow += bottleneck;
        destroy_path(path);
    }

    return max_flow;
}
```

## 6. 모듈 설계

### 6.1 파일 구조
```
Ford-Fullkerson-Algorithm/
│
├── src/
│   ├── main.c              # 메인 함수 및 사용자 인터페이스
│   ├── graph.c             # 그래프 구현
│   ├── graph.h             # 그래프 헤더
│   ├── path.c              # 경로 탐색 구현
│   ├── path.h              # 경로 탐색 헤더
│   ├── flow_network.c      # 네트워크 유량 구현
│   ├── flow_network.h      # 네트워크 유량 헤더
│   ├── utils.c             # 유틸리티 함수
│   └── utils.h             # 유틸리티 헤더
│
├── tests/
│   ├── test_graph.c        # 그래프 모듈 테스트
│   ├── test_path.c         # 경로 모듈 테스트
│   ├── test_flow.c         # 유량 알고리즘 테스트
│   └── test_main.c         # 통합 테스트
│
├── examples/
│   ├── simple_network.txt  # 간단한 네트워크 예제
│   ├── complex_network.txt # 복잡한 네트워크 예제
│   └── benchmark.c         # 성능 벤치마크
│
├── docs/
│   ├── architecture.md     # 이 문서
│   ├── api_reference.md    # API 문서
│   └── user_guide.md       # 사용자 가이드
│
├── Makefile                # 빌드 설정
└── README.md               # 프로젝트 소개
```

### 6.2 빌드 시스템
```makefile
# 기본 설정
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
SRCDIR = src
TESTDIR = tests
OBJDIR = obj

# 타겟별 빌드
all: ford_fulkerson
test: run_tests
clean: clean_build
```

## 7. API 설계

### 7.1 핵심 API 함수들
```c
// 그래프 API
Graph* graph_create(int vertices);
void graph_destroy(Graph* graph);
int graph_add_edge(Graph* graph, int from, int to, int capacity);
void graph_print(const Graph* graph);

// 네트워크 API
FlowNetwork* network_create(int vertices, int source, int sink);
void network_destroy(FlowNetwork* network);
int network_add_edge(FlowNetwork* network, int from, int to, int capacity);
int network_max_flow(FlowNetwork* network);

// 경로 탐색 API
Path* path_find_augmenting(const FlowNetwork* network);
int path_get_bottleneck(const Path* path);
void path_destroy(Path* path);

// 유틸리티 API
void print_flow_result(const FlowNetwork* network);
int read_network_from_file(const char* filename, FlowNetwork** network);
```

### 7.2 에러 처리
```c
typedef enum {
    FF_SUCCESS = 0,
    FF_ERROR_NULL_POINTER,
    FF_ERROR_INVALID_VERTEX,
    FF_ERROR_MEMORY_ALLOCATION,
    FF_ERROR_FILE_IO,
    FF_ERROR_INVALID_CAPACITY
} FFResult;
```

## 8. 성능 고려사항

### 8.1 시간 복잡도
- **Ford-Fulkerson**: O(E × max_flow)
- **경로 탐색 (BFS)**: O(V + E)
- **전체**: O(E × max_flow × (V + E))

### 8.2 공간 복잡도
- **그래프 저장**: O(V + E)
- **경로 저장**: O(V)
- **전체**: O(V + E)

### 8.3 최적화 방안
- Edmonds-Karp 알고리즘 (BFS 기반) 구현 옵션
- 메모리 풀 사용으로 할당/해제 비용 감소
- 컴파일러 최적화 플래그 활용

## 9. 확장성 고려사항

### 9.1 향후 개선 방향
- Dinic's 알고리즘 구현
- Push-Relabel 알고리즘 추가
- 최소 컷 계산 기능
- 병렬 처리 지원
- 그래픽 시각화 도구 연동

### 9.2 인터페이스 확장
- JSON/XML 입력 형식 지원
- 웹 API 서버 모드
- 다양한 출력 형식 (GraphViz, SVG 등)

## 10. 테스트 전략

### 10.1 단위 테스트
- 각 모듈별 개별 기능 테스트
- 경계값 테스트
- 에러 조건 테스트

### 10.2 통합 테스트
- 전체 알고리즘 정확성 검증
- 다양한 그래프 구조 테스트
- 성능 벤치마크 테스트

### 10.3 테스트 케이스
- 단일 경로 네트워크
- 다중 경로 네트워크
- 순환이 있는 네트워크
- 큰 규모 네트워크

이 아키텍처 설계를 바탕으로 모듈화되고 확장 가능한 Ford-Fulkerson 알고리즘 구현이 가능합니다.