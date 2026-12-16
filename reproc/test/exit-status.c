#include <reproc/reproc.h>

#include "assert.h"

static void exit_status(const char *status, int expected)
{
  int r = -1;

  reproc_t *process = reproc_new();
  ASSERT(process);

  const char *argv[] = { RESOURCE_DIRECTORY "/exit-status", status, NULL };

  r = reproc_start(process, argv, (reproc_options){ 0 });
  ASSERT_OK(r);

  r = reproc_wait(process, REPROC_INFINITE);
  ASSERT_EQ_INT(r, expected);

  // Tells the exit status apart from an error, even if negative.
  int exit_status = 0;
  r = reproc_exit_status(process, &exit_status);
  ASSERT_OK(r);
  ASSERT_EQ_INT(exit_status, expected);

  // The process has exited, so stopping it doesn't kill it again but returns
  // its exit status.
  reproc_stop_actions stop = { .first = { REPROC_STOP_KILL, 500 } };

  r = reproc_stop(process, stop);
  ASSERT_EQ_INT(r, expected);

  reproc_destroy(process);
}

int main(void)
{
  exit_status("3", 3);
#if defined(_WIN32)
  // An NTSTATUS, here an access violation, is negative as an `int`.
  exit_status("3221225477", (int) 0xC0000005);
#endif
}
