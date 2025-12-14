// Simple grep.  Only supports ^ . * $ operators.
// Now extended to support -i (case-insensitive matching)

#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

char buf[1024];
int match(char*, char*, int);
int matchhere(char*, char*, int);
int matchstar(int, char*, char*, int);

// lowercase helper
char lower(char c) {
  if (c >= 'A' && c <= 'Z')
    return c - 'A' + 'a';
  return c;
}

void
grep(char *pattern, int fd, int insensitive)
{
  int n, m;
  char *p, *q;

  m = 0;
  while ((n = read(fd, buf+m, sizeof(buf)-m-1)) > 0) {
    m += n;
    buf[m] = '\0';
    p = buf;
    while ((q = strchr(p, '\n')) != 0) {
      *q = 0;
      if (match(pattern, p, insensitive)) {
        *q = '\n';
        write(1, p, q+1 - p);
      }
      p = q+1;
    }
    if (m > 0) {
      m -= p - buf;
      memmove(buf, p, m);
    }
  }
}

int
main(int argc, char *argv[])
{
  int fd, i;
  int insensitive = 0;
  char *pattern;
  int argi = 1;

  if (argc <= 1) {
    fprintf(2, "usage: grep [-i] pattern [file ...]\n");
    exit(1);
  }

  // check if first argument is "-i"
  if (strcmp(argv[1], "-i") == 0) {
    insensitive = 1;
    if (argc <= 2) {
      fprintf(2, "usage: grep [-i] pattern [file ...]\n");
      exit(1);
    }
    pattern = argv[2];
    argi = 3;
  } else {
    pattern = argv[1];
    argi = 2;
  }

  // no file → read from stdin
  if (argi >= argc) {
    grep(pattern, 0, insensitive);
    exit(0);
  }

  for (i = argi; i < argc; i++) {
    if ((fd = open(argv[i], O_RDONLY)) < 0) {
      printf("grep: cannot open %s\n", argv[i]);
      exit(1);
    }
    grep(pattern, fd, insensitive);
    close(fd);
  }
  exit(0);
}

// =======================
// Regular Expression Matching (With Case Option)
// =======================

int
match(char *re, char *text, int insensitive)
{
  if (re[0] == '^')
    return matchhere(re+1, text, insensitive);

  do {
    if (matchhere(re, text, insensitive))
      return 1;
  } while (*text++ != '\0');

  return 0;
}

int
matchhere(char *re, char *text, int insensitive)
{
  if (re[0] == '\0')
    return 1;

  if (re[1] == '*')
    return matchstar(re[0], re+2, text, insensitive);

  if (re[0] == '$' && re[1] == '\0')
    return *text == '\0';

  if (*text != '\0' &&
     (re[0] == '.' ||
      (insensitive ? lower(re[0]) == lower(*text) : re[0] == *text)))
    return matchhere(re+1, text+1, insensitive);

  return 0;
}

int
matchstar(int c, char *re, char *text, int insensitive)
{
  do {
    if (matchhere(re, text, insensitive))
      return 1;
  } while (*text != '\0' &&
           (c == '.' ||
            (insensitive ? lower(c) == lower(*text) : c == *text)) &&
           text++);

  return 0;
}
