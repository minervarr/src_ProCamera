# SPDX-License-Identifier: AGPL-3.0-or-later
# ProCamera essential code: the camera application core (Camera2 NDK capture, Vulkan RAW ISP,
# HEVC/MKV muxer, audio capture + AI denoise, recorder, UI). Standalone it configures the OBJECT
# library `procamera` (sources + include paths) so tools such as clangd can derive real flags.
# The shared library libcamera_recorder.so, the third-party builds (soxr, FLAC, ncnn, libusb...),
# the Android entry glue, the shaders and Gradle live in the platform repo src_android_ProCamera,
# which adds this directory with add_subdirectory() and links the third-party targets to `procamera`.
cmake_minimum_required(VERSION 3.22)
project(ProCamera LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

get_filename_component(PROCAMERA_ROOT "${CMAKE_CURRENT_SOURCE_DIR}" ABSOLUTE)
get_filename_component(SIBLING_ROOT "${PROCAMERA_ROOT}/.." ABSOLUTE)

# Shared engines are sibling repositories (override with -D). Only their headers are needed here.
set(VK_CANVAS_DIR   "${SIBLING_ROOT}/src_VulkanCanvas"    CACHE PATH "src_VulkanCanvas checkout (shared)")
set(FONT_ENGINE_DIR "${SIBLING_ROOT}/src_VulkanFontEngine" CACHE PATH "src_VulkanFontEngine checkout (shared)")
set(VKC_DIR         "${SIBLING_ROOT}/src_VulkanCompute"        CACHE PATH "src_VulkanCompute checkout (shared, optional)")
set(CANVAS_DIR      "${VK_CANVAS_DIR}")
set(APP_SHELL_DIR   "${VK_CANVAS_DIR}/app_shell")

set(LIBS_DIR       "${PROCAMERA_ROOT}/libs")
set(THIRDPARTY_DIR "${LIBS_DIR}/thirdparty")

set(PROCAMERA_SOURCES
    src/logger.cc
    src/camera/dng_writer.cc src/camera/still_writer.cc src/camera/hdr_merge.cc src/camera/mtb_align.cc
    src/isp/frame_store.cc
    src/muxer/muxer.cc src/muxer/hevc_bitstream.cc
    src/ui/ui.cc)
list(TRANSFORM PROCAMERA_SOURCES PREPEND "${PROCAMERA_ROOT}/")

add_library(procamera OBJECT ${PROCAMERA_SOURCES})
target_compile_features(procamera PUBLIC cxx_std_17)
target_include_directories(procamera PUBLIC
    "${PROCAMERA_ROOT}/src"
    "${PROCAMERA_ROOT}/src/third_party"
    "${PROCAMERA_ROOT}/src/isp")

# Headers of the libraries the code includes. A missing checkout (submodule not initialised, or the
# canvas engine) is skipped so the project still configures. The canvas repository is flat: its module
# folders are the include roots. The Android glue headers (android_platform.hh, jni_util.hh...) belong to the
# platform repository: it is the parent of this submodule, or the sibling src_android_ProCamera.
set(_pc_optional_includes
    "${CANVAS_DIR}/base" "${CANVAS_DIR}/color" "${CANVAS_DIR}/geom" "${CANVAS_DIR}/paint"
    "${CANVAS_DIR}/input" "${CANVAS_DIR}/layout" "${CANVAS_DIR}/draw" "${CANVAS_DIR}/gpu"
    "${CANVAS_DIR}/text" "${CANVAS_DIR}/ui" "${CANVAS_DIR}/first_party/img_decode_kit"
    "${FONT_ENGINE_DIR}/include" "${FONT_ENGINE_DIR}"
    "${THIRDPARTY_DIR}/libebml" "${THIRDPARTY_DIR}/libmatroska")
foreach(_d IN LISTS _pc_optional_includes)
    if(EXISTS "${_d}")
        target_include_directories(procamera PUBLIC "${_d}")
    endif()
endforeach()
target_compile_options(procamera PRIVATE -O2)
