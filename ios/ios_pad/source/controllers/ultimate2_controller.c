/* SPDX-License-Identifier: GPL-2.0-or-later */
#include "controllers.h"
#include "ultimate2_input.h"

static const MappingConfiguration default_ultimate2_mapping = {
    .num = 25,
    .mappings = {
        { BLOOPAIR_PRO_STICK_L_UP, BLOOPAIR_PRO_STICK_L_UP },
        { BLOOPAIR_PRO_STICK_L_DOWN, BLOOPAIR_PRO_STICK_L_DOWN },
        { BLOOPAIR_PRO_STICK_L_LEFT, BLOOPAIR_PRO_STICK_L_LEFT },
        { BLOOPAIR_PRO_STICK_L_RIGHT, BLOOPAIR_PRO_STICK_L_RIGHT },
        { BLOOPAIR_PRO_STICK_R_UP, BLOOPAIR_PRO_STICK_R_UP },
        { BLOOPAIR_PRO_STICK_R_DOWN, BLOOPAIR_PRO_STICK_R_DOWN },
        { BLOOPAIR_PRO_STICK_R_LEFT, BLOOPAIR_PRO_STICK_R_LEFT },
        { BLOOPAIR_PRO_STICK_R_RIGHT, BLOOPAIR_PRO_STICK_R_RIGHT },
        { ULTIMATE2_UP, BLOOPAIR_PRO_BUTTON_UP },
        { ULTIMATE2_DOWN, BLOOPAIR_PRO_BUTTON_DOWN },
        { ULTIMATE2_LEFT, BLOOPAIR_PRO_BUTTON_LEFT },
        { ULTIMATE2_RIGHT, BLOOPAIR_PRO_BUTTON_RIGHT },
        { ULTIMATE2_A, BLOOPAIR_PRO_BUTTON_B },
        { ULTIMATE2_B, BLOOPAIR_PRO_BUTTON_A },
        { ULTIMATE2_X, BLOOPAIR_PRO_BUTTON_Y },
        { ULTIMATE2_Y, BLOOPAIR_PRO_BUTTON_X },
        { ULTIMATE2_L1, BLOOPAIR_PRO_TRIGGER_L },
        { ULTIMATE2_R1, BLOOPAIR_PRO_TRIGGER_R },
        { ULTIMATE2_L2, BLOOPAIR_PRO_TRIGGER_ZL },
        { ULTIMATE2_R2, BLOOPAIR_PRO_TRIGGER_ZR },
        { ULTIMATE2_L3, BLOOPAIR_PRO_BUTTON_STICK_L },
        { ULTIMATE2_R3, BLOOPAIR_PRO_BUTTON_STICK_R },
        { ULTIMATE2_HOME, BLOOPAIR_PRO_BUTTON_HOME },
        { ULTIMATE2_START, BLOOPAIR_PRO_BUTTON_PLUS },
        { ULTIMATE2_SELECT, BLOOPAIR_PRO_BUTTON_MINUS },
    },
};

static void controllerData_ultimate2(Controller* controller, uint8_t* data, uint16_t length)
{
    /* Controller callbacks in Bloopair receive a leading report ID. */
    if (!data || length < 1 || data[0] != 0x01)
        return;

    if (ultimate2DecodeInput(data + 1, length - 1, &controller->reportBuffer))
        controller->isReady = 1;
}

void controllerInit_ultimate2(Controller* controller)
{
    controller->type = BLOOPAIR_CONTROLLER_ULTIMATE2;
    controller->data = controllerData_ultimate2;
    /* Rumble is deliberately disabled until validated on the target pad. */
    controller->rumble = NULL;
    controller->battery = 4;
    Configuration_GetAll(controller->type, controller->bda, &controller->commonConfig, &controller->mapping,
                         &controller->customConfig, &controller->customConfigSize);
}

void controllerModuleInit_ultimate2(void)
{
    Configuration_SetFallback(BLOOPAIR_CONTROLLER_ULTIMATE2, NULL, &default_ultimate2_mapping, NULL, 0);
}
