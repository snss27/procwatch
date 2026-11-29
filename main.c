#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

#define PARSE_PID_ERROR (-1L)

long parsePidFromArgv(int argc, char *argv[]);

int main(int argc, char *argv[]){
    long pid = parsePidFromArgv(argc, argv);
    if (pid == PARSE_PID_ERROR) return EXIT_FAILURE;

    printf("pid = %ld\n", pid);

    return 0;
}

long parsePidFromArgv(int argc, char *argv[]){
    if (argc != 2){
        fprintf(stderr, "Usage: %s <PID>\n", argv[0]);
        return PARSE_PID_ERROR;
    }

    errno = 0;
    const char *strPid = argv[1];
    char *end = NULL;
    long pid = strtol(strPid, &end, 10);

    if (errno == ERANGE){
        fprintf(stderr, "Invalid PID: %s\n", strPid);
        return PARSE_PID_ERROR;
    }

    if (end == strPid || *end != '\0' || pid <= 0){
        fprintf(stderr, "Usage: %s <PID>\n", argv[0]);
        return PARSE_PID_ERROR;
    }

    return pid;
}
