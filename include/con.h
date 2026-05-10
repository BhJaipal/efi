/**
 * Copyright (C) 2026 BhJaipal <jaipalbhanwariya001@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * @author BhJaipal
 */

#ifndef CON_H
#define CON_H

#define hide_copyright
#undef hide_copyright

#include "types.h"

#define EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL_GUID \
    { 0x387477c2, 0x69c7, 0x11d2, {0x8e, 0x39, 0x0, 0xa0, 0xc9, 0x69, 0x72, 0x3b} }
#define SIMPLE_TEXT_OUTPUT_PROTOCOL EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL_GUID

#define EFI_BLACK   0x00
#define EFI_BLUE    0x01
#define EFI_GREEN   0x02
#define EFI_CYAN            (EFI_BLUE | EFI_GREEN)
#define EFI_RED     0x04
#define EFI_MAGENTA         (EFI_BLUE | EFI_RED)
#define EFI_BROWN           (EFI_GREEN | EFI_RED)
#define EFI_LIGHTGRAY       (EFI_BLUE | EFI_GREEN | EFI_RED)
#define EFI_BRIGHT  0x08
#define EFI_DARKGRAY        (EFI_BRIGHT)
#define EFI_LIGHTBLUE       (EFI_BLUE | EFI_BRIGHT)
#define EFI_LIGHTGREEN      (EFI_GREEN | EFI_BRIGHT)
#define EFI_LIGHTCYAN       (EFI_CYAN | EFI_BRIGHT)
#define EFI_LIGHTRED        (EFI_RED | EFI_BRIGHT)
#define EFI_LIGHTMAGENTA    (EFI_MAGENTA | EFI_BRIGHT)
#define EFI_YELLOW          (EFI_BROWN | EFI_BRIGHT)
#define EFI_WHITE           (EFI_BLUE | EFI_GREEN | EFI_RED | EFI_BRIGHT)

#define EFI_TEXT_ATTR(f,b)  ((f) | ((b) << 4))

#define EFI_BACKGROUND_BLACK        0x00
#define EFI_BACKGROUND_BLUE         0x10
#define EFI_BACKGROUND_GREEN        0x20
#define EFI_BACKGROUND_CYAN         (EFI_BACKGROUND_BLUE | EFI_BACKGROUND_GREEN)
#define EFI_BACKGROUND_RED          0x40
#define EFI_BACKGROUND_MAGENTA      (EFI_BACKGROUND_BLUE | EFI_BACKGROUND_RED)
#define EFI_BACKGROUND_BROWN        (EFI_BACKGROUND_GREEN | EFI_BACKGROUND_RED)
#define EFI_BACKGROUND_LIGHTGRAY    (EFI_BACKGROUND_BLUE | EFI_BACKGROUND_GREEN | EFI_BACKGROUND_RED)


STRUCT(simple_text_output_mode_t, simple_text_output_mode_t);

struct simple_text_output_mode_t {
    sint32_t  max_mode;
    // current settings
    sint32_t  mode;
    sint32_t  attribute;
    sint32_t  cursor_column;
    sint32_t  cursor_row;
    bool    cursor_visible;
};

STRUCT(simple_text_output_interface_t, simple_text_output_interface_t, efi_simple_text_out_protocol_t);

/** UEFI console error and output */
struct simple_text_output_interface_t {
	/**
	 * @brief reset stdout/err
	 * @param This
	 * @param extended_verification should do extended verification or not
	 */
	efi_status (*reset) (
		input struct simple_text_output_interface_t *This,
		input bool                                  extended_verification);

	/**
	 * Prints string
	 * @param This
	 * @param string
	 */
	efi_status (*output_string) (
		input struct simple_text_output_interface_t *This,
		input sint16_t                                *string);

	/**
	 * Check if console supports this string
	 * @param This
	 * @param string
	 */
	efi_status (*test_string) (
		input struct simple_text_output_interface_t *This,
		input sint16_t                                *string);

	/**
	 * Gets console information for a specific mode
	 * @param This
	 * @param[in]  mode_number
	 * @param[out] columns
	 * @param[out] rows
	 */
	efi_status (*query_mode) (
		input struct simple_text_output_interface_t *This,
		input uint64_t                                mode_number,
		output uint64_t                               *columns,
		output uint64_t                               *rows);

	/**
	 * @param This
	 * @param mode_number
	 */
	efi_status (*set_mode) (
		input struct simple_text_output_interface_t *This,
		input uint64_t                                mode_number);

	/**
	 * @param This
	 * @param attribute attributes like foreground and background color
	 */
	efi_status (*set_attribute) (
		input struct simple_text_output_interface_t *This,
		input uint64_t                                attribute);

	/*
	 * @param This
	 */
    efi_status (*clear_screen) (
		input struct simple_text_output_interface_t     *This);

	/**
	 * @param This
	 * @param column
	 * @param row
	 */
	efi_status (*set_cursor_position) (
		input struct simple_text_output_interface_t     *This,
		input uint64_t                                    column,
		input uint64_t                                    row);

	/**
	 * @param This
	 * @param enable
	 */
	efi_status (*enable_cursor) (
		input struct simple_text_output_interface_t     *This,
		input bool                                      enable);

    /** Current console output mode info */
    simple_text_output_mode_t         *mode;
};

// Define's for required EFI Unicode Box Draw character

#define BOXDRAW_HORIZONTAL                  0x2500
#define BOXDRAW_VERTICAL                    0x2502
#define BOXDRAW_DOWN_RIGHT                  0x250c
#define BOXDRAW_DOWN_LEFT                   0x2510
#define BOXDRAW_UP_RIGHT                    0x2514
#define BOXDRAW_UP_LEFT                     0x2518
#define BOXDRAW_VERTICAL_RIGHT              0x251c
#define BOXDRAW_VERTICAL_LEFT               0x2524
#define BOXDRAW_DOWN_HORIZONTAL             0x252c
#define BOXDRAW_UP_HORIZONTAL               0x2534
#define BOXDRAW_VERTICAL_HORIZONTAL         0x253c

#define BOXDRAW_DOUBLE_HORIZONTAL           0x2550
#define BOXDRAW_DOUBLE_VERTICAL             0x2551
#define BOXDRAW_DOWN_RIGHT_DOUBLE           0x2552
#define BOXDRAW_DOWN_DOUBLE_RIGHT           0x2553
#define BOXDRAW_DOUBLE_DOWN_RIGHT           0x2554

#define BOXDRAW_DOWN_LEFT_DOUBLE            0x2555
#define BOXDRAW_DOWN_DOUBLE_LEFT            0x2556
#define BOXDRAW_DOUBLE_DOWN_LEFT            0x2557

#define BOXDRAW_UP_RIGHT_DOUBLE             0x2558
#define BOXDRAW_UP_DOUBLE_RIGHT             0x2559
#define BOXDRAW_DOUBLE_UP_RIGHT             0x255a

#define BOXDRAW_UP_LEFT_DOUBLE              0x255b
#define BOXDRAW_UP_DOUBLE_LEFT              0x255c
#define BOXDRAW_DOUBLE_UP_LEFT              0x255d

#define BOXDRAW_VERTICAL_RIGHT_DOUBLE       0x255e
#define BOXDRAW_VERTICAL_DOUBLE_RIGHT       0x255f
#define BOXDRAW_DOUBLE_VERTICAL_RIGHT       0x2560

#define BOXDRAW_VERTICAL_LEFT_DOUBLE        0x2561
#define BOXDRAW_VERTICAL_DOUBLE_LEFT        0x2562
#define BOXDRAW_DOUBLE_VERTICAL_LEFT        0x2563

#define BOXDRAW_DOWN_HORIZONTAL_DOUBLE      0x2564
#define BOXDRAW_DOWN_DOUBLE_HORIZONTAL      0x2565
#define BOXDRAW_DOUBLE_DOWN_HORIZONTAL      0x2566

#define BOXDRAW_UP_HORIZONTAL_DOUBLE        0x2567
#define BOXDRAW_UP_DOUBLE_HORIZONTAL        0x2568
#define BOXDRAW_DOUBLE_UP_HORIZONTAL        0x2569

#define BOXDRAW_VERTICAL_HORIZONTAL_DOUBLE  0x256a
#define BOXDRAW_VERTICAL_DOUBLE_HORIZONTAL  0x256b
#define BOXDRAW_DOUBLE_VERTICAL_HORIZONTAL  0x256c

// EFI Required Block Elements Code Chart

#define BLOCKELEMENT_FULL_BLOCK             0x2588
#define BLOCKELEMENT_LIGHT_SHADE            0x2591

// EFI Required Geometric Shapes Code Chart
#define GEOMETRICSHAPE_UP_TRIANGLE           0x25b2
#define GEOMETRICSHAPE_RIGHT_TRIANGLE        0x25ba
#define GEOMETRICSHAPE_DOWN_TRIANGLE         0x25bc
#define GEOMETRICSHAPE_LEFT_TRIANGLE         0x25c4

// EFI Required Arrow shapes
#define ARROW_UP                            0x2191
#define ARROW_DOWN                          0x2193

// Text input protocol

#define EFI_SIMPLE_TEXT_INPUT_PROTOCOL_GUID \
    { 0x387477c1, 0x69c7, 0x11d2, {0x8e, 0x39, 0x0, 0xa0, 0xc9, 0x69, 0x72, 0x3b} }
#define SIMPLE_TEXT_INPUT_PROTOCOL EFI_SIMPLE_TEXT_INPUT_PROTOCOL_GUID

STRUCT(efi_input_key_t, efi_input_key_t);

struct efi_input_key_t {
    uint16_t                          scan_code;
    sint16_t                          unicode_char;
};

// Baseline unicode control chars

#define CHAR_NULL                       0x0000
#define CHAR_BACKSPACE                  0x0008
#define CHAR_TAB                        0x0009
#define CHAR_LINEFEED                   0x000A
#define CHAR_CARRIAGE_RETURN            0x000D

// Scan codes for base line keys

#define SCAN_NULL                       0x0000
#define SCAN_UP                         0x0001
#define SCAN_DOWN                       0x0002
#define SCAN_RIGHT                      0x0003
#define SCAN_LEFT                       0x0004
#define SCAN_HOME                       0x0005
#define SCAN_END                        0x0006
#define SCAN_INSERT                     0x0007
#define SCAN_DELETE                     0x0008
#define SCAN_PAGE_UP                    0x0009
#define SCAN_PAGE_DOWN                  0x000A
#define SCAN_F1                         0x000B
#define SCAN_F2                         0x000C
#define SCAN_F3                         0x000D
#define SCAN_F4                         0x000E
#define SCAN_F5                         0x000F
#define SCAN_F6                         0x0010
#define SCAN_F7                         0x0011
#define SCAN_F8                         0x0012
#define SCAN_F9                         0x0013
#define SCAN_F10                        0x0014
#define SCAN_F11                        0x0015
#define SCAN_F12                        0x0016
#define SCAN_ESC                        0x0017

/** UEFI console input */
typedef struct simple_input_interface_t {
	/**
	 *  @brief Resets keyboard
	 *  @param This self pointer
	 *  @param extended_verification should do extended verification or not
	*/
	efi_status (*reset) (
		input struct simple_input_interface_t   *This,
		input bool                              extended_verification);

	/**
	 *  @brief reads keyboard input
	 *  @param This self pointer
	 *  @param[out] key read key
	*/
	efi_status (*read_key_stroke) (
		input struct simple_input_interface_t   *This,
		output efi_input_key_t                  *key);

	/** @brief Wait for key press or input */
    efi_event_t             wait_for_key;
} simple_input_interface_t;

typedef simple_input_interface_t efi_simple_text_in_protocol_t;

#endif // !CON_H
