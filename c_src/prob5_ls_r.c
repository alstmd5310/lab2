#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

void list_dir(const char *path) {
    struct dirent *entry;
    DIR *dp = opendir(path);
    if (!dp) return;

    printf("\n[%s]:\n", path);
    while ((entry = readdir(dp)) != NULL) {
        if (entry->d_name[0] == '.') continue; // 숨김 파일 제외
        printf("%s  ", entry->d_name);
    }
    printf("\n");
    
    rewinddir(dp); // 다시 처음부터 읽으며 디렉토리 탐색
    while ((entry = readdir(dp)) != NULL) {
        if (entry->d_name[0] == '.') continue;
        
        char new_path[1024];
        struct stat st;
        sprintf(new_path, "%s/%s", path, entry->d_name);
        
        lstat(new_path, &st);
        if (S_ISDIR(st.st_mode)) list_dir(new_path); // 재귀 호출
    }
    closedir(dp);
}

int main() {
    printf("=== [과제 5] ls -R 구현 ===\n");
    list_dir(".");
    return 0;
}
