# DisableOreUI

LeviLamina client mod for Minecraft: Bedrock Edition (26.60+) that disables Ore UI and reverts screens to legacy JSON UI.

## Installation

### Using `lip`
```bash
lip install github.com/Daniel1105TW/DisableOreUI
```

### Manual Installation
1. Download `DisableOreUI-client-windows-x64.zip` from Releases.
2. Extract the `DisableOreUI` folder into your LeviLamina client `mods/` directory.

## Configuration

`mods/DisableOreUI/config/config.json` is generated automatically on first launch:
- `disableAll`: `true` by default (forces all screens to JSON UI).
- `features`: auto-discovered OreUI screen keys. Set `disableAll` to `false` and toggle individual screens to `true` if you want to keep specific Ore UI screens.

## Build

Requires `xmake` and LLVM (`clang-cl` 22+):
```powershell
xmake f -y -p windows -a x64 -m release --target_type=client
xmake -y
```
