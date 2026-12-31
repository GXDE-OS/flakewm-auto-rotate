/* SPDX-License-Identifier: BSD-3-Clause
 * Copyright (c) 2026 CharOfString <root@charofstring.cc>. All rights reserved.
 */

#ifndef DBUS_HANDLER_H
#define DBUS_HANDLER_H

#include <systemd/sd-bus.h>
#include <systemd/sd-device.h>

/**
 * Handler that connects system bus and user bus.
 *
 * @param system_bus_ptr The @c sd_bus pointer used for system bus.
 * @param user_bus_ptr   The @c sd_bus pointer used for user bus.
 * @param event_loop_ptr The @c sd_event pointer used for event loop.
 */
void connect_to_dbus(sd_bus **system_bus_ptr, sd_bus **user_bus_ptr,
                     sd_event *event_loop_ptr);

/**
 * Subscribe the necessary signals.
 *
 * @param system_bus_ptr The @c sd_bus pointer used for system bus.
 * @param user_bus_ptr   The @c sd_bus pointer used for user bus.
 * @param event_loop_ptr The @c sd_event pointer used for event loop.
 * @warning You are responsible for ensuring all the three parameters are
 *          non-NULL.
 */
void subscribe_signals(sd_bus *system_bus_ptr, sd_bus *user_bus_ptr,
                       sd_event *event_loop_ptr);

/**
 * Callback for signal on monitor rotated.
 *
 * @param message The SD bus message that triggerred this callback.
 * @param data    The SD bus userdata.
 * @param error   The SD bus errno.
 * @return The callback execution state.
 */
int cb_sensor_signal(sd_bus_message *message, void *data, sd_bus_error *error);

/**
 * Callback for signal on sensor state changed (started/stopped).
 *
 * @param message The SD bus message that triggerred this callback.
 * @param data    The SD bus userdata.
 * @param error   The SD bus errno.
 * @return The callback execution state.
 */
int cb_sensor_state_changed(sd_bus_message *message, void *data,
                            sd_bus_error *error);

/**
 * Callback for signal on FlakeWM state changed (started/stopped).
 *
 * @param message The SD bus message that triggerred this callback.
 * @param data    The SD bus userdata.
 * @param error   The SD bus errno.
 * @return The callback execution state.
 */
int cb_wm_state_changed(sd_bus_message *message, void *data,
                        sd_bus_error *error);

/**
 * Callback for signal on monitor connection state changed (plugged-in/out).
 *
 * @param message The SD bus message that triggerred this callback.
 * @param data    The SD bus userdata.
 * @param error   The SD bus errno.
 * @return The callback execution state.
 */
int cb_monitor_changed(sd_device_monitor *monitor, sd_device *device,
                       void *data);

#endif  /* DBUS_HANDLER_H */
