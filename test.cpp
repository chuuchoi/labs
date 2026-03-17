#include <emscripten/emscripten.h>
#include <iostream>

int main() {
    // 브라우저 콘솔에 출력
    // EM_ASM → C++ 코드 안에서 직접 JS 코드 실행 가능
    EM_ASM({ console.log("hello world"); });
    // emscripten_run_script("console.log('hello world');");
    // emscripten_run_script()도 같은 기능 JS 문자열 그대로 실행
    return 0;
}