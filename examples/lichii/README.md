# Lichii integrations

These opt-in adapters preserve keyboard and gamepad input, plus existing SDL
and DSU motion choices. The WinMotion selection binds motion only. Use a fresh
source checkout. The patches are alternatives to the original toolkit patch,
not something to apply on top of it or to a binary ZIP.

| Example patch | Upstream and pinned commit |
| --- | --- |
| `lichii-build386-winmotion.patch` | [zortos293/Lichii build-386](https://github.com/zortos293/Lichii/tree/00f580a94b3e368b1502727e98cdd6ad80b000cf), `00f580a94b3e368b1502727e98cdd6ad80b000cf` |
| `lichii-ally-pr5-winmotion.patch` | [Syyrhc/Lichii-Ally PR #5 base](https://github.com/Syyrhc/Lichii-Ally/tree/6d20d651a2165b3c6408c7a6b2223c3464f79dcf), `6d20d651a2165b3c6408c7a6b2223c3464f79dcf` |

## Later Lichii builds

The [596 patch](lichii-build596-winmotion.patch) is the motion adapter used by the build manager for build 596 (`bacd3eeb4ba4e33197e0f977fc485105993f0b02`) and 650 (`4c0e80cc9aa08c643a92ddb6eb5ec3df748049df`). Use this instead of the 386 patch for those checkouts. It excludes the updater and shared-profile changes. Check the patch against your precise source before building. The hardware report for 386 covers that build only.

## Applying one patch

From the pinned emulator checkout, using an absolute path to WinMotion:

```powershell
$wm = (Resolve-Path ../WinMotion).Path
$patch = Join-Path $wm 'examples/lichii/lichii-build386-winmotion.patch'
git rev-parse HEAD
git apply --check --index $patch
# Continue only if the commit matches above and the check exits 0.
git apply --index $patch
```

Use the pinned project's normal Windows x64 build environment, dependencies
and CMake arguments. Add `-DENABLE_WINDOWS_MOTION=ON` and
`"-DWINMOTION_SOURCE_DIR=$wm"` to its configure command. Build a regular
Release first. No optimization, renderer or profile flags are changed here.
Use an upstream PGO profile only when its source and toolchain match, and
review profile mismatch warnings. This example does not supply or validate
a PGO build.

Open the controller settings, keep the usual button device, enable motion
and right-click a motion binding. Choose **Use built-in Windows motion**
when the sensor pair has reported. Save
and reload settings. Test in a motion-capable title as described in
[the hardware checklist](../../docs/HARDWARE.md). The patch carries PR #5's
per-handle HID fix and synthetic fixture. It is independent of any renderer
change. To inspect only the library call site, see the new
`src/input_common/drivers/windows_motion.cpp` in the patch.
