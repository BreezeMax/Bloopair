/* SPDX-License-Identifier: GPL-2.0-or-later */
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <bloopair/controllers/common.h>
#include <bloopair/controllers/ultimate2_controller.h>

/* Button indices in the decoded controller buffer. The first 18 correspond
 * to the report's button bits. Hat directions occupy separate bits. */
/* Decode report 0x01's payload, with the report ID already removed.
 * Returns false without changing out if the payload is too short or null. */
bool ultimate2DecodeInput(const uint8_t* payload, size_t length, BloopairReportBuffer* out);
