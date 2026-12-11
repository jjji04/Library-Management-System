도서관 관리 시스템 — AI 생성 참고 구현
C11 / 콘솔 / 실행 중 메모리 저장 (종료 시 초기화)
macOS/Linux: gcc -std=c11 -Wall -Wextra main.c search.c loan.c reserve.c undo.c -o library
실행: ./library
Windows Visual Studio: 빈 C 프로젝트에 .c 5개와 library.h 추가, UTF-8 소스 설정(/utf-8), 콘솔 UTF-8 환경에서 실행.
테스트: python test.py (macOS/Linux, 컴파일 후)
자동 시연: ./library < demo_input.txt
발표 시에는 직접 입력하여 실제 동작을 녹화하세요.
제안서의 600~750줄은 예상치이며 실제 구현은 378줄(헤더 포함, 빈 줄 포함).
삭제는 대출/예약 및 해당 도서의 되돌리기 기록이 없는 경우만 허용합니다.
직접 작성 비율: 이 생성본은 AI 작성이며 조원 직접 작성으로 확인된 부분은 0%. 실제 수정 후 근거에 따라 갱신하세요.
