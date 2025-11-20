#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main() {
    int fd[2]; // 파이프용 파일 디스크립터 (0: 읽기, 1: 쓰기)
    pid_t pid;
    char buf[100];

    // 1. 파이프 생성
    if (pipe(fd) == -1) {
        perror("Pipe error");
        exit(1);
    }

    // 2. 프로세스 분기
    pid = fork();

    if (pid == -1) {
        perror("Fork error");
        exit(1);
    }

    if (pid > 0) {
        // [부모 프로세스] : 데이터를 씁니다.
        close(fd[0]); // 읽기 구멍 닫기 (안 쓰니까)

        char *msg = "Hello from Parent Process!";
        write(fd[1], msg, strlen(msg) + 1); // 파이프에 쓰기
        printf("[Parent] 데이터를 보냈습니다: %s\n", msg);

        close(fd[1]); // 다 썼으니 닫기
        wait(NULL);   // 자식이 끝날 때까지 대기
    } else {
        // [자식 프로세스] : 데이터를 읽습니다.
        close(fd[1]); // 쓰기 구멍 닫기 (안 쓰니까)

        read(fd[0], buf, sizeof(buf)); // 파이프에서 읽기
        printf("[Child] 데이터를 받았습니다: %s\n", buf);

        close(fd[0]); // 다 읽었으니 닫기
    }

    return 0;
}
