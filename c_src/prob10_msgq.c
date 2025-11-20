#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define FIFO_1 "fifo_p_to_c"
#define FIFO_2 "fifo_c_to_p"

int main() {
    char buf[1024];
    
    unlink(FIFO_1);
    unlink(FIFO_2);

    if (mkfifo(FIFO_1, 0666) == -1 || mkfifo(FIFO_2, 0666) == -1) {
        perror("FIFO 생성 실패");
        exit(1);
    }

    pid_t pid = fork();

    if (pid == 0) { 
        // [자식 프로세스]
        int fd_read = open(FIFO_1, O_RDONLY); // 읽기 전용
        int fd_write = open(FIFO_2, O_WRONLY); // 쓰기 전용

        while(1) {
            // 부모 메시지 대기
            memset(buf, 0, sizeof(buf));
            if (read(fd_read, buf, sizeof(buf)) <= 0) break;
            
            printf("[Child] 받은 메시지: %s\n", buf);
            if (strncmp(buf, "quit", 4) == 0) break;

            // 답장 보내기
            printf("[Child] 답장>> ");
            fgets(buf, sizeof(buf), stdin);
            buf[strcspn(buf, "\n")] = 0; // 엔터 제거
            write(fd_write, buf, strlen(buf)+1);
        }
        
        close(fd_read); close(fd_write);
        exit(0);
    } 
    else { 
        // [부모 프로세스]
        int fd_write = open(FIFO_1, O_WRONLY); // 쓰기 전용
        int fd_read = open(FIFO_2, O_RDONLY);  // 읽기 전용

        printf("=== 채팅 프로그램 (종료: quit) ===\n");

        while(1) {
            // 메시지 보내기
            printf("[Parent] 입력>> ");
            fgets(buf, sizeof(buf), stdin);
            buf[strcspn(buf, "\n")] = 0; 
            write(fd_write, buf, strlen(buf)+1);

            if (strncmp(buf, "quit", 4) == 0) break;

            // 자식 답장 대기
            memset(buf, 0, sizeof(buf));
            read(fd_read, buf, sizeof(buf));
            printf("[Parent] 자식 응답: %s\n", buf);
        }

        wait(NULL);
        close(fd_write); close(fd_read);
        
        // 파일 삭제 (청소)
        unlink(FIFO_1);
        unlink(FIFO_2);
        printf("[System] 종료 완료.\n");
    }
    return 0;
}
