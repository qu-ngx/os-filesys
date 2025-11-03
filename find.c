#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>

static void goTo(const char *currPath) {
    struct stat st;
    if (lstat(currPath, &st) == -1) {
        perror("lstat");
        return;
    }

    printf("%s\n", currPath);

    if (!S_ISDIR(st.st_mode)) return; 

    DIR *dirPtr = opendir(currPath);
    if (dirPtr == NULL) {
        perror("opendir");
        return;
    }


    closedir(dirPtr);
}

int main(int argc, char *argv[]) {
    const char *start = "."; 

    // if there is > 1 argument (ie: ./find /qungx)
    if (argc > 1) {
        start = argv[1];
    }

    goTo(start);
    return 0;
}
