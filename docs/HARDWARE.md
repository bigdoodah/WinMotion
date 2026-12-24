# Test your Windows handheld

A sensor report is useful even without an emulator. For a Windows x64 diagnostic, open [WinMotion CI](https://github.com/bigdoodah/WinMotion/actions/workflows/ci.yml), sign in to GitHub and select a successful **main** push. Download **WinMotion-diagnostic-Windows-x64** under Artifacts if available. Extract it and open PowerShell in that folder. If the artifact has expired, [build from source](DEVELOPERS.md#build-and-run).

```powershell
.\winmotion-diagnose.exe --seconds 20 --interval-ms 10
```

Hold still for five seconds, tilt slowly, then rotate a little faster. Check whether both sensors appear and the counters advance. A quiet stationary sensor can be normal. [Send your result](https://github.com/bigdoodah/WinMotion/issues/new?template=hardware.yml), including failures. For the four emulator builds see [gameplay notes](PLAY.md).

## Library test coverage

| Hardware | Earlier evidence | WinMotion 0.1.0 status |
| --- | --- | --- |
| ASUS ROG Ally X (2024, RC72LA) | Physical test in both Lichii 386 and Azahar 2127.0.1 | In-game gyro and sleep/wake passed on one unit |
| ROG Ally, Xbox Ally / Xbox Ally X | No evidence for this extraction | Unverified |
| Legion Go, MSI Claw and other Windows handhelds | No evidence for this extraction | Unverified |
| PC without a sensor pair | Software simulates missing or partial inputs | Windows driver path unverified |
| Linux and macOS | No Windows Sensors API | Unsupported |

Start with a regular Release build on the Ally X, outside Armoury Crate.
Stop any external DSU servers or virtual motion controllers for the test.
Record the exact WinMotion and emulator SHA, Windows build, model, BIOS,
sensor driver version and toolchain. Do not include usernames, serial numbers,
game files, keys, or full private paths in a public report.

1. Run `winmotion-diagnose --seconds 20 --interval-ms 10`. Check detection
   for both sensors and report counters. If one is missing, document the
   driver and Windows Device Manager status rather than assuming all units
   of the same model behave alike.
2. Run with `--csv`. Hold steady for five seconds, then tilt and rotate
   about one axis at a time before returning to rest. Confirm gravity is
   roughly 1 g at rest and movement directions match. An approximate event
   rate is not an end-to-end latency metric. At rest check drift and confirm
   a reporting stall cannot keep applying an old turn rate.
3. In an integrated emulator, choose its [motion setting](PLAY.md) and keep the normal
   gamepad button mapping. Confirm the binding persists across restart and
   reaches in-game aiming in a title already known to use motion. Repeat
   with motion disabled and with your old SDL/DSU source to check isolation.
4. Test Windows sleep/wake, then repeat after source reload or emulator restart
   if reporting stopped. Record whether the stream recovered on its own,
   whether restarting restored it, and whether a resume step is needed.
5. Only after that, repeat through Armoury Crate if it is your normal
   launcher, and validate any separately built PGO binary. Do not infer FPS,
   latency, or power improvements from a passing sensor probe.

We welcome tests on additional handhelds and driver versions.
