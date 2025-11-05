#include "kernel/types.h"
#include "kernel/fcntl.h"

#include "user/user.h"


int
main(int argc, char *argv[])
{
    int p_write[2];
    int p_read[2];
    pipe(p_write);
    pipe(p_read);
    int pid = fork();
    if(pid > 0){

        //fprintf(1,"parent: child=%d\n", pid);
        close(p_write[0]);
        close(p_read[1]);
        char send_byte[1];
        send_byte[0]=65;
        char rev_byte[1];

        write(p_write[1],send_byte,sizeof(send_byte));
        read(p_read[0],rev_byte,sizeof(rev_byte));

        fprintf(1,"%d: received pong\n",pid);
        pid = wait(0);

    } else if(pid == 0){
        int n;
        //fprintf(1,"child: exiting\n");
        close(p_write[1]);
        close(p_read[0]);
        char rev_byte[1];
        
        n=read(p_write[0],rev_byte,sizeof(rev_byte));
        fprintf(1,"%d: received ping\n",pid);
        write(p_read[1],rev_byte,n);

        exit(0);
    } else {
        fprintf(1,"fork error\n");
    }

    close(p_write[0]);
    close(p_write[1]);
    close(p_read[0]);
    close(p_read[1]);
    exit(0);
}