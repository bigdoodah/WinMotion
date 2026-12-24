// SPDX-License-Identifier: MIT
#pragma once
#include <stdint.h>

#if defined(ALLY_X_NATIVE_EXPORTS)
#define ALLY_X_API __declspec(dllexport)
#else
#define ALLY_X_API __declspec(dllimport)
#endif

// Fixed C ABI between Eden's MinGW runtime and the Windows SDK sensor library.
struct AllyXNativeSample {
    float acceleration[3];
    float rotation[3];
    int64_t timestamp_us;
    uint64_t sequence;
    uint32_t valid;
    uint32_t fresh;
};
extern "C" {
ALLY_X_API int AllyXNativeIsSupported();
ALLY_X_API void* AllyXNativeCreate();
ALLY_X_API void AllyXNativeDestroy(void* reader);
ALLY_X_API int AllyXNativeRead(void* reader, AllyXNativeSample* sample, uint32_t size);
}
