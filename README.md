# libntr
![logo](images/libntr.png)
Drop-in replacement for NitroSDK that targets DS/DSi, PC, and other platforms.

libntr makes it easier to port DS/DSi games to PC and other platforms by handling the logic for common libraries used by nearly all DS games.

Generative AI/LLM shortcuts were **not** used in the creation of this project. **Pull requests or code suggestions using AI will be rejected.**

See also: 
 * [libntrsystem](https://github.com/cybervisi0n/libntrsystem)
 * [libntrwifi](https://github.com/cybervisi0n/libntrwifi)
 * [libntrdwc](https://github.com/cybervisi0n/libntrdwc)

## Features
 * Fully compatible with NitroSDK. Can build DS software directly or act as a source-level compatibility layer on other platforms
 * The SIM library, built on ported platforms only, simulates DS hardware features and starts the application's NitroMain function
 * Simulate OS library features like mutexes, threads, and message queues using host OS features
 * Translate DS 3D graphics APIs/opcodes to OpenGL 4.2 with support for 3D upscaling
 * Simulate DS 2D graphics
 * Currently supports an OpenGL graphics backend, with an interface to add other backends
 * Access NitroFS files from host OS filesystem with support for LayeredFS modding
 * Create and use [shader packs](shaderpacks)
 * Built-in settings menu with:
 * * Graphics settings
 * * Sound settings
 * * Configurable input/controls
 * Includes support for adding application-specific GUIs via Dear ImGui
 * Simulate local wireless multiplayer over LAN or the internet

## Available Build Targets
Select the build target with the 'build_target' meson option.
 * arm (DS hardware)
 * linux (x86_64 Linux PC)
 * win64 (x86_64 Windows PC)
 * nx (Switch via libnx)
 * ounce (Switch 2 via libounce)
 * orbis (PS4, experimental)
 * prospero (PS5)

## DSi Support (BETA)
libntr supports building TWL applications. Set the meson options:
 * sdk_version_major=5
 * hardware_type=(twl_hyb) or (twl_ltd)
 * * twl_hyb: DSi enhanced application, supports running on original NDS and DSi
 * * twl_ltd: DSiWare, DSi only