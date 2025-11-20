#include <stdio.h>
#include <string.h>
#include <sys/time.h>

int main() {
    char *text = "hello world";
    char input[100];
    struct timeval start, end;
    int err = 0;

    printf("=== [과제 6] 타자 연습 ===\n");
    printf("따라 치세요: %s\n>> ", text);

    gettimeofday(&start, NULL);
    fgets(input, 100, stdin);
    gettimeofday(&end, NULL);

    for(int i=0; i<strlen(text); i++) {
        if(text[i] != input[i]) err++;
    }

    double t = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec)/1e6;
    printf("걸린 시간: %.2f초, 오타: %d개\n", t, err);
    return 0;
}
