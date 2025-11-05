#include "kernel/param.h"
#include "kernel/types.h"
#include "user/user.h"


int 
main(int argc,char*argv[])
{
    char *xargv[MAXARG] = {0};
    if(argc<2)
    {
        fprintf(2, "trace: arguments error\n");
        exit(1);
    }
    
    int sys_num=atoi(argv[1]);
    trace(sys_num);
    for(int i=2;i<argc;i++ )
    {
        xargv[i-2]=argv[i];
    }

    int pid=fork();
    if(pid==0)
    {
        if(exec(argv[2],xargv)<0)
        {
            fprintf(2, "trace: exec fails with -1\n");
            exit(1);
        }
    }
    {
        wait(0);
    }
    exit(0);
}