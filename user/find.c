#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "user/user.h"

void getname(char *dst, char *src) {
  memmove(dst, src, DIRSIZ);
  dst[DIRSIZ] = 0;
  for (int i = DIRSIZ - 1; i >= 0; i--) {
    if (dst[i] == ' ' || dst[i] == 0)
      dst[i] = 0;
    else
      break;
  }
}

void find(char *path) {
  char buf[512], filename[DIRSIZ+1];
  int fd;
  struct stat st;
  struct dirent de;

  if ((fd = open(path, O_RDONLY)) < 0) {
    fprintf(2, "find: cannot open %s\n", path);
    return;
  }

  if (fstat(fd, &st) < 0) {
    fprintf(2, "find: cannot stat %s\n", path);
    close(fd);
    return;
  }

  if (st.type != T_DIR) {
    close(fd);
    return;
  }

  strcpy(buf, path);
  int len = strlen(buf);
  buf[len] = '/';
  buf[len+1] = 0;

  while (read(fd, &de, sizeof(de)) == sizeof(de)) {

    if (de.inum == 0)
      continue;

    getname(filename, de.name);
    if (!strcmp(filename, ".") || !strcmp(filename, ".."))
      continue;

    strcpy(buf + len + 1, filename);

    struct stat st2;
    if (stat(buf, &st2) < 0)
      continue;

    printf("%s\n", buf);

    if (st2.type == T_DIR)
      find(buf);
  }

  close(fd);
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(2, "Usage: find <path>\n");
    exit(1);
  }

  find(argv[1]);
  exit(0);
}
