/* SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 CharOfString <root@charofstring.cc>. All rights reserved.
 */

#ifndef HALT_H
#define HALT_H

/**
 * Halts the program with a final message.
 *
 * @param msg       The message left for the user.
 * @param exit_code The program exit code.
 */
void halt(const char *msg, int exit_code);

#endif  /* HALT_H */
