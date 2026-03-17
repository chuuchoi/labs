# 🧪 Shader Mic Visualizer

> 개인적인 학습 기록과 새로운 기술을 실험하고 연구하는 공간입니다.
> Personal learning experiments with WebGL, Web Audio API, and image processing.

---

## 📂 Files

### 🎵 index.html — WebGL Audio Visualizer

마이크 입력을 실시간으로 분석하여 WebGL2로 오디오 주파수 시각화를 렌더링합니다.

| 항목 | 내용 |
|------|------|
| **Input** | Microphone via `navigator.mediaDevices.getUserMedia({ audio: true })` |
| **Processing** | FFT (Fast Fourier Transform) with `fftSize=128` → 64 frequency bins |
| **Output** | 64-bar frequency visualization via WebGL2 fragment shader |
| **Features** | Alpha blending, real-time 60fps rendering |

#### 🧠 배운 내용 (Learning Notes)

- **WebGL2 Fundamentals**
  - Vertex Shader: Simple fullscreen quad (`TRIANGLE_STRIP`)
  - Fragment Shader: Per-pixel frequency bar rendering
  - GLSL ES 3.0 syntax (`#version 300 es`)

- **Web Audio API Pipeline**
  ```
  getUserMedia → MediaStreamSource → AnalyserNode → getByteFrequencyData
  ```
  - `AnalyserNode.fftSize`: frequency resolution control (128 = 64 bins)
  - `Uint8Array`: normalized frequency data (0-255)

- **Uniform Data Passing**
  - `gl.uniform1fv()`: Float array for audio data
  - `gl.uniform2f()`: Canvas resolution

- **Blending**
  - `gl.enable(gl.BLEND)` + `gl.blendFunc(gl.SRC_ALPHA, gl.ONE_MINUS_SRC_ALPHA)`
  - Transparent background support

---

### 🖼️ gray.html — Grayscale Converter

이미지를 선택하여 이진 데이터로 읽은 후 그레이스케일로 변환합니다.

| 항목 | 내용 |
|------|------|
| **Method** | Luminosity method (Rec.709 luminance) |
| **Formula** | `gray = 0.2126×R + 0.7152×G + 0.0722×B` |
| **Processing** | Pixel-level manipulation via Canvas 2D API |

#### 🧠 배운 내용 (Learning Notes)

- **Canvas 2D Pixel Manipulation**
  - `ctx.getImageData()`: Read raw pixel data as `Uint8ClampedArray`
  - Pixel format: `[R, G, B, A, R, G, B, A, ...]` (4 bytes per pixel)
  - `ctx.putImageData()`: Write modified pixels back

- **Grayscale Algorithms**
  - **Average Method**: `(R + G + B) / 3` — simple but inaccurate
  - **Luminosity Method**: Human eye sensitivity (Green > Red > Blue)
  - **Luminance (Rec.601)**: `0.299R + 0.587G + 0.114B` — for video
  - **Luminance (Rec.709)**: `0.2126R + 0.7152G + 0.0722B` — for HD/photo (본 프로젝트 사용)

- **Binary Data & Endian**
  - **Big-endian**: 상위 바이트 → 하위 바이트 순서 저장 (네트워크, 일부 파일 포맷)
  - **Little-endian**: 하위 바이트 → 상위 바이트 순서 저장 (Intel/AMD x86)
  - JavaScript TypedArray는 시스템 기본 엔디안 사용 (대부분 little-endian)

- **ArrayBuffer & TypedArray**
  - `ArrayBuffer`: 메모리에 데이터를 저장하기 위한 기본 준비 객체
  - `TypedArray`: 타입이 정해진 배열 (Int8Array, Uint8Array, Float32Array 등)
  - `Uint8ClampedArray`: 0-255 범위로 자동 클램핑 (Canvas pixel data용)
  - `DataView`: 엔디안 지정 가능 ( 시스템 의존성 없음)

---

### 🧪 test.* — WebAssembly Experiments

C++로 작성된 WebAssembly 모듈을 브라우저에서 실행하는 실험입니다.

| 파일 | 설명 |
|------|------|
| **test.cpp** | C++ 소스 코드 |
| **test.wasm** | 컴파일된 WebAssembly 바이너리 |
| **test.js** | JavaScript 래퍼/로더 (Emscripten 생성) |
| **test.cjs** | CommonJS 버전 로더 |

#### 🧠 배운 내용 (Learning Notes)

- **WebAssembly Build Process (Emscripten)**
  ```bash
  emcc test.cpp -o test.js -s EXPORTED_RUNTIME_METHODS=['ccall','cwrap']
  ```

- **Browser ↔ WASM Communication**
  - `Module()`: Async initialization returns instance
  - `ccall()` / `cwrap()`: Call C++ functions from JS
  - Memory access via `Module.HEAP*` buffers

- **Use Cases**
  - Performance-critical computations (image processing, physics)
  - Cross-language code reuse (C/C++, Rust, Go)
  - Gaming engines (Unity, Unreal exported to Web)

---

## 🛠️ Tech Stack

| Category | Technology |
|----------|-------------|
| Graphics | WebGL2, GLSL ES 3.0 |
| Audio | Web Audio API, AnalyserNode |
| Image | Canvas 2D API, ImageData |
| WASM | Emscripten, C++ |

---

*Keep learning and experimenting.* 🚀
