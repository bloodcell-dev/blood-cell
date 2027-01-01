// Stand-in for torch.c so `blood test` links on a Mac. 0 means "no flash unit".
#include <stdbool.h>
#include <stdint.h>

int32_t flashlight_torch_set(bool on) {
    (void)on;
    return 0;
}
