// user/stat.c
#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "kernel/fs.h"
#include "user/user.h"

char*
typestr(short type)
{
  switch(type){
  case T_FILE:    return "file";
  case T_DIR:     return "directory";
  case T_DEVICE:  return "device";
  case T_SYMLINK: return "symlink";
  default:        return "unknown";
  }
}

int
main(int argc, char *argv[])
{
  int follow = 1;      // 默认跟随符号链接
  char *path;
  int argi = 1;

  if(argc < 2){
    fprintf(2, "Usage: stat [-L] file\n");
    exit(1);
  }

  // 处理 -L 参数：stat -L file  ⇒ 不跟随 symlink
  if(strcmp(argv[1], "-L") == 0){
    follow = 0;
    argi = 2;
  }

  if(argc <= argi){
    fprintf(2, "Usage: stat [-L] file\n");
    exit(1);
  }

  path = argv[argi];

  int fd;
  if(follow){
    // 跟随符号链接：普通 open（不带 O_NOFOLLOW），用你改过的 sys_open 自动解引用
    fd = open(path, O_RDONLY);
  }else{
    // 不跟随符号链接：带 O_NOFOLLOW
    fd = open(path, O_RDONLY | O_NOFOLLOW);
  }

  if(fd < 0){
    fprintf(2, "stat: cannot open %s\n", path);
    exit(1);
  }

  struct stat st;
  if(fstat(fd, &st) < 0){
    fprintf(2, "stat: fstat failed on %s\n", path);
    close(fd);
    exit(1);
  }
  close(fd);

  printf("File:  %s\n", path);
  printf("Type:  %s (%d)\n", typestr(st.type), st.type);
  printf("Dev:   %d\n", st.dev);
  printf("Inode: %ld\n", (long)st.ino);
  printf("Size:  %ld bytes\n", (long)st.size);
  printf("Links: %d\n", st.nlink);

  exit(0);
}

