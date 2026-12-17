/**
*    A file to specify the commands of the ILI9341 screen
*    Copyright (C) 2026  Garrett Moore
*
*    This program is free software: you can redistribute it and/or modify
*    it under the terms of the GNU General Public License as published by
*    the Free Software Foundation, either version 3 of the License, or
*    (at your option) any later version.
*
*    This program is distributed in the hope that it will be useful,
*    but WITHOUT ANY WARRANTY; without even the implied warranty of
*    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
*    GNU General Public License for more details.
*
*    You should have received a copy of the GNU General Public License
*    along with this program.  If not, see <https://www.gnu.org/licenses/>.
*
*/ 


#ifndef ILI9341_H
#define ILI9341_H

#define ILI9341_SCREEN_WIDTH                                   240
#define ILI9341_SCREEN_HEIGHT                                  320

// Commands

#define ILI9341_CMD_NO_OPERATION                               0x00
#define ILI9341_CMD_SOFTWARE_RESET                             0x01
#define ILI9341_CMD_READ_DISPLAY_IDENTIFICATION_INFORMATION    0x04
#define ILI9341_CMD_READ_DISPLAY_STATUS                        0x09
#define ILI9341_CMD_READ_DISPLAY_POWER_MODE                    0x0A
#define ILI9341_CMD_READ_DISPLAY_MADCTL                        0x0B
#define ILI9341_CMD_READ_DISPLAY_PIXEL_FORMAT                  0x0C
#define ILI9341_CMD_READ_DISPLAY_IMAGE_FORMAT                  0x0D
#define ILI9341_CMD_READ_DISPLAY_SIGNAL_MODE                   0x0E
#define ILI9341_CMD_READ_DISPLAY_SELF_DIAGNOSTIC_RESULT        0x0F
#define ILI9341_CMD_ENTER_SLEEP_MODE                           0x10
#define ILI9341_CMD_SLEEP_OUT                                  0x11
#define ILI9341_CMD_PARTIAL_MODE_ON                            0x12
#define ILI9341_CMD_NORMAL_DISPLAY_MODE_ON                     0x13
#define ILI9341_CMD_DISPLAY_INVERSION_MODE_OFF                 0x20
#define ILI9341_CMD_DISPLAY_INVERSION_MODE_ON                  0x21
#define ILI9341_CMD_GAMMA_SET                                  0x26
#define ILI9341_CMD_DISPLAY_OFF                                0x28
#define ILI9341_CMD_DISPLAY_ON                                 0x29
#define ILI9341_CMD_COLUMN_ADDRESS_SET                         0x2A
#define ILI9341_CMD_PAGE_ADDRESS_SET                           0x2B
#define ILI9341_CMD_MEMORY_WRITE                               0x2C
#define ILI9341_CMD_COLOR_SET                                  0x2D
#define ILI9341_CMD_MEMORY_READ                                0x2E
#define ILI9341_CMD_PARTIAL_AREA                               0x30
#define ILI9341_CMD_VERTICAL_SCROLLING_DEFINITION              0x33
#define ILI9341_CMD_TEARING_EFFECT_LINE_OFF                    0x34
#define ILI9341_CMD_TEARING_EFFECT_LINE_ON                     0x35
#define ILI9341_CMD_MEMORY_ACCESS_CONTROL                      0x36
#define ILI9341_CMD_VERTICAL_SCROLLING_START_ADDRESS           0x37
#define ILI9341_CMD_IDLE_MODE_OFF                              0x38
#define ILI9341_CMD_IDLE_MODE_ON                               0x39
#define ILI9341_CMD_PIXEL_FORMAT_SET                           0x3A
#define ILI9341_CMD_WRITE_MEMORY_CONTINUE                      0x3C
#define ILI9341_CMD_READ_MEMORY_CONTINUE                       0x3E
#define ILI9341_CMD_SET_TEAR_SCANLINE                          0x44
#define ILI9341_CMD_GET_SCANLINE                               0x45
#define ILI9341_CMD_WRITE_DISPLAY_BRIGHTNESS                   0x51
#define ILI9341_CMD_READ_DISPLAY_BRIGHTNESS                    0x52
#define ILI9341_CMD_WRITE_CTRL_DISPLAY                         0x53
#define ILI9341_CMD_READ_CTRL_DISPLAY                          0x54
#define ILI9341_CMD_WRITE_CONTENT_ADAPTIVE_BRIGHTNESS_CONTROL  0x55
#define ILI9341_CMD_READ_CONTENT_ADAPTIVE_BRIGHTNESS_CONTROL   0x56
#define ILI9341_CMD_WRITE_CABC_MINIMUM_BRIGHTNESS              0x5E
#define ILI9341_CMD_READ_CABC_MINIMUM_BRIGHTNESS               0x5F
#define ILI9341_CMD_READ_ID_1                                  0xDA
#define ILI9341_CMD_READ_ID_2                                  0xDB
#define ILI9341_CMD_READ_ID_3                                  0xDC
#define ILI9341_CMD_RGB_INTERFACE_SIGNAL_CONTROL               0xB0
#define ILI9341_CMD_FRAME_CONTROL_NORMAL_MODE                  0xB1
#define ILI9341_CMD_FRAME_CONTROL_IDLE_MODE                    0xB2
#define ILI9341_CMD_FRAME_CONTROL_PARTIAL_MODE                 0xB3
#define ILI9341_CMD_DISPLAY_INVERSION_CONTROL                  0xB4
#define ILI9341_CMD_BLANKING_PORCH_CONTROL                     0xB5
#define ILI9341_CMD_DISPLAY_FUNCTION_CONTROL                   0xB6
#define ILI9341_CMD_ENTRY_MODE_SET                             0xB7
#define ILI9341_CMD_BACKLIGHT_CONTROL_1                        0xB8
#define ILI9341_CMD_BACKLIGHT_CONTROL_2                        0xB9
#define ILI9341_CMD_BACKLIGHT_CONTROL_3                        0xBA
#define ILI9341_CMD_BACKLIGHT_CONTROL_4                        0xBB
#define ILI9341_CMD_BACKLIGHT_CONTROL_5                        0xBC
#define ILI9341_CMD_BACKLIGHT_CONTROL_7                        0xBE
#define ILI9341_CMD_BACKLIGHT_CONTROL_8                        0xBF
#define ILI9341_CMD_POWER_CONTROL_1                            0xC0
#define ILI9341_CMD_POWER_CONTROL_2                            0xC1
#define ILI9341_CMD_VCOM_CONTROL_1                             0xC5
#define ILI9341_CMD_VCOM_CONTROL_2                             0xC7
#define ILI9341_CMD_NV_MEMORY_WRITE                            0xD0
#define ILI9341_CMD_NV_MEMORY_PROTECTION_KEY                   0xD1
#define ILI9341_CMD_NV_MEMORY_STATUS_READ                      0xD2
#define ILI9341_CMD_READ_ID_4                                  0xD3
#define ILI9341_CMD_POSITIVE_GAMMA_CORRECTION                  0xE0
#define ILI9341_CMD_NEGATIVE_GAMMA_CORRECTION                  0xE1
#define ILI9341_CMD_DIGITAL_GAMMA_CONTROL_1                    0xE2
#define ILI9341_CMD_DIGITAL_GAMMA_CONTROL_2                    0xE3
#define ILI9341_CMD_INTERFACE_CONTROL                          0xF6
#define ILI9341_CMD_POWER_CONTROL_A                            0xCB
#define ILI9341_CMD_POWER_CONTROL_B                            0xCF
#define ILI9341_CMD_DRIVER_TIMING_CONTROL_A                    0xE8
#define ILI9341_CMD_EXT_DRIVER_TIMING_CONTROL_A                0xE9
#define ILI9341_CMD_DRIVER_TIMING_CONTROL_B                    0xEA
#define ILI9341_CMD_POWER_ON_SEQUENCE_CONTROL                  0xED
#define ILI9341_CMD_ENABLE_3G                                  0xF2
#define ILI9341_CMD_PUMP_RATIO_CONTROL                         0xF7


// Parameters

#define ILI9341_PARAM_1_GAMMA_CURVE_BITS                       0x01
#define ILI9341_PARAM_1_NO_ROTATION                            0x28
#define ILI9341_PARAM_1_ROTATE_180                             0xE8
#define ILI9341_PARAM_1_ROTATE_90                              0x48
#define ILI9341_PARAM_1_ROTATE_270                             0x88
#define ILI9341_PARAM_1_18_BITS_INTERFACE_PIXEL_FORMAT         0x66
#define ILI9341_PARAM_1_INTERNAL_CLOCK_DIVISION_RATIO_BITS     0x00
#define ILI9341_PARAM_2_CLOCK_PER_LINE_BITS                    0x1B
#define ILI9341_PARAM_1_PTG_PT_BITS                            0x0A
#define ILI9341_PARAM_2_ISC_SM_SS_GS_REV_BITS                  0x82
#define ILI9341_PARAM_3_NL_BITS                                0x27
#define ILI9341_PARAM_4_PCDIV_BITS                             0x00
#define ILI9341_PARAM_1_GAS_DTE_GON_BITS                       0x06
#define ILI9341_PARAM_1_GVDD_VOLTAGE_LEVEL_BITS                0x21
#define ILI9341_PARAM_1_OPERATING_VOLTAGE_STEP_UP_FACTOR_BITS  0x10
#define ILI9341_PARAM_1_VCOMH_VOLTAGE_BITS                     0x31
#define ILI9341_PARAM_2_VCOML_VOLTAGE_BITS                     0x3C
#define ILI9341_PARAM_1_VCOM_OFFSET_VOLTAGE_BITS               0xC0
#define ILI9341_PARAM_1_POSITIVE_GAMMA_CORRECTION_BITS         0x1F
#define ILI9341_PARAM_2_POSITIVE_GAMMA_CORRECTION_BITS         0x1A
#define ILI9341_PARAM_3_POSITIVE_GAMMA_CORRECTION_BITS         0x18
#define ILI9341_PARAM_4_POSITIVE_GAMMA_CORRECTION_BITS         0x0A
#define ILI9341_PARAM_5_POSITIVE_GAMMA_CORRECTION_BITS         0x0F
#define ILI9341_PARAM_6_POSITIVE_GAMMA_CORRECTION_BITS         0x06
#define ILI9341_PARAM_7_POSITIVE_GAMMA_CORRECTION_BITS         0x45
#define ILI9341_PARAM_8_POSITIVE_GAMMA_CORRECTION_BITS         0x87
#define ILI9341_PARAM_9_POSITIVE_GAMMA_CORRECTION_BITS         0x32
#define ILI9341_PARAM_10_POSITIVE_GAMMA_CORRECTION_BITS        0x0A
#define ILI9341_PARAM_11_POSITIVE_GAMMA_CORRECTION_BITS        0x07
#define ILI9341_PARAM_12_POSITIVE_GAMMA_CORRECTION_BITS        0x02
#define ILI9341_PARAM_13_POSITIVE_GAMMA_CORRECTION_BITS        0x07
#define ILI9341_PARAM_14_POSITIVE_GAMMA_CORRECTION_BITS        0x05
#define ILI9341_PARAM_15_POSITIVE_GAMMA_CORRECTION_BITS        0x00
#define ILI9341_PARAM_1_NEGATIVE_GAMMA_CORRECTION_BITS         0x00
#define ILI9341_PARAM_2_NEGATIVE_GAMMA_CORRECTION_BITS         0x25
#define ILI9341_PARAM_3_NEGATIVE_GAMMA_CORRECTION_BITS         0x27
#define ILI9341_PARAM_4_NEGATIVE_GAMMA_CORRECTION_BITS         0x05
#define ILI9341_PARAM_5_NEGATIVE_GAMMA_CORRECTION_BITS         0x10
#define ILI9341_PARAM_6_NEGATIVE_GAMMA_CORRECTION_BITS         0x09
#define ILI9341_PARAM_7_NEGATIVE_GAMMA_CORRECTION_BITS         0x3A
#define ILI9341_PARAM_8_NEGATIVE_GAMMA_CORRECTION_BITS         0x78
#define ILI9341_PARAM_9_NEGATIVE_GAMMA_CORRECTION_BITS         0x4D
#define ILI9341_PARAM_10_NEGATIVE_GAMMA_CORRECTION_BITS        0x05
#define ILI9341_PARAM_11_NEGATIVE_GAMMA_CORRECTION_BITS        0x18
#define ILI9341_PARAM_12_NEGATIVE_GAMMA_CORRECTION_BITS        0x0D
#define ILI9341_PARAM_13_NEGATIVE_GAMMA_CORRECTION_BITS        0x38
#define ILI9341_PARAM_14_NEGATIVE_GAMMA_CORRECTION_BITS        0x3A
#define ILI9341_PARAM_15_NEGATIVE_GAMMA_CORRECTION_BITS        0x1F
#define ILI9341_PARAM_1_POWER_CONTROL_A_BITS                   0x39
#define ILI9341_PARAM_2_POWER_CONTROL_A_BITS                   0x2C
#define ILI9341_PARAM_3_POWER_CONTROL_A_BITS                   0x00
#define ILI9341_PARAM_4_VCORE_CONTROL_BITS                     0x34
#define ILI9341_PARAM_5_DDVDH_CONTROL_BITS                     0x02
#define ILI9341_PARAM_1_POWER_CONTROL_B_BITS                   0x00
#define ILI9341_PARAM_2_POWER_CONTROL_B_BITS                   0x81
#define ILI9341_PARAM_3_POWER_CONTROL_B_BITS                   0x30
#define ILI9341_PARAM_1_GATE_DRIVER_NON_OVERLAP_BITS           0x84
#define ILI9341_PARAM_2_EQ_CR_TIMING_CONTROL_BITS              0x11
#define ILI9341_PARAM_3_PRE_CHARGE_TIMING_CONTROL_BITS         0x7A
#define ILI9341_PARAM_1_GATE_DRIVER_TIMING_CONTROL_B_BITS      0x66
#define ILI9341_PARAM_2_DRIVER_TIMING_CONTROL_B_BITS           0x00
#define ILI9341_PARAM_1_SOFT_START_CONTROL_BITS                0x55
#define ILI9341_PARAM_2_DDVDH_VCL_ENABLE_BITS                  0x01
#define ILI9341_PARAM_3_VGL_VGH_ENABLE_BITS                    0x23
#define ILI9341_PARAM_4_DDVDH_ENHANCE_MODE_ENABLE_BITS         0x01
#define ILI9341_PARAM_1_GAMMA_CONTROL_ENABLE_BITS              0x02
#define ILI9341_PARAM_1_PUMP_RATIO_CONTROL_BITS                0x10

#endif

