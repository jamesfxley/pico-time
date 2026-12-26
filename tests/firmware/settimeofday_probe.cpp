// SPDX-License-Identifier: MIT
// The linked POSIX setter must reach the validated library store (AR-4).
#include <cerrno>

#include <sys/time.h>

#include "pico_time/time_sync/time_sync.hpp"

int main() {
    // Reference the library clock as a firmware consumer does.
    if (pico_time::is_time_synchronized()) {
        return 1;
    }
    errno = 0;
    return settimeofday(nullptr, nullptr) == -1 && errno == EINVAL ? 0 : 1;
}
