#include <stdio.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <string.h>
#include <unistd.h>

int main() {
    int src = open("test.txt", O_RDONLY); // 4번에서 만든 파일
    int dst = open("copy.txt", O_RDWR|O_CREAT|O_TRUNC, 0644);
    
    struct stat st;
    fstat(src, &st);
    ftruncate(dst, st.st_size);

    char *s = mmap(0, st.st_size, PROT_READ, MAP_SHARED, src, 0);
    char *d = mmap(0, st.st_size, PROT_WRITE, MAP_SHARED, dst, 0);
    
    memcpy(d, s, st.st_size); // 메모리 복사
    printf("=== [과제 11] mmap 복사 완료 ===\n");

    munmap(s, st.st_size); munmap(d, st.st_size);
    close(src); close(dst);
    return 0;
}
