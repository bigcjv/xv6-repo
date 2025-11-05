#include "kernel/types.h"
#include "kernel/fcntl.h"

#include "user/user.h"



int
main(int argc, char *argv[])
{
    if(argc <2){
        fprintf(2, "error: sleep need at least one arguement");
        exit(1);
    }
    if(argc > 3){
        fprintf(2, "error: too many arguements");
        exit(1);
    }
    pause(atoi(argv[1]));
    exit(0);

}