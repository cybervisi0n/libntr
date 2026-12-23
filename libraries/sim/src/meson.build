libsim_srcs = files(
    'blip-buf/blip_buf.c',
    'config/ini.c',
    'config/sim_config.c',
    'fireflower/nds-extract.cpp',
    'fireflower/nds-reorder.cpp',
    'queue.c',
    'sim_assert.c',
    'sim_audio.cpp',
    'sim_CrashHandler.cpp',
    'sim_crc32.c',
    'sim_Ctrdg.cpp',
    'sim_debug.cpp',
    'sim_NitroMainThread.cpp',
    'sim_NullGraphicsBackend.cpp',
    'sim_fs.cpp',
    'sim_fs_LayeredFsManager.cpp',
    'sim_fs_LayeredFsMod.cpp',
    'sim_g2.cpp',
    'sim_g3_c_bridge.cpp',
    'sim_g3_CommandHandler.cpp',
    'sim_g3_CommandProcessor.cpp',
    'sim_g3_DrawCall.cpp',
    'sim_g3_GlobalState.cpp',
    'sim_g3_NullTexture.cpp',
    'sim_g3_ShaderPackManager.cpp',
    'sim_g3_TextureCache.cpp',
    'sim_g3_Utilities.cpp',
    'sim_GraphicsBackendManager.cpp',
    'sim_Input.cpp',
    'sim_main.cpp',
    'sim_net.cpp',
    'sim_RenderContextManager.cpp',
    'sim_RomExtractor.cpp',
    'sim_screenquads.cpp',
    'sim_TouchCursor.cpp',
    'sim_vars.c'
)

if(build_target != 'orbis')
libsim_srcs += files(
    'imgui/imgui.cpp',
    'imgui/imgui_demo.cpp',
    'imgui/imgui_draw.cpp',
    'imgui/imgui_impl_opengl3.cpp',
    'imgui/imgui_impl_sdl2.cpp',
    'imgui/imgui_tables.cpp',
    'imgui/imgui_widgets.cpp',
    'sim_gui.cpp',
    'sim_gui_config.cpp',
	'sim_gui_debug.cpp',
	'sim_gui_info.cpp',
    'sim_gui_mods.cpp',
    'sim_gui_net.cpp',
    'sim_gui_pad.cpp',
    'sim_gui_utils.cpp',
    'sim_gui_GraphicsStats.cpp',
    'sim_gui_TextureCacheViewer.cpp'
)
endif

if(libsim_supported_graphics_backends.contains('opengl'))
    libsim_srcs += files(
        'sim_OpenGlGraphicsBackend.cpp',
        'sim_g3_OpenGlTexture.cpp'
    )

    libsim_args += '-DSIM_OPENGL_GRAPHICS_BACKEND_SUPPORT=1'
endif
if(libsim_supported_graphics_backends.contains('vulkan'))
    libsim_srcs += files(
        'sim_VulkanGraphicsBackend.cpp'
    )

    libsim_args += '-DSIM_VULKAN_GRAPHICS_BACKEND_SUPPORT=1'
endif

if(build_target == 'linux' or build_target == 'win64')
libsim_srcs += files(
    'glad.c',
    'ImGuiFileDialog/ImGuiFileDialog.cpp'
)
endif
