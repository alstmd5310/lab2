#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main() {
    int p1[2]; // 부모 -> 자식
    int p2[2]; // 자식 -> 부모
    char buf[1024];

    // 두 개의 파이프 생성
    if (pipe(p1) == -1 || pipe(p2) == -1) {
        perror("Pipe failed");
        exit(1);
    }

    if (fork() > 0) { 
        // [부모 프로세스]
        close(p1[0]); // p1 읽기 닫기
        close(p2[1]); // p2 쓰기 닫기

        printf("=== 채팅 시작 (종료하려면 'quit' 입력) ===\n");

        while(1) {
            // 1. 부모가 먼저 말함
            printf("[Parent] 입력>> ");
            fgets(buf, sizeof(buf), stdin);

            // 파이프1에 쓰기
            write(p1[1], buf, strlen(buf) + 1);

            if (strncmp(buf, "quit", 4) == 0) break; // 종료 체크

            // 2. 자식의 응답을 기다림
            read(p2[0], buf, sizeof(buf));
            printf("[Child로부터 수신] %s", buf);
        }

        wait(NULL); // 자식 종료 대기
    } else { 
        // [자식 프로세스]
        close(p1[1]); // p1 쓰기 닫기
        close(p2[0]); // p2 읽기 닫기

        while(1) {
            // 1. 부모의 말을 먼저 들음
            read(p1[0], buf, sizeof(buf));

            if (strncmp(buf, "quit", 4) == 0) {
                printf("자식 프로세스를 종료합니다.\n");
                break;
            }

            printf("\n[Parent로부터 수신] %s", buf);

            // 2. 자식이 답장함
            printf("[Child] 입력>> ");
            fgets(buf, sizeof(buf), stdin);
            write(p2[1], buf, strlen(buf) + 1);
        }
        exit(0);
    }
    return 0;
}
