# SPDX-License-Identifier: BSD-3-Clause
# Copyright (c) 2026 CharOfString <root@charofstring.cc>. All rights reserved.

cmake_minimum_required(VERSION 3.30.0)

project(flakewm_auto_rotate LANGUAGES C VERSION 1.0.0)

set(CMAKE_C_STANDARD 17)

add_executable(flakewm_auto_rotate
    src/main.c
    src/utils/log/ansi_escape_code_def.h
    src/utils/log/log.h
    src/utils/log/log.c
    src/utils/halt/halt.h
    src/utils/halt/halt.c
)
