/* get_num.c

   Functions to process numeric command-line arguments.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>
#include "get_num.h"

/* Print a diagnostic message that contains a function name ('fname')
   the value of a command-line argument ('arg'), the name of that
   command-line argument ('name'), and a diagnostic error message ('msg')
*/
static void
gnFail (const char *fname, const char *msg, const char *arg, const char *name)
{
  fprintf (stderr, "%s error", fname);
  if (name)
    fprintf (stderr, " (in %s)", name);
  fprintf (stderr, ": %s\n", msg);
  if (arg && *arg)
    fprintf (stderr, "	offending text: %s\n", arg);

  exit (EXIT_FAILURE);
}

static long
getNum (const char *fname, const char *arg, int flags, const char *name)
{
  long res;
  char *endptr;
  int base;

  if (!arg || !*arg)
    gnFail (fname, "null or empty string", arg, name);
  base = (flags & GN_ANY_BASE) ? 0 : (flags & GN_BASE_8) ? 8 :
    (flags & GN_BASE_16) ? 16 : 10;
  errno = 0;
  res = strtol (arg, &endptr, base);
  if (errno)
    gnFail (fname, "strtol() failed", arg, name);

  if (*endptr)
    gnFail (fname, "nonnumeric characters", arg, name);
  if ((flags & GN_NONNEG) && res < 0)
    gnFail (fname, "negative value not allowed", arg, name);
  if ((flags & GN_GT_0) && res <= 0)
    gnFail (fname, "value must be > 0", arg, name);

  return res;
}

long
getLong (const char *arg, int flags, const char *name)
{
  return getNum ("getLong", arg, flags, name);
}

int
getInt (const char *arg, int flags, const char *name)
{
  long res = getNum ("getLong", arg, flags, name);
  if (res > INT_MAX || res < INT_MIN)
    gnFail ("getInt", "integer out of range", arg, name);
  return (int) res;
}
