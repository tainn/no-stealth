# no-stealth

Plugin to prevent `stealth` in a one-on-one

- force-drop `stealth` upon pickup if the player count is less than or equal `2`, not counting observers
- tell the player which flag is not allowed in a duel
- default to tracking `stealth`, but can be given an explicit array of flags to track

```sh
-loadplugin NoStealth.so
```

```sh
-loadplugin NoStealth.so,ST:WG:L
```

Flags are given by their abbreviations, and replace the default, so include `ST` to keep tracking it

## Limits

Only pickups are checked, so a player keeps a tracked flag that they

- already held when the game shrank to a duel
- stole with the `thief` flag

## Install

Made for BZFlag 2.4.32 on x86-64 Linux

- download `NoStealth.so` from the [latest release](https://github.com/tainn/no-stealth/releases/latest), or build it
- pass its path to `-loadplugin`, either as an argument of `bzfs` or in its configuration file

## Build

Requires only Docker and [just](https://just.systems)

```sh
just build
```

The plugin ends up in `plugins`, after its tests have passed in a real server. Run `just check` for the linters and all tests
