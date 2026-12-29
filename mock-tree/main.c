#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <string.h>
#include <sys/types.h>

int walk(char* work){
  DIR *dir;
  dir = opendir(work);
  if(dir == NULL) {
    return -1;
  }
  struct dirent *dent;
  while((dent = readdir(dir)) != NULL){
    char* name = dent->d_name;
    if(strcmp(name, ".") == 0 || strcmp(name, "..") == 0){
      continue;
    }
    unsigned int type = dent->d_type;
    char* fullpath= realpath(work, NULL);
    strcat(fullpath, "/");
    strcat(fullpath, name);
    //printf(fullpath);
    printf("%s\n", name);
    if(type == DT_DIR){
      walk(fullpath);
    }
  }
  return 0;
}

int main(int argc, char *args[]) {
  char* work = ".";
  if(argc > 1){
    work = args[1];
  }
  return walk(work);
}
