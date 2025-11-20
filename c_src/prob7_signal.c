#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <stdlib.h>

void handler(int sig) { printf("\n(SIGINT 감지됨!)\n"); }

int main() {
    signal(SIGINT, handler); // Ctrl+C 핸들러
    pid_t pid = fork();

    if (pid == 0) {
        printf("[Child] 2초 후 종료\n");
        sleep(2);
        exit(0);
    } else {
        printf("[Parent] 자식 대기 중... (Ctrl+C 눌러보세요)\n");
        wait(NULL);
        printf("[Parent] 종료\n");
    }
    return 0;
}
