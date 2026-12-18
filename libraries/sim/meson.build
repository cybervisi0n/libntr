libsim_includes = include_directories('include')

sdl2_lib = library('SDL2')
enet_lib = library('enet')

if(build_target == 'linux' or build_target == 'win64')
sdl2_lib = meson.get_compiler('c').find_library('SDL2')
elif(build_target == 'nx' or build_target == 'ounce')
sdl2_lib = meson.get_compiler('c').find_library('SDL2', dirs: '/opt/devkitpro/portlibs/switch/lib/')
elif(build_target == 'orbis')
sdl2_lib = meson.get_compiler('c').find_library('SDL2', dirs: orbis_lib_dirs)
elif(build_target == 'prospero')
sdl2_lib = meson.get_compiler('c').find_library('SDL2', dirs: prospero_lib_dirs)
endif
sdl2_dep = declare_dependency(dependencies: [sdl2_lib])

if(build_target == 'linux' or build_target == 'win64')
enet_lib = meson.get_compiler('c').find_library('enet')
enet_dep = declare_dependency(dependencies: [enet_lib])
elif(build_target == 'nx')
enet_lib = meson.get_compiler('c').find_library('enet', dirs: '/opt/devkitpro/portlibs/switch/lib/')
enet_dep = declare_dependency(dependencies: [enet_lib])
endif


libsim_dependencies = [sdl2_dep]
if(build_target == 'linux' or build_target == 'win64' or build_target == 'nx')
    libsim_dependencies += enet_dep
endif


# PS4 external libraries
if(build_target == 'orbis')
    #orbis_libs = declare_dependency(
    #    dependencies: [
    #        meson.get_compiler('cpp').find_library('kernel', dirs: orbis_lib_dirs),
    #    ]
    #)
    #libsim_dependencies += orbis_libs
endif

# PS5 external libraries
if(build_target == 'prospero')
    prospero_libs = declare_dependency(
        dependencies: [
            # SCE Core libraries
            meson.get_compiler('cpp').find_library('kernel', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('SceAudioOut', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('SceImeDialog', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('SceKeyboard', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('ScePad', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('SceSystemService', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('SceUserService', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('SceVideoOut', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('SceAgc', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('SceAgcDriver', dirs: prospero_lib_dirs),

            # OpenGL libraries (and vulkan, since Zink is a compatibility layer for vulkan)
            meson.get_compiler('cpp').find_library('blake3', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('compiler', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('gallium', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('glapi_bridge', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('glapi', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('glcpp', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('glsl_util', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('glsl', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('mesa_util_c11', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('mesa_util_simd', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('mesa_util_clflush', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('mesa_util_clflushopt', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('mesa_util', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('mesa', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('mesa_sse41', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('nir', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('zink', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('vtn', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('EGL', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('z', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('vulkan_radeon', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('vulkan_lite_runtime', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('vulkan_instance', dirs: prospero_lib_dirs),
            meson.get_compiler('cpp').find_library('vulkan_util', dirs: prospero_lib_dirs),
        ]
    )
    libsim_dependencies += prospero_libs

    subproject('prospero-headers')
    libsim_dependencies += dependency('prospero-headers')
endif


libsim_args = [ ]

if(build_target == 'win64')
ws2_32_lib = meson.get_compiler('c').find_library('ws2_32')

ws2_32_dep = declare_dependency(dependencies: [ws2_32_lib])
libsim_dependencies += ws2_32_dep
endif

# CARD Game code/Maker code
if(get_option('card_game_code') != '')
    card_game_code_define = '-DLIBNTR_CARD_GAME_CODE="' + get_option('card_game_code') + '"'
    libsim_args += card_game_code_define
endif
if(get_option('card_maker_code') != '')
    card_game_code_define = '-DLIBNTR_CARD_MAKER_CODE="' + get_option('card_maker_code') + '"'
    libsim_args += card_game_code_define
endif

if(get_option('tracy_enable') == true)
    if(build_target =='linux' or build_target == 'win64')
        tracy_native = dependency(
            'tracy_native', 
            default_options: {
                'no_sampling': true,
                'only_ipv4': true,
                'delayed_init': true,
                'manual_lifetime': true,
                'no_callstack': true,
            },
            static : true)
        libsim_dependencies += tracy_native
    else
        tracy = dependency(
            'tracy', 
            default_options: {
                'no_sampling': true,
                'only_ipv4': true,
                'delayed_init': true,
                'manual_lifetime': true,
                'no_callstack': true,
            },
            static : true)
        libsim_dependencies += tracy
    endif
    libsim_args += [
        '-DSDK_TRACY_ENABLE'
    ]
endif

if(build_target == 'linux' or build_target == 'win64')
    libsim_args += [
        '-DSIM_IMGUI_FILE_DIALOG_SUPPORT=1'
    ]
else 
    libsim_args += [
        '-DSIM_IMGUI_FILE_DIALOG_SUPPORT=0',
        '-DIMGUI_IMPL_OPENGL_LOADER_CUSTOM'
    ]
endif

# libbacktrace
if(build_target == 'win64' or build_target == 'linux')
    libsim_dependencies += declare_dependency(
        dependencies: meson.get_compiler('c').find_library('backtrace')
    )

    libsim_args += [
        '-DSIM_LIBBACKTRACE_SUPPORT=1'
    ]
else
    libsim_args += [
        '-DSIM_LIBBACKTRACE_SUPPORT=0'
    ]
endif


if(build_target == 'nx')
glad_lib = meson.get_compiler('c').find_library('glad', dirs: '/opt/devkitpro/portlibs/switch/lib/')
glad_dep = declare_dependency(dependencies: [glad_lib])
libsim_dependencies += glad_dep

libegl_lib = meson.get_compiler('c').find_library('EGL', dirs: '/opt/devkitpro/portlibs/switch/lib/')
libegl_dep = declare_dependency(dependencies: [libegl_lib])
libsim_dependencies += libegl_dep

libglapi_lib = meson.get_compiler('c').find_library('glapi', dirs: '/opt/devkitpro/portlibs/switch/lib/')
libglapi_dep = declare_dependency(dependencies: [libglapi_lib])
libsim_dependencies += libglapi_dep

libdrm_nouveau_lib = meson.get_compiler('c').find_library('drm_nouveau', dirs: '/opt/devkitpro/portlibs/switch/lib/')
libdrm_nouveau_dep = declare_dependency(dependencies: [libdrm_nouveau_lib])
libsim_dependencies += libdrm_nouveau_dep

libnx_lib = meson.get_compiler('c').find_library('nx', dirs: '/opt/devkitpro/libnx/lib/')
libnx_dep = declare_dependency(dependencies: [libnx_lib])
libsim_dependencies += libnx_dep
endif

if(build_target == 'ounce')
libsim_dependencies += declare_dependency(dependencies: [meson.get_compiler('c').find_library('ounce', dirs: '/opt/devkitpro/libounce/lib/')])
libsim_dependencies += declare_dependency(dependencies: [meson.get_compiler('c').find_library('glapi', dirs: '/opt/devkitpro/portlibs/switch2/lib/')])
libsim_dependencies += declare_dependency(dependencies: [meson.get_compiler('c').find_library('ouncevk', dirs: '/opt/devkitpro/portlibs/switch2/lib/')])
libsim_dependencies += declare_dependency(dependencies: [meson.get_compiler('c').find_library('ouncevk-gl', dirs: '/opt/devkitpro/portlibs/switch2/lib/')])
endif

libsim_supported_graphics_backends = []

if(build_target != 'orbis')
    libsim_supported_graphics_backends += [
        'opengl'
    ]
endif

if(build_target == 'linux')
    libsim_supported_graphics_backends += [
        'vulkan'
    ]

    libsim_dependencies += declare_dependency(dependencies: [meson.get_compiler('c').find_library('vulkan')])
endif

subdir('src')

libsim_cpp_args = libsim_args

if(build_target != 'orbis')
libsim_cpp_args += [
    '-std=c++20'
]
endif

libsim = library('sim',
    c_pch: nitro_pch,
    include_directories: [nitrosdk_includes, libsim_includes],
    pic: (build_target == 'nx' or build_target == 'ounce'),
    c_args: libsim_args,
    cpp_args: [libsim_cpp_args, '-O2'],
    sources: [libsim_srcs, fx_const_h, git_info_h],
    dependencies: libsim_dependencies,
    native: (build_target == 'linux' or build_target == 'win64')
)

nitrosdk_libs += libsim

