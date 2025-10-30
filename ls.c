#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>

static void printPerms(mode_t mode) {
    char perms[11];
    perms[10] = '\0'; // null terminator
    perms[0] = S_ISDIR(mode) ? 'd' : '-'; 

    // owners
    perms[1] = (mode & S_IRUSR) ? 'r' : '-';
    perms[2] = (mode & S_IWUSR) ? 'w' : '-';
    perms[3] = (mode & S_IXUSR) ? 'x' : '-';

    // group
    perms[4] = (mode & S_IRGRP) ? 'r' : '-';
    perms[5] = (mode & S_IWGRP) ? 'w' : '-';
    perms[6] = (mode & S_IXGRP) ? 'x' : '-';

    // others
    perms[7] = (mode & S_IROTH) ? 'r' : '-';
    perms[8] = (mode & S_IWOTH) ? 'w' : '-';
    perms[9] = (mode & S_IXOTH) ? 'x' : '-';

    printf("%s", perms);
}

int main(int argc, char *argv[]) {
    int toggle = 0; // default mode (0): print only file names (./ls dir_name), mode (1): (./ls -l or ./ls -l dir_name)
    const char *currdir = ".";  

    if (argc > 1) {
        if (strcmp(argv[1], "-l") == 0) {
            toggle = 1;
            if (argc > 2) {
                currdir = argv[2];
            }
        } else {
            currdir = argv[1];
        }
    }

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
            char path[1024];
            snprintf(path, sizeof(path), "%s/%s", currdir, name);

            struct stat st;
            if (stat(path, &st) == -1) {
                perror("stat");
                continue;
            }

            printPerms(st.st_mode);
            printf(" %ld", (long)st.st_nlink);
            printf(" %d", st.st_uid);
            printf(" %d", st.st_gid);
            printf(" %ld", (long)st.st_size);
            printf(" %s\n", name);
        }
    }

    closedir(dirPtr);
    return 0;
}
