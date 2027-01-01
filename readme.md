# no-stealth

Plugin to prevent `stealth` in a 1v1

- force-drop `stealth` if the player count is less than or equal `2`, not counting observers
- default to tracking `stealth`, but can be given an explicit array of flags to track

```sh
-loadplugin NoStealth.so
```

```sh
-loadplugin NoStealth.so,ST:WG:L
```
