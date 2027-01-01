/* SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 CharOfString <root@charofstring.cc>. All rights reserved.
 */

#ifndef CHECK_RUNNER_H
#define CHECK_RUNNER_H

#include <stdbool.h>

/** Is next check scheduled. */
bool check_scheduled = false;

/** The angle of current screen. @c -1 for unknown. */
int current_angle = -1;

void check_delay(sd_event *event_loop_ptr, sd_bus *user_bus_ptr);

int cb_timer_expired(sd_event_source *source, uint64_t time, void *data);

void exec_check(sd_bus *user_bus_ptr);

bool is_service_running(sd_bus *target_bus, const char *target_service_name);

#endif  /* CHECK_RUNNER_H */
