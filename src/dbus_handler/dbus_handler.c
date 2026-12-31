/* SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 CharOfString <root@charofstring.cc>. All rights reserved.
 */

#include <stdbool.h>
#include <sysexits.h>

#include <systemd/sd-event.h>

#include "dbus_handler.h"
#include "../utils/halt/halt.h"
#include "../utils/log/log.h"

/* Handler that connects system bus and user bus. */
void connect_to_dbus(sd_bus *system_bus_ptr, sd_bus *user_bus_ptr,
                     sd_event *event_loop_ptr) {
    write_log_with_tag(LOG_INFO, "DBusHandler", "Connect to D-Bus",
                "Trying to connect to system bus...");
    int system_bus_open_result = sd_bus_open_system(&system_bus_ptr);
    if (system_bus_open_result < 0) {
        halt("Fatal: Failed to open system bus", EX_UNAVAILABLE);
    }
    write_log_with_tag(LOG_OK, "DBusHandler", "Connect to D-Bus",
                       "Successfully connected to system D-Bus.");

    write_log_with_tag(LOG_INFO, "DBusHandler", "Connect to D-Bus",
                "Trying to connect to user bus...");
    int user_bus_open_result = sd_bus_open_system(&user_bus_ptr);
    if (user_bus_open_result < 0) {
        halt("Fatal: Failed to open user bus", EX_UNAVAILABLE);
    }
    write_log_with_tag(LOG_OK, "DBusHandler", "Connect to D-Bus",
                       "Successfully connected to user D-Bus.");

    write_log_with_tag(LOG_INFO, "DBusHandler", "Connect to D-Bus",
                       "Post-configuring D-Bus connections...");
    sd_bus_attach_event(system_bus_ptr, event_loop_ptr,
                        SD_EVENT_PRIORITY_NORMAL);
    sd_bus_attach_event(user_bus_ptr, event_loop_ptr,
                        SD_EVENT_PRIORITY_NORMAL);
    sd_bus_set_exit_on_disconnect(system_bus_ptr, true);
    sd_bus_set_exit_on_disconnect(user_bus_ptr, true);
    write_log_with_tag(LOG_OK, "DBusHandler", "Connect to D-Bus",
                       "Post-configurations for D-Bus connections is done.");
}
