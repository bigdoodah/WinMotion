// SPDX-License-Identifier: MIT
#define ALLY_X_NATIVE_EXPORTS
#include "AllyXMotionNative.h"
#include "AllyXMotion.h"
#include <algorithm>

int AllyXNativeIsSupported() {
    try { return AllyXMotion::Reader::IsAllyX() ? 1 : 0; }
    catch (...) { return 0; }
}
void* AllyXNativeCreate() {
    try { return new AllyXMotion::Reader; }
    catch (...) { return nullptr; }
}
void AllyXNativeDestroy(void* reader) {
    try { delete static_cast<AllyXMotion::Reader*>(reader); }
    catch (...) {}
}
int AllyXNativeRead(void* reader, AllyXNativeSample* sample, uint32_t size) {
    if (!sample || size != sizeof(AllyXNativeSample)) return 0;
    *sample = {};
    if (!reader) return 0;
    try {
        const auto value = static_cast<AllyXMotion::Reader*>(reader)->Read();
        std::copy(value.acceleration.begin(), value.acceleration.end(), sample->acceleration);
        std::copy(value.rotation.begin(), value.rotation.end(), sample->rotation);
        sample->timestamp_us = value.timestamp_us;
        sample->sequence = value.sequence;
        sample->valid = value.valid ? 1U : 0U;
        sample->fresh = value.fresh ? 1U : 0U;
        return 1;
    } catch (...) { return 0; }
}
