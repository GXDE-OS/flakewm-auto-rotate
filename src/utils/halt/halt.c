/* SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 CharOfString <root@charofstring.cc>. All rights reserved.
 */

#include <stdio.h>
#include <stdlib.h>

#include "halt.h"

/* Halts the program with a final message. */
void halt(const char *msg, int exit_code) {
    fprintf(stderr, "%s\n", msg);
    exit(exit_code);
}
