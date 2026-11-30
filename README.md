# SoraOS

![SoraOS logo](assets/soraos-logo.png)

SoraOS is a small learning project for building an operating system kernel. Its current prototype boots an x86-64 kernel in QEMU, displays the SoraOS logo, and provides a minimal keyboard-driven command prompt.

The kernel targets x86-64 and can be built on macOS or Ubuntu Linux. On Windows, use Ubuntu through WSL2; the build commands run inside Linux rather than directly in PowerShell.

## Requirements

You need a C compiler, LLD, GNU Make, QEMU for x86-64, xorriso, curl, and tar.

### macOS

Install Xcode Command Line Tools and Homebrew, then install the required tools:

```sh
brew install llvm lld qemu xorriso
```

The Makefile automatically selects Homebrew's LLVM Clang when it is installed. You can still add LLVM and LLD to `PATH` if you want to use their commands directly.

### Ubuntu Linux

Install the tools with:

```sh
sudo apt update
sudo apt install build-essential clang lld qemu-system-x86 xorriso curl tar
```

### Windows

Install WSL2 with an Ubuntu distribution, then run the Ubuntu commands above in the WSL terminal. In VS Code, open the project through the WSL extension so its terminal and build tasks run inside Ubuntu.

## Build and run

Open a terminal in the project folder and run:

```sh
make run
```

The first build downloads the Limine bootloader binary release pinned in the Makefile. QEMU opens its display with the SoraOS logo and a command prompt below it. Click the QEMU window and type a command; `HELP`, `CLEAR`, and `ABOUT` are available (commands are case-insensitive). The virtual serial output also appears in the terminal. Press `Ctrl-C` in the terminal to quit QEMU. The same `make` commands work on macOS, Ubuntu, and Ubuntu under WSL2 (with WSLg for the graphical QEMU window).

To only build the bootable ISO, run `make`. To remove generated files, run `make clean`.

## Project layout

- `src/kernel/main.c` — kernel entry point and startup sequence
- `src/arch/x86_64/serial.c` — x86 serial-port output
- `src/arch/x86_64/keyboard.c` — basic polling driver for the emulated PS/2 keyboard
- `src/drivers/framebuffer.c` — framebuffer initialization and drawing primitives
- `src/drivers/console.c` — small framebuffer text console
- `src/shell/shell.c` — command prompt and built-in commands
- `src/ui/boot_screen.c` — background and SoraOS logo
- `assets/soraos-logo.png` — high-resolution logo artwork
- `assets/soraos-logo.rgba` — boot-time pixel data used by the kernel
- `src/ui/logo_asset.S` — embeds the pixel data in the kernel image
- `include/soraos/` — interfaces shared between kernel modules
- `linker.ld` — x86-64 kernel memory layout and Limine request sections
- `limine.conf` — boot menu entry
- `Makefile` — kernel, ISO, and QEMU commands

## VS Code

Open this folder as a workspace. VS Code recommends the Microsoft C/C++ and Makefile Tools extensions. Use **Terminal → Run Build Task** to build the ISO, or run the **SoraOS: Run in QEMU** task from the Command Palette. On Windows, open the folder in a WSL VS Code window first.

This is a learning kernel, not a daily-use operating system. The current prompt is a prototype: it supports simple text input and a few built-in commands, while memory management, storage, and broader hardware support remain future work.
