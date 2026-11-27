#ifdef __SWITCH__
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <pwd.h>
#include <signal.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int posix_memalign(void **memptr, size_t alignment, size_t size) {
    if (!memptr || alignment == 0 || (alignment & (alignment - 1)) != 0 ||
        (alignment % sizeof(void *)) != 0) {
        return EINVAL;
    }
    if (size == 0) {
        *memptr = NULL;
        return 0;
    }
    void *p = aligned_alloc(alignment, ((size + alignment - 1) / alignment) * alignment);
    if (!p) {
        return ENOMEM;
    }
    *memptr = p;
    return 0;
}

long sysconf(int name) {
    switch (name) {
#if defined(_SC_PAGESIZE)
        case _SC_PAGESIZE:
#elif defined(_SC_PAGE_SIZE)
        case _SC_PAGE_SIZE:
#endif
            return 4096;
#ifdef _SC_NPROCESSORS_CONF
        case _SC_NPROCESSORS_CONF:
#endif
#ifdef _SC_NPROCESSORS_ONLN
        case _SC_NPROCESSORS_ONLN:
#endif
            return 4;
#ifdef _SC_PHYS_PAGES
        case _SC_PHYS_PAGES:
            return (1024L * 1024L * 1024L) / 4096L;
#endif
#ifdef _SC_AVPHYS_PAGES
        case _SC_AVPHYS_PAGES:
            return (512L * 1024L * 1024L) / 4096L;
#endif
        default:
            errno = EINVAL;
            return -1;
    }
}

int flock(int fd, int operation) {
    (void)fd;
    (void)operation;
    return 0;
}

int dirfd(void *dirp) {
    (void)dirp;
    errno = ENOSYS;
    return -1;
}

int fstatat(int dirfd_val, const char *pathname, struct stat *statbuf, int flags) {
    (void)dirfd_val;
    (void)flags;
    return stat(pathname, statbuf);
}

int getpwuid_r(uid_t uid, struct passwd *pwd, char *buf, size_t buflen, struct passwd **result) {
    (void)uid;
    (void)pwd;
    (void)buf;
    (void)buflen;
    if (result) {
        *result = NULL;
    }
    return 0;
}

int pthread_sigmask(int how, const sigset_t *set, sigset_t *oldset) {
    (void)how;
    (void)set;
    if (oldset) {
        sigemptyset(oldset);
    }
    return 0;
}

uid_t getuid(void) { return 0; }
uid_t geteuid(void) { return 0; }
gid_t getgid(void) { return 0; }
gid_t getegid(void) { return 0; }
#endif
