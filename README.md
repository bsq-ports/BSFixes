# BS Fixes

On Quest Beat Saber 1.47.0, BS Fixes stops the basic rumble player from sending
`StopHaptics` to idle controllers every frame. Each hand still gets one stop
after a burst of pulses. Repeated stops can silence advanced haptics on that
controller until the game restarts.

The fix leaves presets, pulse strength and duration, advanced support checks
and BetterHaptics' backend selection unchanged.

Beat Saber 1.47.0 checks which task finished first when requesting an access
token, so this version drops the timeout workaround used on 1.45.3.

## Build

Run `qpm2 ndk resolve`, `qpm2 restore` and `qpm2 qmod zip` to build
`BSFixes.qmod`. Use `qpm2 s build` to compile the library alone.
