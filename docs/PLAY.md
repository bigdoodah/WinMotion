# Motion setup and test notes

[WinMotion home](../README.md) · [Developer guide](DEVELOPERS.md) · [Hardware checks](HARDWARE.md)

These steps assume you already have an integrated Windows build. Save a copy of your current controller profile first. Choose a game with motion input and enable its motion option. Keep your usual button and stick mappings. For a clean test, close any DSU server or virtual motion controller.

### Lichii

Open controller settings, enable motion and right-click a motion binding. Select **Use built-in Windows motion**, then save and reload the profile. If the choice is unavailable, check that both Windows sensors report readings. Aim slowly, then stop and check that the camera settles.

We tested aiming and sleep/wake on Lichii 386. Later builds included 596, 650 and nightly revisions. The [integration notes](../examples/lichii/) distinguish the available source patches from those later packages.

### Eden

In the [0.2.1 custom build](../examples/eden/legacy/), keep AllyXMotionNative.dll beside Eden. Open **Emulation → Configure → Controls**, enable **Motion**, then right-click the binding and choose **Use Ally X native motion**. A Pro Controller has one binding. Paired Joy-Cons can share the same sensor, so they move together.

The [mainline example](../examples/eden/) uses the newer library and a different menu label. The 0.2.1 gameplay result does not establish that the mainline patch works in game.

### Azahar

In [2127.0.1](../examples/azahar/), open **Controls → Motion / Touch**. Choose **Built-in Windows motion (WinMotion)** as the provider. In *Ocarina of Time 3D*, enable **Motion Control** and try first-person aiming. This build passed both gameplay and sleep/wake testing on the Ally X.

### Dolphin

Follow the [Dolphin profile instructions](../examples/dolphin/). Keep XInput as the main device. Press the right stick to recenter pointing. The single sensor moves the Wii Remote. It cannot provide separate Nunchuk motion.

## Related tools

The **WinMotion build manager and updater** grew out of the work to keep custom Lichii builds current. These tools have their own version numbers. The public library archive does not include the updater.

**Ally X Gyro** is an optional, separate utility for managing sensor requests and recovery. On our Ally X, fine motion sometimes stopped reporting after Call of Duty. We did not establish the cause. A watcher waited for the game to close, requested a Bosch device reset and restarted the helper. In a December 2026 test, the same watcher returned to idle 25 seconds after the game closed. An open emulator or updater can delay recovery.

WinMotion itself needs no recovery service. The diagnostic does not perform that reset. For a problem report, first note whether sensor readings change during a deliberate tilt, then try toggling the input source and record whether it recovers.

[Share a gameplay test](https://github.com/bigdoodah/WinMotion/issues/new?template=gameplay.yml)
