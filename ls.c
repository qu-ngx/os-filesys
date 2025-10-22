#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>

int main(int argc, char *argv[]) {
    int toggle = 0; // default mode (0): print only file names (./ls dir_name), mode (1): (./ls -l or ./ls -l dir_name)
    const char *currdir = ".";  

    DIR *dirPtr = opendir(currdir);
    if (dirPtr == NULL) {
        perror("opendir");
        return 1;
    }

    struct dirent *d;
    while ((d = readdir(dirPtr)) != NULL) {
        const char *name = d->d_name;

        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) continue; 

        if (!toggle) {
            printf("%s\n", name);
        } else {
        }
    }

    closedir(dirPtr);
    return 0;
}
