#!/bin/bash

MSYS2="clang64/mingw-w64-clang-x86_64"
MSYS2_BASH="/c/msys64/usr/bin/bash"
CLANG64_BIN='C:\msys64\clang64\bin'

WINGET_PACKAGES=(MSYS2.MSYS2)

MSYS2_PACKAGES=(
	make
	"${MSYS2}-cmake"
	"${MSYS2}-ninja"
	"${MSYS2}-clang"
	"${MSYS2}-git"
)

ARCH_PACKAGES=(
	cmake
	make
	ninja
	clang
	pkgconf
	wayland
	libxkbcommon
	libx11
	libxcursor
	libxrandr
	libxinerama
	libxi
)

function windows_dependencies() {
	winget install --exact --accept-package-agreements --accept-source-agreements "${WINGET_PACKAGES[@]}"
	powershell.exe -NoProfile -Command "if (\$env:Path -notlike '*${CLANG64_BIN}*') { [Environment]::SetEnvironmentVariable('Path', [Environment]::GetEnvironmentVariable('Path', 'User') + ';${CLANG64_BIN}', 'User') }"
	MSYSTEM=CLANG64 "${MSYS2_BASH}" -lc "pacman -Syy --noconfirm ${MSYS2_PACKAGES[*]}"
}

function archlinux_dependencies() { sudo pacman -S --needed --noconfirm "${ARCH_PACKAGES[@]}"; }

function linux_dependencies() {
	local distribution
	distribution="$(. /etc/os-release && echo "${ID}${ID_LIKE:+ ${ID_LIKE}}")"
	case "${distribution}" in
		*arch*) archlinux_dependencies ;;
		*) {
			echo "no package list for ${distribution}, add one next to archlinux_dependencies" >&2
			exit 1
		} ;;
	esac
}

case "$(uname -s)" in
	Linux) linux_dependencies ;;
	MINGW* | MSYS* | CYGWIN*) windows_dependencies ;;
	*) {
		echo "unsupported platform: $(uname -s)" >&2
		exit 1
	} ;;
esac
