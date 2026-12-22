#!/usr/bin/env bash
set -euo pipefail
sudo dnf install -y gcc-c++ cmake ninja-build pkgconf-pkg-config qt6-qtbase-devel qt6-qttools-devel qt6-qtmultimedia-devel qt6-qtbase-gui qt6-qtbase taglib-devel libX11-devel libxcb-devel alsa-lib-devel pipewire-devel pulseaudio-libs-devel libcurl-devel mpg123-devel flac-devel libvorbis-devel opusfile-devel libsndfile-devel $(if rpm -q ffmpeg-libs >/dev/null 2>&1; then echo ffmpeg-devel; else echo ffmpeg-free-devel; fi)
