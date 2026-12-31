/* SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 CharOfString <root@charofstring.cc>. All rights reserved.
 */

#ifndef DBUS_HANDLER_H
#define DBUS_HANDLER_H

#include <systemd/sd-bus.h>

/**
 * Handler that connects system bus and user bus.
 * @param system_bus_ptr The @c sd_bus pointer used for system bus.
 * @param user_bus_ptr   The @c sd_bus pointer used for user bus.
 * @param event_loop_ptr The @c sd_event pointer used for event loop.
 */
void connect_to_dbus(sd_bus *system_bus_ptr, sd_bus *user_bus_ptr,
                     sd_event *event_loop_ptr);

#endif  /* DBUS_HANDLER_H */
