# Changelog

## [26.60.2] - 2026-12-13

### Fixed
- Synced `lip.toml` version with release tag (`v26.60.2`) so `lip` / LeviLauncher can resolve and download the release asset.
- Placed `CHANGELOG.md`, `LICENSE`, and `README.md` inside `DisableOreUI/` in the release archive.

## [1.0.0] - 2026-12-07

### Added
- Initial release for Minecraft Bedrock 26.60 + LeviLamina 26.60.13+.
- Auto-hooks `ScreenTechStackSelectorInitializer::initialize` and `ui::ScreenTechStackSelector::getTechStackForScreen` to disable Ore UI across all screens.
- Auto-generated `config.json` with `disableAll` and per-screen `features` overrides.
