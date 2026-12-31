/* SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 CharOfString <root@charofstring.cc>. All rights reserved.
 */

#include <stdio.h>
#include <sysexits.h>

#include <systemd/sd-bus.h>
#include <systemd/sd-device.h>
#include <systemd/sd-event.h>

#include "dbus_handler/dbus_handler.h"
#include "utils/halt/halt.h"
#include "utils/log/log.h"

/** The SD bus event loop */
sd_event *event_loop = NULL;

/** The system bus, which is used to communicate w/ sensors. */
sd_bus *system_bus = NULL;

/** The user bus, which is used to communicate w/ FlakeWM. */
sd_bus *user_bus = NULL;

int main(int argc, char *argv[]) {
    /* Immediate output for every logs out in stdout */
    setvbuf(stdout, NULL, _IOLBF, 0);

    write_log_with_tag(LOG_INFO, "Main", "SD-Bus handler",
                "Trying to create SD-Bus event loop...");
    int sd_bus_event_loop_kickstart_result = sd_event_default(&event_loop);
    if (sd_bus_event_loop_kickstart_result < 0) {
        halt("Fatal: Failed to create SD bus event loop.", EX_OSERR);
    }
    write_log_with_tag(LOG_OK, "Main", "SD-Bus handler",
                "SD-Bus event loop has been successfully created.");

    connect_to_dbus(&system_bus, &user_bus, event_loop);
    subscribe_signals(system_bus, user_bus, event_loop);
}
