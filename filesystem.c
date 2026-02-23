#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <time.h>

int main(int argc, char *argv[]) {
    // kiểm tra số lượng tham số
    if (argc != 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }
    char *file_path = argv[1];
    struct stat file_stat;
    //  Gọi lstat()
    if (lstat(file_path, &file_stat) == -1) {
        perror("Error");
        return 1;
    }
    printf("File Path: %s\n", file_path);
    //  Xác định loại file
    printf("File Type: ");
    if (S_ISREG(file_stat.st_mode)) {
        printf("Regular File\n");
    } 
    else if (S_ISDIR(file_stat.st_mode)) {
        printf("Directory\n");
    } 
    else if (S_ISLNK(file_stat.st_mode)) {
        printf("Symbolic Link\n");
    } 
    else {
        printf("Other\n");
    }
    //  In kích thước
    printf("Size: %ld bytes\n", file_stat.st_size);
    //  Chuyển đổi thời gian
    char time_buffer[100];
    struct tm *time_info;
    time_info = localtime(&file_stat.st_mtime);
    strftime(time_buffer, sizeof(time_buffer),
             "%Y-%m-%d %H:%M:%S", time_info);
    printf("Last Modified: %s\n", time_buffer);
    return 0;
}