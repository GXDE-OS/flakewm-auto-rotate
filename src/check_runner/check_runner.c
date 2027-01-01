/* SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 CharOfString <root@charofstring.cc>. All rights reserved.
 */

#include <sysexits.h>

#include <systemd/sd-bus.h>
#include <systemd/sd-bus-protocol.h>
#include <systemd/sd-event.h>

#include "check_runner.h"
#include "../utils/halt/halt.h"
#include "../utils/log/log.h"

void check_delay(sd_event *event_loop_ptr) {
    write_log_with_tag(LOG_INFO, "CheckRunner", "Check scheduler",
                           "Scheduling next check in 2s...");

    if (check_scheduled) {
        write_log_with_tag(LOG_WARNING, "CheckRunner", "Check scheduler",
                           "A check has already been scheduled, "
                           "skipped scheduling...");
        return;
    }

    int schedule_result = sd_event_add_time_relative(event_loop_ptr, NULL,
                                                CLOCK_MONOTONIC, 2000000,
                                              0, cb_timer_expired, NULL);
    if (schedule_result < 0) {
        halt("Fatal: failed to schedule next check.", EX_SOFTWARE);
    }

    check_scheduled = true;
    write_log_with_tag(LOG_OK, "CheckRunner", "Check scheduler",
                "The next check is scheduled in next 2s.");
}

int cb_timer_expired(sd_event_source *source, uint64_t time, void *data) {
    (void)source;
    (void)data;
    (void)data;

    write_log_with_tag(LOG_INFO, "CheckRunner", "Timer",
                       "The schedule timer is up!");

    check_scheduled = false;
    current_angle = -1;

    exec_check();
    return 0;
}

void exec_check() {
    /* Condition 1: If FlakeWM is running. */
    if (is_service_running())
}

bool is_service_running(sd_bus *target_bus, const char *target_service_name) {
    sd_bus_message *reply = NULL;
    int running_state = 0;
    int result = sd_bus_call_method(target_bus, "org.freedesktop.DBus",
                               "/org/freedesktop/DBus", "org.freedesktop.DBus",
                             "NameHasOwner", NULL, &reply, "s",
                                    target_service_name);
    if (result >= 0) {
        sd_bus_message_read(reply, "b", &running_state);
    }

    sd_bus_message_unref(reply);
    return running_state != 0;
}


/* 条件 1：FlakeWM 正在运行 */
if (!is_service_running(user_bus, FLAKEWM_NAME)) {
    stop_sensor();
    return;
}

/* 条件 2：有内置屏幕 */
if (rotate_internal_screens(-1) == 0) {
    stop_sensor();
    return;
}

/* 条件 3：有加速度计 */
if (!start_sensor()) {
    return;
}

char *orientation = NULL;
int result = sd_bus_get_property_string(system_bus,
                                        SENSOR_NAME,
                                        SENSOR_PATH,
                                        "net.hadess.SensorProxy",
                                        "AccelerometerOrientation",
                                        NULL, &orientation);
if (result < 0) {
    print_error("读取方向失败", result);
    return;
}

int angle = orientation_to_angle(orientation);
free(orientation);

if (angle != -1 && angle != current_angle) {
    rotate_internal_screens(angle);
}