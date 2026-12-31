/* SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 CharOfString <root@charofstring.cc>. All rights reserved.
 */

#include <stdbool.h>
#include <sysexits.h>

#include <systemd/sd-event.h>

#include "dbus_handler.h"
#include "../definitions/definitions.h"
#include "../utils/halt/halt.h"
#include "../utils/log/log.h"

/* Handler that connects system bus and user bus. */
void connect_to_dbus(sd_bus **system_bus_ptr, sd_bus **user_bus_ptr,
                     sd_event *event_loop_ptr) {
    write_log_with_tag(LOG_INFO, "DBusHandler", "Connect to D-Bus",
                "Trying to connect to system bus...");
    int system_bus_open_result = sd_bus_open_system(system_bus_ptr);
    if (system_bus_open_result < 0) {
        halt("Fatal: Failed to open system bus", EX_UNAVAILABLE);
    }
    write_log_with_tag(LOG_OK, "DBusHandler", "Connect to D-Bus",
                       "Successfully connected to system D-Bus.");

    write_log_with_tag(LOG_INFO, "DBusHandler", "Connect to D-Bus",
                "Trying to connect to user bus...");
    int user_bus_open_result = sd_bus_open_system(user_bus_ptr);
    if (user_bus_open_result < 0) {
        halt("Fatal: Failed to open user bus", EX_UNAVAILABLE);
    }
    write_log_with_tag(LOG_OK, "DBusHandler", "Connect to D-Bus",
                       "Successfully connected to user D-Bus.");

    write_log_with_tag(LOG_INFO, "DBusHandler", "Connect to D-Bus",
                       "Post-configuring D-Bus connections...");
    sd_bus_attach_event(*system_bus_ptr, event_loop_ptr,
                        SD_EVENT_PRIORITY_NORMAL);
    sd_bus_attach_event(*user_bus_ptr, event_loop_ptr,
                        SD_EVENT_PRIORITY_NORMAL);
    sd_bus_set_exit_on_disconnect(*system_bus_ptr, true);
    sd_bus_set_exit_on_disconnect(*user_bus_ptr, true);
    write_log_with_tag(LOG_OK, "DBusHandler", "Connect to D-Bus",
                       "Post-configurations for D-Bus connections is done.");
}

/* Subscribe the necessary signals. */
void subscribe_signals(sd_bus *system_bus_ptr, sd_bus *user_bus_ptr,
                       sd_event *event_loop_ptr) {
    write_log_with_tag(LOG_INFO, "DBusHandler", "Subscribe to D-Bus",
                       "Now trying to subscribe all necessary signal(s)...");

    /* 1. Signal emitted when rotation happened. */
    int rotation = sd_bus_match_signal(system_bus_ptr, NULL, SENSOR_DBUS_NAME,
                                       SENSOR_DBUS_PATH,
                                       "org.freedesktop.DBus.Properties",
                                       "PropertiesChanged",
                                       cb_sensor_signal, NULL);
    if (rotation < 0) {
        halt("Fatal: Failed to subscribe to D-Bus sensor rotation signals.",
             EX_UNAVAILABLE);
    }
    write_log_with_tag(LOG_OK, "DBusHandler", "Subscribe to D-Bus",
                       "Successfully subscribed sensor rotation signals.");

    /* 2. Sensor service start/stop. */
    int sensor_pwr = sd_bus_add_match(system_bus_ptr, NULL, "type='signal',"
                                      "sender='org.freedesktop.DBus',"
                                      "member='NameOwnerChanged',"
                                      "arg0='net.hadess.SensorProxy'",
                                      cb_sensor_state_changed, NULL);
    if (sensor_pwr < 0) {
        halt("Fatal: Failed to subscribe to D-Bus sensor state signals.",
             EX_UNAVAILABLE);
    }
    write_log_with_tag(LOG_OK, "DBusHandler", "Subscribe to D-Bus",
                       "Successfully subscribed sensor state signals.");

    /* 3. FlakeWM start/stop. */
    int flake_wm_state = sd_bus_add_match(user_bus_ptr, NULL, "type='signal',"
                                          "sender='org.freedesktop.DBus',"
                                          "member='NameOwnerChanged',"
                                          "arg0='top.gxde.Wlcom.Screen'",
                                          cb_wm_state_changed, NULL);
    if (flake_wm_state < 0) {
        halt("Fatal: Failed to subscribe to FlakeWM state.",
             EX_UNAVAILABLE);
    }
    write_log_with_tag(LOG_OK, "DBusHandler", "Subscribe to D-Bus",
                       "Successfully subscribed FlakeWM state.");

    /* 4. Monitor stetus (plug-in/plug-out) from kernel. */
    write_log_with_tag(LOG_INFO, "DBusHandler", "Subscribe to D-Bus",
                       "Starting to watch for monitors...");
    sd_device_monitor *monitor = NULL;
    int monitor_conn_result = sd_device_monitor_new(&monitor);
    if (monitor_conn_result < 0) {
        halt("Fatal: Failed to watch for monitors.", EX_UNAVAILABLE);
    }
    write_log_with_tag(LOG_OK, "DBusHandler", "Subscribe to D-Bus",
                       "Successfully started watching for monitors.");

    write_log_with_tag(LOG_INFO, "DBusHandler", "Subscribe to D-Bus",
                       "Starting to watch for monitor plug-in/out...");
    sd_device_monitor_filter_add_match_subsystem_devtype(monitor, "drm", NULL);
    sd_device_monitor_attach_event(monitor, event_loop_ptr);
    int monitor_plug_state = sd_device_monitor_start(monitor,
                                                     cb_monitor_changed, NULL);
    if (monitor_plug_state < 0) {
        halt("Fatal: Failed to watch for monitors plug in/out.",
             EX_UNAVAILABLE);
    }
    write_log_with_tag(LOG_OK, "DBusHandler", "Subscribe to D-Bus",
                "Successfully started watching for monitor plug-in/out.");

    write_log_with_tag(LOG_OK, "DBusHandler", "Subscribe to D-Bus",
                "All necessary signals have been subscribed.");
}

/* Callback for signal on monitor rotated. */
int cb_sensor_signal(sd_bus_message *message, void *data,
                     sd_bus_error *error) {
    return 0;
}

/* Callback for signal on sensor state changed (started/stopped). */
int cb_sensor_state_changed(sd_bus_message *message, void *data,
                            sd_bus_error *error) {
    return 0;
}

/* Callback for signal on FlakeWM state changed (started/stopped). */
int cb_wm_state_changed(sd_bus_message *message, void *data,
                        sd_bus_error *error) {
    return 0;
}

/* Callback for signal on monitor connection state changed (plugged-in/out). */
int cb_monitor_changed(sd_device_monitor *monitor, sd_device *device,
                       void *data) {
    return 0;
}
