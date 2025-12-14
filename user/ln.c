#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int symbolic = 0;  // 是否使用软链接
  int argi = 1;      // 当前处理到的参数下标

  // 允许两种用法：
  // 1) ln old new
  // 2) ln -s old new
  if(argc < 3){
    fprintf(2, "Usage: ln [-s] old new\n");
    exit(1);
  }

  // 判断是否有 -s
  if(strcmp(argv[1], "-s") == 0){
    symbolic = 1;
    argi++;          // 跳过 "-s"
  }

  // 检查剩余参数是否正好是 old new 两个
  if(argc - argi != 2){
    fprintf(2, "Usage: ln [-s] old new\n");
    exit(1);
  }

  char *old = argv[argi];
  char *new = argv[argi+1];

  int r;
  if(symbolic){
    // 软链接：调用 symlink
    r = symlink(old, new);
  } else {
    // 硬链接：保持原来的行为
    r = link(old, new);
  }

  if(r < 0){
    if(symbolic)
      fprintf(2, "ln: symlink %s -> %s failed\n", old, new);
    else
      fprintf(2, "ln: link %s -> %s failed\n", old, new);
    exit(1);
  }

  exit(0);
}
