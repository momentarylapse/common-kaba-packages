# created by xmake

cmake_minimum_required(VERSION 3.21)
cmake_policy(SET CMP0091 NEW)

project(moduleyrenderer)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_BUILD_TYPE Debug)


#=======================================================================================
#    libraries
#=======================================================================================

find_package(PkgConfig REQUIRED)



# lib: dl (optional)
if(WIN32)
	list(APPEND COMPILE_DEFINITIONS HAS_LIB_DL=0)
else()
	list(APPEND DEPS ${CMAKE_DL_LIBS})
	list(APPEND COMPILE_DEFINITIONS HAS_LIB_DL=1)
endif()



# lib: zlib (mandatory)
find_package(ZLIB REQUIRED)
list(APPEND DEPS ZLIB::ZLIB)
list(APPEND COMPILE_DEFINITIONS HAS_LIB_ZLIB=1)


# lib: glfw (mandatory)
find_package(glfw3 REQUIRED)
list(APPEND DEPS glfw)
list(APPEND COMPILE_DEFINITIONS HAS_LIB_GLFW=1)


# lib: vulkan or gl (mandatory)
set(VULKAN_OR_GL "vulkan" CACHE STRING "Use vulkan or gl?")
find_package(Vulkan COMPONENTS shaderc_combined glslang)
if(VULKAN_FOUND)
	list(APPEND VULKAN_OR_GL_FOUND "vulkan")
endif()
find_package(OpenGL)
if(OPENGL_FOUND AND NOT APPLE)
	list(APPEND VULKAN_OR_GL_FOUND "gl")
endif()
if(VULKAN_OR_GL_FOUND)
	if(NOT ${VULKAN_OR_GL} IN_LIST VULKAN_OR_GL_FOUND)
		list(GET VULKAN_OR_GL_FOUND 0 X)
		set(VULKAN_OR_GL ${X} CACHE STRING "choose" FORCE)
		message(WARNING "Choice for VULKAN_OR_GL invalid, using ${VULKAN_OR_GL} instead")
	endif()
else()
	message(SEND_ERROR "Neither vulkan nor gl found")
	set(VULKAN_OR_GL "")
endif()
if(VULKAN_OR_GL STREQUAL "vulkan")
	if(WIN32)
		list(APPEND DEPS Vulkan::Vulkan Vulkan::glslang)
	else()
		list(APPEND DEPS Vulkan::Vulkan Vulkan::shaderc_combined Vulkan::glslang)
	endif()
	list(APPEND COMPILE_DEFINITIONS HAS_LIB_VULKAN=1)
endif()
if(VULKAN_OR_GL STREQUAL "gl")
	list(APPEND DEPS OpenGL::GL)
	list(APPEND COMPILE_DEFINITIONS HAS_LIB_GL=1)
endif()


# lib: spirv (optional)
set(LIB_SPIRV_ENABLED true CACHE BOOL "Use spirv library?")
pkg_check_modules(SPIRV spirv)
if(SPIRV_FOUND)
else()
	set(LIB_SPIRV_ENABLED false CACHE BOOL "spirv library not found" FORCE)
endif()
if(${LIB_SPIRV_ENABLED})
	list(APPEND INCLUDE_DIRECTORIES ${SPIRV_INCLUDE_DIRS})
	list(APPEND LINK_DIRECTORIES ${SPIRV_LIBRARY_DIRS})
	list(APPEND DEPS ${SPIRV_LIBRARIES})
	list(APPEND COMPILE_OPTIONS ${SPIRV_CFLAGS_OTHER})
	list(APPEND COMPILE_DEFINITIONS HAS_LIB_SPIRV=1)
else()
	list(APPEND COMPILE_DEFINITIONS HAS_LIB_SPIRV=0)
endif()


# lib: freetype2 (optional)
set(LIB_FREETYPE2_ENABLED true CACHE BOOL "Use freetype2 library?")
find_package(Freetype)
if(FREETYPE_FOUND)
else()
	set(LIB_FREETYPE2_ENABLED false CACHE BOOL "freetype2 library not found" FORCE)
endif()
if(${LIB_FREETYPE2_ENABLED})
	list(APPEND DEPS Freetype::Freetype)
	list(APPEND COMPILE_DEFINITIONS HAS_LIB_FREETYPE2=1)
else()
	list(APPEND COMPILE_DEFINITIONS HAS_LIB_FREETYPE2=0)
endif()


set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)
list(APPEND DEPS Threads::Threads)


find_library(MATH_LIBRARY m)
if(MATH_LIBRARY)
	list(APPEND DEPS ${MATH_LIBRARY})
endif()


#=======================================================================================
#    target moduleyrenderer
#=======================================================================================

add_library(moduleyrenderer SHARED
	src/lib/any/any.cpp
	src/lib/any/conversion.cpp
	src/lib/base/array.cpp
	src/lib/base/pointer.cpp
	src/lib/base/strings.cpp
	src/lib/image/color.cpp
	src/lib/image/image.cpp
	src/lib/image/image_bmp.cpp
	src/lib/image/image_jpg.cpp
	src/lib/image/image_png.cpp
	src/lib/image/image_tga.cpp
	src/lib/image/ImagePainter.cpp
	src/lib/kapi/kapi.cpp
	src/lib/layout/Grid.cpp
	src/lib/layout/Node.cpp
	src/lib/layout/Resource.cpp
	src/lib/math/Box.cpp
	src/lib/math/complex.cpp
	src/lib/math/interpolation.cpp
	src/lib/math/mat3.cpp
	src/lib/math/mat4.cpp
	src/lib/math/math.cpp
	src/lib/math/plane.cpp
	src/lib/math/quaternion.cpp
	src/lib/math/random.cpp
	src/lib/math/ray.cpp
	src/lib/math/rect.cpp
	src/lib/math/vec2.cpp
	src/lib/math/vec3.cpp
	src/lib/math/vec4.cpp
	src/lib/nix/_kaba_export.cpp
	src/lib/nix/nix.cpp
	src/lib/nix/nix_buffer.cpp
	src/lib/nix/nix_draw.cpp
	src/lib/nix/nix_framebuffer.cpp
	src/lib/nix/nix_light.cpp
	src/lib/nix/nix_shader.cpp
	src/lib/nix/nix_textures.cpp
	src/lib/nix/nix_vertexbuffer.cpp
	src/lib/nix/nix_view.cpp
	src/lib/obs/_kaba_export.cpp
	src/lib/obs/FileWatcher.cpp
	src/lib/obs/Log.cpp
	src/lib/obs/Observable.cpp
	src/lib/os/app.cpp
	src/lib/os/CommandLineParser.cpp
	src/lib/os/config.cpp
	src/lib/os/date.cpp
	src/lib/os/file.cpp
	src/lib/os/filesystem.cpp
	src/lib/os/formatter.cpp
	src/lib/os/msg.cpp
	src/lib/os/path.cpp
	src/lib/os/stream.cpp
	src/lib/os/terminal.cpp
	src/lib/os/time.cpp
	src/lib/profiler/_kaba_export.cpp
	src/lib/profiler/Profiler.cpp
	src/lib/vulkan/_kaba_export.cpp
	src/lib/vulkan/AccelerationStructure.cpp
	src/lib/vulkan/Buffer.cpp
	src/lib/vulkan/CommandBuffer.cpp
	src/lib/vulkan/DescriptorSet.cpp
	src/lib/vulkan/Device.cpp
	src/lib/vulkan/FrameBuffer.cpp
	src/lib/vulkan/helper.cpp
	src/lib/vulkan/Instance.cpp
	src/lib/vulkan/Pipeline.cpp
	src/lib/vulkan/Queue.cpp
	src/lib/vulkan/RenderPass.cpp
	src/lib/vulkan/Semaphore.cpp
	src/lib/vulkan/Shader.cpp
	src/lib/vulkan/SwapChain.cpp
	src/lib/vulkan/Texture.cpp
	src/lib/vulkan/VertexBuffer.cpp
	src/lib/vulkan/vulkan.cpp
	src/lib/xhui/controls/Button.cpp
	src/lib/xhui/controls/CheckBox.cpp
	src/lib/xhui/controls/ColorButton.cpp
	src/lib/xhui/controls/ComboBox.cpp
	src/lib/xhui/controls/Control.cpp
	src/lib/xhui/controls/DrawingArea.cpp
	src/lib/xhui/controls/Edit.cpp
	src/lib/xhui/controls/Expander.cpp
	src/lib/xhui/controls/FileSelector.cpp
	src/lib/xhui/controls/Grid.cpp
	src/lib/xhui/controls/Group.cpp
	src/lib/xhui/controls/HeaderBar.cpp
	src/lib/xhui/controls/Image.cpp
	src/lib/xhui/controls/Label.cpp
	src/lib/xhui/controls/ListView.cpp
	src/lib/xhui/controls/MenuBar.cpp
	src/lib/xhui/controls/MultilineEdit.cpp
	src/lib/xhui/controls/Overlay.cpp
	src/lib/xhui/controls/Paned.cpp
	src/lib/xhui/controls/RadioButton.cpp
	src/lib/xhui/controls/Separator.cpp
	src/lib/xhui/controls/Slider.cpp
	src/lib/xhui/controls/SpinButton.cpp
	src/lib/xhui/controls/TabControl.cpp
	src/lib/xhui/controls/ToggleButton.cpp
	src/lib/xhui/controls/Toolbar.cpp
	src/lib/xhui/controls/Viewport.cpp
	src/lib/xhui/dialogs/AboutDialog.cpp
	src/lib/xhui/dialogs/ColorSelectionDialog.cpp
	src/lib/xhui/dialogs/FileSelectionDialog.cpp
	src/lib/xhui/dialogs/MenuPopup.cpp
	src/lib/xhui/dialogs/QuestionDialog.cpp
	src/lib/xhui/_kaba_export.cpp
	src/lib/xhui/Animator.cpp
	src/lib/xhui/Application.cpp
	src/lib/xhui/ContextGL.cpp
	src/lib/xhui/ContextVulkan.cpp
	src/lib/xhui/Dialog.cpp
	src/lib/xhui/language.cpp
	src/lib/xhui/Menu.cpp
	src/lib/xhui/Painter.cpp
	src/lib/xhui/PainterGL.cpp
	src/lib/xhui/PainterVulkan.cpp
	src/lib/xhui/Panel.cpp
	src/lib/xhui/Resource.cpp
	src/lib/xhui/TextLayout.cpp
	src/lib/xhui/Theme.cpp
	src/lib/xhui/Window.cpp
	src/lib/xhui/xhui.cpp
	src/lib/ygraphics/Context.cpp
	src/lib/ygraphics/ContextGL.cpp
	src/lib/ygraphics/ContextVulkan.cpp
	src/lib/ygraphics/font.cpp
	src/lib/ygraphics/Painter.cpp
	src/lib/ygraphics/PainterGL.cpp
	src/lib/ygraphics/PainterVulkan.cpp
	src/lib/ygraphics/ShaderManager.cpp
	src/lib/ygraphics/TextCache.cpp
	src/lib/ygraphics/TextureManager.cpp
	src/lib/yrenderer/helper/Bindable.cpp
	src/lib/yrenderer/helper/ComputeTask.cpp
	src/lib/yrenderer/helper/CubeMapSource.cpp
	src/lib/yrenderer/helper/jitter.cpp
	src/lib/yrenderer/helper/LightMeter.cpp
	src/lib/yrenderer/helper/LineHelper.cpp
	src/lib/yrenderer/helper/Pipeline.cpp
	src/lib/yrenderer/helper/PipelineManager.cpp
	src/lib/yrenderer/post/HDRResolver.cpp
	src/lib/yrenderer/post/MultisampleResolver.cpp
	src/lib/yrenderer/post/PostProcessor.cpp
	src/lib/yrenderer/post/PostProcessorGL.cpp
	src/lib/yrenderer/post/PostProcessorVulkan.cpp
	src/lib/yrenderer/post/ThroughShaderRenderer.cpp
	src/lib/yrenderer/regions/RegionRenderer.cpp
	src/lib/yrenderer/regions/RegionRendererGL.cpp
	src/lib/yrenderer/regions/RegionRendererVulkan.cpp
	src/lib/yrenderer/scene/mesh/CubeEmitter.cpp
	src/lib/yrenderer/scene/pass/CubeMapRenderer.cpp
	src/lib/yrenderer/scene/pass/ShadowRenderer.cpp
	src/lib/yrenderer/scene/path/RenderPath.cpp
	src/lib/yrenderer/scene/path/RenderPathDeferred.cpp
	src/lib/yrenderer/scene/path/RenderPathForward.cpp
	src/lib/yrenderer/scene/CameraParams.cpp
	src/lib/yrenderer/scene/Light.cpp
	src/lib/yrenderer/scene/MeshEmitter.cpp
	src/lib/yrenderer/scene/RenderViewData.cpp
	src/lib/yrenderer/scene/SceneRenderer.cpp
	src/lib/yrenderer/scene/SceneView.cpp
	src/lib/yrenderer/target/HeadlessRenderer.cpp
	src/lib/yrenderer/target/HuiWindowRendererGL.cpp
	src/lib/yrenderer/target/HuiWindowRendererVulkan.cpp
	src/lib/yrenderer/target/TargetRenderer.cpp
	src/lib/yrenderer/target/TextureRendererGL.cpp
	src/lib/yrenderer/target/TextureRendererVulkan.cpp
	src/lib/yrenderer/target/VrRenderer.cpp
	src/lib/yrenderer/target/WindowRendererGL.cpp
	src/lib/yrenderer/target/WindowRendererVulkan.cpp
	src/lib/yrenderer/target/XhuiRenderer.cpp
	src/lib/yrenderer/_kaba_export.cpp
	src/lib/yrenderer/Context.cpp
	src/lib/yrenderer/ContextGL.cpp
	src/lib/yrenderer/ContextVulkan.cpp
	src/lib/yrenderer/Material.cpp
	src/lib/yrenderer/MaterialManager.cpp
	src/lib/yrenderer/Renderer.cpp
	src/main.cpp)
target_include_directories(moduleyrenderer PUBLIC ${INCLUDE_DIRECTORIES})
target_link_directories(moduleyrenderer PUBLIC ${LINK_DIRECTORIES})
target_compile_options(moduleyrenderer PUBLIC ${COMPILE_OPTIONS})
target_compile_definitions(moduleyrenderer PUBLIC ${COMPILE_DEFINITIONS}  SOURCE_ROOT="${CMAKE_SOURCE_DIR}" INSTALL_PREFIX="${CMAKE_INSTALL_PREFIX}")
target_link_libraries(moduleyrenderer PUBLIC ${DEPS})
if (NOT WIN32)
	target_compile_options(moduleyrenderer PUBLIC -fvisibility=hidden)
endif()
target_include_directories(moduleyrenderer PUBLIC src)


#=======================================================================================
#    install
#=======================================================================================

set(RESOURCE_DESTINATION share/moduleyrenderer)

# binaries

# resources
install(FILES "static/" DESTINATION ${RESOURCE_DESTINATION})