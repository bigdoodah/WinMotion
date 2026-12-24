# Azahar 2127.0.1 motion provider

Target: [Azahar 2127.0.1](https://github.com/azahar-emu/azahar/releases/tag/2127.0.1),
commit `fd4c9abd98345dbefff9cef07aadaf61ee1f683d`.

Apply the patch to a clean checkout at that revision with
`git apply --check <patch>` and then `git apply --index <patch>`. Configure
the Windows x64 desktop build with `-DENABLE_AZAHAR_WINMOTION=ON` and
`-DWINMOTION_SOURCE_DIR=<absolute path to WinMotion>`. The
[upstream Windows MSVC recipe](https://github.com/azahar-emu/azahar/blob/fd4c9abd98345dbefff9cef07aadaf61ee1f683d/.github/workflows/build.yml)
shows the dependencies. Use an MSVC developer environment and the upstream
bundled Qt defaults. The tested preview used OpenGL and
`-DENABLE_FFMPEG=OFF -DENABLE_VULKAN=OFF` to reduce build dependencies.
The patch itself does not change renderer defaults.

In **Controls → Motion / Touch**, select **Built-in Windows motion (WinMotion)**.
Keep normal buttons, sticks and touch bindings. In **Ocarina of Time 3D**,
enable **Motion Control** and try first-person aiming. This provider reads
the built-in Windows sensors in-process, without DSU or a virtual controller.

Windows x64 build and adapter tests passed. A tester confirmed in-game
aiming and successful sleep/wake on a 2024 ROG Ally X. This is a
community preview, not a feature of the upstream Azahar release.
