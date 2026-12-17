#include <reproc/reproc.h>

#include "assert.h"

static void exit_status(int expected)
{
  int r = -1;

  reproc_t *process = reproc_new();
  ASSERT(process);

  // As unsigned, so a negative status reaches the resource as its 32-bit
  // Windows exit code.
  char status[16];
  snprintf(status, sizeof(status), "%u", (unsigned int) expected);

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
  // its exit status. The trailing no-op actions make `reproc_stop` return 0 if
  // it takes the exit status for a timeout.
  reproc_stop_actions stop = { .first = { REPROC_STOP_KILL, 500 } };

  r = reproc_stop(process, stop);
  ASSERT_EQ_INT(r, expected);

  reproc_destroy(process);
}

int main(void)
{
  exit_status(3);
#if defined(_WIN32)
  // Negative as an `int` (like an NTSTATUS from a crash), and equal to the
  // error that `reproc_stop` checks for.
  exit_status(REPROC_ETIMEDOUT);
#endif
}
