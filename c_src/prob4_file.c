#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main() {
    int fd;
    char *data = "Lab2 File Test";
    char buf[100] = {0};

    printf("=== [과제 4] 파일 처리 ===\n");
    // 파일 열기 (생성, 쓰기/읽기)
    fd = open("test.txt", O_CREAT | O_RDWR | O_TRUNC, 0644);
    
    // 쓰기
    write(fd, data, strlen(data));
    printf("쓰기 완료: %s\n", data);

    // 처음으로 되감기
    lseek(fd, 0, SEEK_SET);

    // 읽기
    read(fd, buf, sizeof(buf));
    printf("읽기 완료: %s\n", buf);

    close(fd);
    return 0;
}
