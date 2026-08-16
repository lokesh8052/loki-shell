#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
int main(){
    char *input=NULL;
    size_t size=0;
    while(1){
        printf("loki's shell$ ");
        fflush(stdout);
        getline(&input,&size,stdin);
        input[strcspn(input, "\n")] = '\0';
        if(strcmp(input, "exit") == 0)break;
        pid_t pid=fork();
        if(pid<0){
            perror("Fork:");
        }
        else if(pid==0){
            char *argv[]={input,NULL};
            execvp(input,argv);
            perror("Argv:");
            exit(1);
        }
        else waitpid(pid, NULL, 0);
    }
    free(input);
    return 0;
}