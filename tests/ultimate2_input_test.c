/* SPDX-License-Identifier: GPL-2.0-or-later */
#include <assert.h>
#include <string.h>
#include "ultimate2_input.h"

int main(void)
{
    uint8_t payload[10] = { 8, 128, 128, 128, 128, 0, 0, 0, 0, 0 };
    BloopairReportBuffer result;
    memset(&result, 0x55, sizeof(result));
    BloopairReportBuffer previous = result;
    assert(!ultimate2DecodeInput(payload, 9, &result));
    assert(memcmp(&result, &previous, sizeof(result)) == 0);
    assert(!ultimate2DecodeInput(NULL, sizeof(payload), &result));
    assert(!ultimate2DecodeInput(payload, sizeof(payload), NULL));

    assert(ultimate2DecodeInput(payload, sizeof(payload), &result));
    assert(result.buttons == 0);
    assert(result.left_stick_x == 0 && result.left_stick_y == 0);
    assert(result.right_stick_x == 0 && result.right_stick_y == 0);

    const uint32_t directions[] = {
        BTN(ULTIMATE2_UP), BTN(ULTIMATE2_UP) | BTN(ULTIMATE2_RIGHT),
        BTN(ULTIMATE2_RIGHT), BTN(ULTIMATE2_RIGHT) | BTN(ULTIMATE2_DOWN),
        BTN(ULTIMATE2_DOWN), BTN(ULTIMATE2_DOWN) | BTN(ULTIMATE2_LEFT),
        BTN(ULTIMATE2_LEFT), BTN(ULTIMATE2_LEFT) | BTN(ULTIMATE2_UP),
    };
    for (unsigned i = 0; i < 8; ++i) {
        payload[0] = i;
        assert(ultimate2DecodeInput(payload, sizeof(payload), &result));
        assert(result.buttons == directions[i]);
    }

    payload[0] = 15;
    payload[1] = 0;
    payload[2] = 255;
    payload[3] = 128;
    payload[4] = 128;
    payload[7] = 0x81;
    payload[8] = 0x41;
    payload[9] = 0xff;
    assert(ultimate2DecodeInput(payload, sizeof(payload), &result));
    assert(result.buttons == (0x03u << 16 | 0x4181u));
    assert(result.left_stick_x == -1140 && result.left_stick_y == 1131);
    return 0;
}
