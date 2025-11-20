#include <stdio.h>
#include <sys/msg.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

struct msgbuf { long type; char text[100]; };

int main() {
    int qid = msgget(IPC_PRIVATE, 0666|IPC_CREAT);
    struct msgbuf msg;

    if (fork() == 0) { // 자식
        msgrcv(qid, &msg, 100, 1, 0); // 타입 1 받기
        printf("[Child] 받은 메시지: %s\n", msg.text);
        exit(0);
    } else { // 부모
        printf("[Parent] 메시지 전송 중...\n");
        msg.type = 1;
        strcpy(msg.text, "Hello Message Queue!");
        msgsnd(qid, &msg, strlen(msg.text)+1, 0);
    }
    return 0;
}
