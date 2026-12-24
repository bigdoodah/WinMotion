# Eden integration

For the tested 0.2.1 build, see the [original Ally X reader](legacy/). The following is a separate integration.

## Mainline library example

The adapter targets [Eden at 1cd2ecd](https://github.com/eden-emulator/mirror/tree/1cd2ecd562c5679c3220129259b64d3f38b862cf),
full SHA `1cd2ecd562c5679c3220129259b64d3f38b862cf`. It is for Eden mainline,
not Eden NX2. It feeds the existing Eden motion input path without changing
guest HID implementation or renderer behavior.

From a clean checkout at that exact SHA:

```powershell
$wm = (Resolve-Path ../WinMotion).Path
$patch = Join-Path $wm 'examples/eden/eden-main-winmotion.patch'
git rev-parse HEAD
git apply --check --index $patch
# Continue only if the commit matches above and the check exits 0.
git apply --index $patch
```

Use [Eden's build instructions](https://git.eden-emu.dev/eden-emu/eden/) and
its normal Windows dependencies. Add `-DENABLE_WINDOWS_MOTION=ON` and
`"-DWINMOTION_SOURCE_DIR=$wm"` to the configure arguments. Keep regular SDL
or XInput for buttons and sticks and enable motion. Right-click a motion
binding and choose **Use built-in Windows motion** when available. Existing SDL and DSU bindings are
not overwritten until the native source is explicitly selected.

This patch passed Git application against the exact mirror revision. It has
not been compiled into Eden or validated in a game. Do not apply it blindly
to a newer commit, to Eden NX2 or to a release ZIP.
