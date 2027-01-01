/* Linked into every program. Makes stdout and stderr unbuffered so a prompt
 * printed without a newline shows up before scanf() waits for input.
 * The runner batches writes on the JavaScript side. */
#include <stdio.h>

__attribute__((constructor)) static void playground_init(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    setvbuf(stderr, NULL, _IONBF, 0);
}
