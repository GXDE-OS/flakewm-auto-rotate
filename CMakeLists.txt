# SPDX-License-Identifier: BSD-3-Clause
# Copyright (c) 2026 CharOfString <root@charofstring.cc>. All rights reserved.

cmake_minimum_required(VERSION 3.30.0)

project(flakewm_auto_rotate LANGUAGES C VERSION 1.0.0)

set(CMAKE_C_STANDARD 17)

find_package(PkgConfig REQUIRED)

pkg_check_modules(SYSTEMD REQUIRED IMPORTED_TARGET libsystemd)

add_executable(flakewm_auto_rotate
    src/main.c
    src/check_runner/check_runner.h
    src/check_runner/check_runner.c
    src/dbus_handler/dbus_handler.h
    src/dbus_handler/dbus_handler.c
    src/definitions/definitions.h
    src/utils/halt/halt.h
    src/utils/halt/halt.c
    src/utils/log/ansi_escape_code_def.h
    src/utils/log/log.h
    src/utils/log/log.c
)

target_link_libraries(flakewm_auto_rotate PRIVATE PkgConfig::SYSTEMD)
