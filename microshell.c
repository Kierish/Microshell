#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <pwd.h>
#include <signal.h>

#define MAX_ARGS 64
#define MAX_PATH_SIZE 1024

void exec_cd(char *path){
    char *target = path;

    if(strcmp(path, "~") == 0){
        target = getenv("HOME");
    }

    if(chdir(target) == -1){
        perror("cd");
        return;
    }
}

void exec_tail(const char *file, const int n_lines){
    if(n_lines < 0) return;

    const int BUF_SIZE = 1024;
    char buffer[BUF_SIZE];

    int fd = open(file, O_RDONLY);
    if(fd == -1){
        perror("Error opening file");
        return;
    }

    off_t bytes_read;
    int total_lines = 0;
    while((bytes_read = read(fd, &buffer, sizeof(buffer))) > 0){
        for(int i = 0; i < bytes_read; i++){
            if(buffer[i] == '\n'){
                total_lines++;
            }
        }
    }

    int lines_to_skip = total_lines - n_lines;
    if(lines_to_skip <= 0){
        lines_to_skip = 0;
    }

    lseek(fd, 0, SEEK_SET);
    
    int current_lines = 0;
    int print_all = 0;

    while((bytes_read = read(fd, &buffer, sizeof(buffer))) > 0){
        if(print_all){
            write(STDOUT_FILENO, buffer, bytes_read);
        }
        else{
            int start_index = 0;
            int start_found = 0;

            for(int i = 0; i < bytes_read; i++){
                if(current_lines < lines_to_skip){
                    if(buffer[i] == '\n'){
                        current_lines++;
                    }
                }
                else{
                    start_index = i + 1;

                    if(lines_to_skip > 0) start_index++;
                    start_found = 1;
                    break;
                }
            }

            if(start_found || lines_to_skip == 0){
                write(STDOUT_FILENO, &buffer[start_index], bytes_read - start_index);
                print_all = 1;
            }
        }
    }
    
    write(STDOUT_FILENO, "\n", 1);
    close(fd);
}

void exec_stat(const char *file_path){
    struct stat sb;

    if(stat(file_path, &sb) == -1){
        perror("stat");
        return;
    }

    printf("File: %s\n", file_path);

    printf("Size: %ld\t Blocks: %ld\t IO Block: %ld\t", sb.st_size,sb.st_blocks,sb.st_blksize);
    if(S_ISREG(sb.st_mode)) printf("regular file\n");
    else if(S_ISDIR(sb.st_mode)) printf("directory\n");

    printf("Device: %d,%d\t Inode: %lu\t Links: %lu\n", major(sb.st_dev),minor(sb.st_dev), sb.st_ino,sb.st_nlink);

    printf("Access: (0%o/", sb.st_mode & 0777);

    printf((S_ISDIR(sb.st_mode)) ? "d" : "-");
    printf((sb.st_mode & S_IRUSR) ? "r" : "-");
    printf((sb.st_mode & S_IWUSR) ? "w" : "-");
    printf((sb.st_mode & S_IXUSR) ? "x" : "-");
    printf((sb.st_mode & S_IRGRP) ? "r" : "-");
    printf((sb.st_mode & S_IWGRP) ? "w" : "-");
    printf((sb.st_mode & S_IXGRP) ? "x" : "-");
    printf((sb.st_mode & S_IROTH) ? "r" : "-");
    printf((sb.st_mode & S_IWOTH) ? "w" : "-");
    printf((sb.st_mode & S_IXOTH) ? "x" : "-");

    printf(")\t");
    printf("Uid: (%d)\t Gid: (%d)\n", sb.st_uid,sb.st_gid);

    printf("Access: %s",ctime(&sb.st_atime));
    printf("Modify: %s",ctime(&sb.st_mtime));
    printf("Change: %s",ctime(&sb.st_ctime));
}

void show_prompt(){
    int uid = getuid();
    struct passwd *pw = getpwuid(uid);
    char *user_name;

    if(pw == NULL)
        user_name = "unknown";
    else
        user_name = pw->pw_name;

    char cwd[MAX_PATH_SIZE];
    getcwd(cwd, sizeof(cwd));

    printf("\033[1;32m%s\033[0m", user_name);
    printf(":\033[1;34m%s\033[0m$ ", cwd);

    fflush(stdout);
}

void empty_function(int sig) {
    (void)sig;
    signal(SIGTSTP, empty_function);
    signal(SIGINT, empty_function); 
}

int main(){
    signal(SIGTSTP, empty_function);
    signal(SIGINT, empty_function); 
    while(1){
        show_prompt();

        char *cmd_line = NULL;
        size_t size = 0;
        ssize_t len_line;
        
        errno = 0;
        len_line = getline(&cmd_line, &size, stdin);
        if(len_line == -1){
            if (errno == EINTR) {
                clearerr(stdin); 
                printf("\n");   
                free(cmd_line); 
                continue;        
            }

            printf("\n");
            free(cmd_line);
            break;
        }

        char *argv[MAX_ARGS];
        int argc = 0;

        char arg_buf[1024];
        int pos = 0;

        int in_qoutes = 0;
        printf("%s",cmd_line);
        fflush(stdout);
        for(int i = 0; i < len_line; i++){
            char c = cmd_line[i];

            if(c == '"'){
                in_qoutes = !in_qoutes;
                continue;
            }

            if((c == ' ' || c == '\n' || c == '\t') && !in_qoutes){
                if(pos > 0){
                    arg_buf[pos] = '\0';
                    argv[argc] = strdup(arg_buf);
                    argc++;
                    pos = 0;
                }
            }
            else{
                arg_buf[pos] = c;
                pos++;
            }
        }

        if(pos > 0){
            arg_buf[pos] = '\0';
            argv[argc] = strdup(arg_buf);
            argc++;
        }
        argv[argc] = NULL;
        
        if(argc == 0){
            free(cmd_line);
            continue;
        }


        if(strcmp(argv[0], "cd") == 0){
            if(argc > 1){
                exec_cd(argv[1]);
            }
            else{
                chdir(getenv("HOME"));
            }
        }
        else if(strcmp(argv[0], "exit") == 0){
            if(argc >= 2){
                int code = atoi(argv[1]);
                for(int i = 0; i < argc; i++) free(argv[i]);
                free(cmd_line);
                exit(code);
            }
            else{
                for(int i = 0; i < argc; i++) free(argv[i]);
                free(cmd_line);                
                exit(0);
            }
        }
        else if(strcmp(argv[0], "help") == 0){
            printf("Microshell - Simple Linux Shell\n");
            printf("Author: Kiryl Kavaliou\n\n");
            printf("Built-in commands:\n");
            printf("  cd [path]    Change the current working directory.\n");
            printf("               Supports '~' (home) and '..' (parent directory).\n");
            printf("  exit [code]  Terminate the shell with an optional exit code.\n");
            printf("  help         Display this information.\n");
            printf("  tail [file]  Output the last part of files (default 3 lines).\n");
            printf("               Usage: tail -n [num] [file] for custom lines.\n");
            printf("  stat [file]  Display file or file system status.\n");
            printf("               Shows size, permissions, inode, and timestamps.\n");
        }
        else if(strcmp(argv[0], "tail") == 0){
            if(argc < 2) {
                fprintf(stderr, "Error: tail must get arguments\n");
            }         
            else if(strcmp(argv[1], "-n") == 0){
                for(int i = 3; i < argc; i++){
                    if(argc > 3)
                        printf("==> %s <==\n", argv[i]);

                    exec_tail(argv[i], atoi(argv[2]));
                }
            }
            else{
                for(int i = 1; i < argc; i++){
                    if(argc > 2)
                        printf("==> %s <==\n", argv[i]);
                    
                    exec_tail(argv[i], 3);
                }
            }
        }
        else if(strcmp(argv[0], "stat") == 0){
            if(argc < 2){
                fprintf(stderr, "Error: stat must get arguments\n");
            }

            for(int i = 1; i < argc; i++){
                exec_stat(argv[i]);
            }
        }
        else{
            pid_t child_id = fork();
            if(child_id == 0){  
                signal(SIGTSTP, SIG_DFL); 
                signal(SIGINT, SIG_DFL);    

                execvp(argv[0], argv);
                
                if(errno == ENOENT){
                    fprintf(stderr, "%s: command not found\n", argv[0]);
                    exit(127);
                }
                else{
                    perror(argv[0]);
                    exit(126);    
                }
            }
            else {   
                int status;

                waitpid(child_id, &status, WUNTRACED);

                if(WIFSTOPPED(status)){
                    printf("\n[%d]+ Stopped\n", child_id);
                }
                else if(WIFSIGNALED(status)){
                    printf("\n");
                }
            }
        }

        for(int i = 0; i < argc; i++) free(argv[i]);
        free(cmd_line);
    }
}