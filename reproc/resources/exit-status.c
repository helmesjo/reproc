#include <stdlib.h>

int main(int argc, const char **argv)
{
  if (argc < 2) {
    return 1;
  }

  return (int) strtoul(argv[1], NULL, 10);
}
