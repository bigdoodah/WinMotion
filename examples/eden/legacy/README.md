# Eden 0.2.1 • original Ally X reader

Use the [Eden mirror](https://github.com/eden-emulator/mirror) at `58c1e20ee58efa3900ba616207d460886214480b` with submodules. This self-contained example uses an in-process DLL and predates the standalone WinMotion API. See the [reader license](Native/LICENSE.txt).

1. From this directory, in an x64 Visual Studio developer shell with Ninja, run `cmake -S Native -B native-build -G Ninja -DCMAKE_BUILD_TYPE=Release` and `cmake --build native-build`.
2. In the clean Eden checkout run `git apply --check <path-to-patch>` with the absolute path to [eden-native-motion.patch](eden-native-motion.patch). If successful, run `git apply --index <path-to-patch>`. This patch also includes MSYS2 path and resource compiler adjustments.
3. Follow Eden’s Windows build instructions for that revision. The original build used MSYS2 MinGW64, Clang and Ninja. Pass `-DALLY_X_NATIVE_LIBRARY=C:/path/to/native-build/AllyXMotionNative.lib` and `-DMSYS_ROOT_PATH=C:/path/to/msys64` using your actual paths.
4. Keep `AllyXMotionNative.dll` beside the emulator executable. [Enable motion in Eden](../../../docs/PLAY.md#eden).
