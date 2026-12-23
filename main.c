#define _GNU_SOURCE
#include <errno.h>
#include <sched.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mount.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/syscall.h>

#define STACK_SIZE (1024 * 1024)

struct config { char *rootfs; char **cmd; };

static int child_main(void *v) {
    struct config *c = v;
    if (mount(NULL, "/", NULL, MS_REC | MS_PRIVATE, NULL) == -1) { perror("private mounts"); return 1; }
    if (sethostname("mini-container", 14) == -1) { perror("sethostname"); return 1; }
    if (mount(c->rootfs, c->rootfs, NULL, MS_BIND | MS_REC, NULL) == -1) { perror("bind rootfs"); return 1; }
    if (chdir(c->rootfs) == -1) { perror("chdir rootfs"); return 1; }
    if (mkdir(".oldroot", 0755) == -1 && errno != EEXIST) { perror("mkdir .oldroot"); return 1; }
    if (syscall(SYS_pivot_root, ".", ".oldroot") == -1) { perror("pivot_root"); return 1; }
    if (chdir("/") == -1) { perror("chdir /"); return 1; }
    if (umount2("/.oldroot", MNT_DETACH) == -1) { perror("umount old root"); return 1; }
    if (rmdir("/.oldroot") == -1) { perror("remove old root"); return 1; }
    if (mount("proc", "/proc", "proc", MS_NOSUID|MS_NOEXEC|MS_NODEV, NULL) == -1) { perror("mount proc"); return 1; }
    fprintf(stderr,"MiniContainer: PID=%ld hostname=mini-container\n",(long)getpid());
    execv(c->cmd[0],c->cmd);
    perror("execv"); return 1;
}

int main(int argc,char **argv) {
    if(argc<2){fprintf(stderr,"Usage: sudo %s ROOTFS [ABSOLUTE_COMMAND [ARGS...]]\n",argv[0]);return 2;}
    char *root=realpath(argv[1],NULL);
    if(!root){perror("rootfs path");return 1;}
    if(access(root,R_OK|X_OK)==-1){perror("rootfs access");free(root);return 1;}
    char *fallback[]={"/bin/bash",NULL};
    struct config c={root,argc>2?&argv[2]:fallback};
    if(c.cmd[0][0]!='/'){fprintf(stderr,"Command must be an absolute path, e.g. /bin/bash\n");free(root);return 2;}
    char *stack=malloc(STACK_SIZE);
    if(!stack){perror("malloc");free(root);return 1;}
    int flags=CLONE_NEWUTS|CLONE_NEWPID|CLONE_NEWNS|SIGCHLD;
    pid_t pid=clone(child_main,stack+STACK_SIZE,flags,&c);
    if(pid==-1){perror("clone (run with sudo on a supported Linux VM)");free(stack);free(root);return 1;}
    int status;
    if(waitpid(pid,&status,0)==-1){perror("waitpid");free(stack);free(root);return 1;}
    free(stack);free(root);
    if(WIFEXITED(status))return WEXITSTATUS(status);
    if(WIFSIGNALED(status))return 128+WTERMSIG(status);
    return 1;
}
