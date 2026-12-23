/* SPDX-License-Identifier: GPL-2.0-or-later */
#include "ultimate2_input.h"

/* Layout reported for the PC/Android Ultimate 2 Wireless over BLE in
 * https://github.com/ndeadly/MissionControl/discussions/1167
 * Validate against physical hardware before relying on this layout across
 * firmware versions. */
bool ultimate2DecodeInput(const uint8_t* payload, size_t length, BloopairReportBuffer* out)
{
    if (!payload || !out || length < 10)
        return false;

    static const uint32_t hat[] = {
        BTN(ULTIMATE2_UP), BTN(ULTIMATE2_UP) | BTN(ULTIMATE2_RIGHT),
        BTN(ULTIMATE2_RIGHT), BTN(ULTIMATE2_RIGHT) | BTN(ULTIMATE2_DOWN),
        BTN(ULTIMATE2_DOWN), BTN(ULTIMATE2_DOWN) | BTN(ULTIMATE2_LEFT),
        BTN(ULTIMATE2_LEFT), BTN(ULTIMATE2_LEFT) | BTN(ULTIMATE2_UP),
    };

    BloopairReportBuffer decoded = { 0 };
    decoded.buttons = (uint32_t) payload[7] | ((uint32_t) payload[8] << 8) |
                      ((uint32_t) (payload[9] & 0x03) << 16);
    if (payload[0] < sizeof(hat) / sizeof(hat[0]))
        decoded.buttons |= hat[payload[0]];

    /* Match Bloopair's scaleStickAxis(value, 256) normalization. */
    decoded.left_stick_x = ((int32_t) payload[1] - 128) * 2280 / 256;
    decoded.left_stick_y = ((int32_t) payload[2] - 128) * 2280 / 256;
    decoded.right_stick_x = ((int32_t) payload[3] - 128) * 2280 / 256;
    decoded.right_stick_y = ((int32_t) payload[4] - 128) * 2280 / 256;

    /* Digital trigger bits are preserved as reported. Analog trigger bytes
     * (RT, LT at offsets 5 and 6) are not represented in BloopairReportBuffer. */
    *out = decoded;
    return true;
}
