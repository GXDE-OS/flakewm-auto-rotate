/*
 * SPDX-License-Identifier: BSD-3-Clause
 * Copyright (C) 2026 CharOfString (formerly MarcusPy827)
 * <root@charofstring.cc>. All rights reserved.
 *
 * This file was originally authored by CharOfString
 * under the username MarcusPy827 as part of the toller project
 * and licensed under GPL-3.0-or-later.
 *
 * The original copyright holder hereby relicenses this file
 * under the BSD 3-Clause License.
 *
 * Original project: https://github.com/CharOfString/toller
 */

#ifndef LOG_H
#define LOG_H

/* ---------- Public enums ---------- */

/**
 * @brief Log level used to control output style and destination stream.
 */
typedef enum {
    LOG_INFO,
    LOG_OK,
    LOG_WARNING,
    LOG_ERROR
} log_level_t;

/* ---------- Public functions ---------- */

/**
 * @brief Print the log content to stdout/stderr.
 *
 * This function outputs the log message with the approate header. e.g.
 * [INFO] Hello.
 *
 * If the log level is @c LOG_ERROR, the message will be printed to @c stderr.
 * Otherwise the log is printed through @c stdout.
 *
 * @param level (log_level_t) The log level.
 * @param content (const char*) The log message.
 * @param ... (variadic) Optional format arguments.
 * @return void
 */

void write_log(log_level_t level, const char* content, ...);

/**
 * @brief Print the log title and content to stdout/stderr.
 *
 * This function outputs the log title and message with the approate header.
 * e.g. [INFO] Greetings: Hello.
 *
 * In the example above, "Greetings" is the title and "Hello." is the message
 * body.
 *
 * If the log level is @c LOG_ERROR, the message will be printed to @c stderr.
 * Otherwise the log is printed through @c stdout.
 *
 * @param level (log_level_t) The log level.
 * @param title (const char*) The log title.
 * @param content (const char*) The log message.
 * @param ... (variadic) Optional format arguments.
 * @return void
 */

void write_log_with_title(log_level_t level, const char* title,
                          const char* content, ...);

/**
 * @brief Print the log tag, title and content to stdout/stderr.
 *
 * This function outputs the log tag, title and message with the approate
 * header. e.g. [INFO] Main - Greetings: Hello.
 *
 * In the example above, "Main" is the tag, "Greetings" is the title and
 * "Hello." is the message body.
 *
 * If the log level is @c LOG_ERROR, the message will be printed to @c stderr.
 * Otherwise the log is printed through @c stdout.
 *
 * @param level (log_level_t) The log level.
 * @param tag (const char*) The log tag.
 * @param title (const char*) The log title.
 * @param content (const char*) The log message.
 * @param ... (variadic) Optional format arguments.
 * @return void
 */

void write_log_with_tag(log_level_t level, const char* tag, const char* title,
                        const char* content, ...);

/* ---------- Private functions ---------- */

/**
 * @brief Print the colored log level to stdout/stderr.
 *
 * This is an internal function. It prints the log header (e.g. @c [INFO]) to
 * @c stdout (or @c stderr, if the log level is @c LOG_ERROR.) These headers
 * are colored using ANSI escape codes
 *
 * @see src/utils/log/ansi_escape_code_def.h for the color definitions.
 *
 * @param level (log_level_t) The log level.
 * @return void
 */

static void print_level_prefix(log_level_t level);

#endif /* LOG_H */
