#include <orbis/libkernel.h>
#include <sys/stat.h>
#include <unistd.h>

/* OpenJazz checks search paths before opening files. */
int __wrap_access(const char *path, int mode) {
    struct stat status;
    if (sceKernelStat(path, &status) < 0)
        return -1;
    if ((mode & R_OK) && !(status.st_mode & 0444))
        return -1;
    if ((mode & W_OK) && !(status.st_mode & 0222))
        return -1;
    return 0;
}
