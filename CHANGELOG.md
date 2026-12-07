# Changelog

## [1.0.0] - 2026-12-07

### Added
- Initial release for Minecraft Bedrock 26.60 + LeviLamina 26.60.13+.
- Auto-hooks `ScreenTechStackSelectorInitializer::initialize` and `ui::ScreenTechStackSelector::getTechStackForScreen` to disable Ore UI across all screens.
- Auto-generated `config.json` with `disableAll` and per-screen `features` overrides.
