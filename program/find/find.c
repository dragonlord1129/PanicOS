#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

void search(const char *dir, const char *pattern) {
    struct dirent *entry;
    DIR *dp = opendir(dir);

    if (!dp) return;

    while ((entry = readdir(dp))) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        char path[1024];
        snprintf(path, sizeof(path), "%s/%s", dir, entry->d_name);

        struct stat st;
        if (stat(path, &st) == 0) {
            if (S_ISDIR(st.st_mode)) {
                search(path, pattern);  // recurse
            }
            if (strstr(entry->d_name, pattern)) {
                printf("%s\n", path);
            }
        }
    }
    closedir(dp);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s directory pattern\n", argv[0]);
        return 1;
    }
    search(argv[1], argv[2]);
    return 0;
}
