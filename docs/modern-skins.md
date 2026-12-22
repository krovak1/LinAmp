# Experimental modern skins

Build LinAmp with `-DLINAMP_ENABLE_WASABI=ON` and a locally installed qtWasabi CMake package. Use QSUI > Tools > Open modern Winamp skin. The host currently bridges transport, volume, seek and basic metadata; playlist, EQ and visualizer bindings are not implemented. The engine is optional and disabled by default. No restricted Winamp source or binary is bundled. Review upstream licensing before distributing any linked builds: https://github.com/qtWasabi/qtWasabi

Generate the original experimental Mussel skin with `python3 tools/build-mussel-modern.py`. The WAL contains XML and original PNG artwork, no MAKI scripts. Compatibility and rendering require testing with the actual engine.
