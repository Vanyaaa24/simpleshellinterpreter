#include <stdio.h>  //for printf, perror
#include <stdlib.h> // exit, malloc, free, getenv
#include <unistd.h> // getcwd, chdir, fork.....
#include <string.h> // strlen, strcpy....
#include <readline/readline.h> // readline
#include <readline/history.h> // history
#include <sys/types.h> // pid_t
#include <sys/wait.h> // waitpid

#include <signal.h> // signal handling


#define MAX 1024
#define MAX_BG 100

typedef struct {     
    int pid;
    char command[1024];
} bg_job;

bg_job bg_jobs[MAX_BG];
int bg_count = 0;

void handle_sigint(int sig) {
    printf("\n");  // Move to a new line
    // Print prompt again so user knows shell is still running
    char cwd[MAX];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        char hostname[MAX];
        gethostname(hostname, sizeof(hostname));
        char *username = getlogin();
        printf("%s@%s:%s$ ", username ? username : "user", hostname, cwd);
    } else {
        printf("vanyasingla@linux201:~/CSC360/p1$ ");
    }
    fflush(stdout);
}

void sigchld_handler(int signum) {
    int status;
    pid_t pid;
    // Reap all terminated children
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        //printf("Reaped child process %d\n", pid);
        for(int i = 0; i < bg_count; i++) {
            if(bg_jobs[i].pid == pid) {printf("\n%d: %s has terminated\n", pid, bg_jobs[i].command);
                
                // Shift remaining jobs left
                for(int j = i; j < bg_count - 1; j++) {
                    bg_jobs[j] = bg_jobs[j + 1];
                }
                bg_count--;
                break;
            }
        }



    }
    //printf("\n%d: %s has terminated.\n", pid, bg_jobs[i].command);
    fflush(stdout); // Ensure prompt appears correctly
}
/////////BG COMMANDS///////
/////NEED TO EDIT AGIN//////    

////////Keep track of background jobs; each coomaind has a pid and command string//////




// Remove finished background jobs from list
void cleanup_bg_jobs() {
    int i = 0;
    while(i < bg_count) {
        int status;
        pid_t ret = waitpid(bg_jobs[i].pid, &status, WNOHANG);
        if(ret > 0) { // child finished
            // shift remaining jobs left
            for(int j = i; j < bg_count - 1; j++) {
                bg_jobs[j] = bg_jobs[j + 1];
            }
            bg_count--;
        } else {
            i++;
        }
    }
}


////////////;;;;;;;;;REMOVE THIS MAYBE AFTER TUTORIALS OR ASK TA;;;;;;/////////////
int main(){

    signal(SIGINT, handle_sigint); //ignore SIGINT in the shell
    signal(SIGTSTP, SIG_IGN); //ignore SIGTSTP in the shell 
    signal(SIGCHLD, sigchld_handler); //handle terminated child processes
    
    printf("Shell starting...!\n");
    char *username;
    char hostname [MAX];
    char curr_dir[MAX];


    username = getlogin();
    if(gethostname(hostname, MAX) != 0){
        perror("gethostname error");
        strcpy(hostname, "unknown");
    }

    while(1){
       
        cleanup_bg_jobs(); // Clean up finished background jobs at the start of each loop

        if(getcwd(curr_dir, MAX) == NULL){
            perror("getcwd error; No such file or directory");
            strcpy(curr_dir, "unknown");
        }

        char prompt[4096];
        snprintf(prompt, sizeof(prompt), "%s@%s:%s$ ", username, hostname, curr_dir);   


        // Always print newline before prompt (for background process output)
        printf("\n");
        fflush(stdout);


        char *input = readline(prompt);

        if(input == NULL){ //if ctrl-d is pressed
            printf("\n");
            break;  //exit the shell
        }


        if(strlen(input) != 0){
            add_history(input);
        }
        else{
            free(input);
            continue;
        }

       //tokesize  input into commands and arguments
       char *args[MAX];
       int i =0;
       char *token = strtok(input, " ");
        while(token != NULL && i < MAX-1){
            args[i++] = token;
            token = strtok(NULL, " ");
        }
        args[i] = NULL; //null terminate the array of tokens
        

        if(i == 0) { free(input); continue; }

        //check for built-in commands: cd, exit
        if(strcmp(args[0],"exit")==0){
            free(input);
            printf("Exiting the shell\n");
            break;
        }

        if(strcmp(args[0],"cd")==0){
            char *dir = args[1];
            if(dir == NULL||strcmp(dir, "~")==0){
                dir = getenv("HOME"); //go to home directory

            }

            if(chdir(dir) != 0){
                perror("chdir error");
            }

            free(input);
            continue;   
        }

        if(strcmp(args[0], "bglist") == 0) {
            cleanup_bg_jobs(); // Clean up finished background jobs
            if(bg_count == 0) {
                printf("No background processes.\n");
                // free(input);
                // continue;
            }
            //printf("Background processes:\n");
            else{
                for(int j = 0; j < bg_count; j++) {
                    printf("%d: %s\n", bg_jobs[j].pid, bg_jobs[j].command);
                printf("Total background jobs: %d\n", bg_count);
                }
            }
            free(input);
            continue;
        }

      
        //Background execution handling

        int background =0;

        if(strcmp(args[0], "bg")==0){
            background = 1; //marked for background execution
            for(int j =0; j<i-1; j++){
                args[j] = args[j+1]; //shift arguments left to remove "bg"
            }
            args[i-1] = NULL; //null terminate the array of tokens
            i--; //decrease argument count
        }

        if(i>0 && strcmp(args[i-1], "&")==0){
            background = 1; //marked for background execution
            args[i-1] = NULL; //remove & from the arguments list
            i--; //decrease argument count
        }
        
        //fork a child process to execute the command
        int pid = fork();

        if(pid==0){ //child process
            
            signal(SIGINT, SIG_DFL); //reset SIGINT to default in child
            signal(SIGTSTP, SIG_DFL); //reset SIGTSTP to default in child

            if(background){
                // freopen("/dev/null", "w", stdout);
                // freopen("/dev/null", "w", stderr);
                char filename[256];
                snprintf(filename, sizeof(filename), "bg_%d.txt", getpid());
                FILE *fp = freopen(filename, "w", stdout); //redirecting file output to bg_pid.txt
                if (fp == NULL) {
                    perror("freopen error");
                    exit(1);
                }
                fp = freopen(filename, "w", stderr); //redirecting error output to bg_pid.txt
                if (fp == NULL) {
                    perror("freopen error");
                    exit(1);
                }

            }

            if(execvp(args[0], args) < 0){
                perror(args[0]);
                exit(1);
            }
        }
        else if(pid < 0){
            perror("fork error");
        }
        else{ //parent process
            if(!background){
               // printf("Parent waiting for child %d to terminate\n", pid);
                int status;
                waitpid(pid, &status, 0); //wait for the child process to finish
            }
            else{
               // printf("Parent not waiting for child %d\n", pid);
                if(bg_count < MAX_BG) {
                    bg_jobs[bg_count].pid = pid;
                    //snprintf(bg_jobs[bg_count].command, sizeof(bg_jobs[bg_count].command), "%s", args[0]);
                    /////new/////
                    char cmd_str[MAX] = "";
                    for(int j = 0; args[j] != NULL; j++) {
                        strcat(cmd_str, args[j]);
                        if(args[j+1] != NULL) strcat(cmd_str, " ");
                    }
                    //bg_jobs[bg_count].pid = pid;
                    strcpy(bg_jobs[bg_count].command, cmd_str);

                    bg_count++;
                    printf("[%d] started in background\n", pid); 
                    fflush(stdout);   
                } else {
                    printf("Background job limit reached!\n");
                }
            }
        }
        free(input); //free the memory allocated by readline 
        
    }
    printf("Exiting the shell.!\n");
    return 0;
}
