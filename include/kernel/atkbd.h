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
#ifndef ATKBD_H
#define ATKBD_H

#define hide_copyright
#undef hide_copyright

enum KEY_CODES {
	KEY_F9 = 1,
	KEY_NOT_EXIST02,
	KEY_F5,
	KEY_F3,
	KEY_F1,
	KEY_F2,
	KEY_F12,
	KEY_NOT_EXIST08,
	KEY_F10,
	KEY_F8,
	KEY_F6,
	KEY_F4,
	KEY_TAB,
	KEY_BACKTICK,

	KEY_L_ALT  = 0x11,
	KEY_L_SHIFT,
	KEY_NOT_EXIST13,
	KEY_L_CTRL,
	KEY_Q,
	KEY_1,
	KEY_NOT_EXIST17,
	KEY_NOT_EXIST18,
	KEY_NOT_EXIST19,
	KEY_Z,
	KEY_S,
	KEY_A,
	KEY_W,
	KEY_2,

	KEY_C = 0x21,
	KEY_X,
	KEY_D,
	KEY_E,
	KEY_4,
	KEY_3,
	KEY_NOT_EXIST27,
	KEY_NOT_EXIST28,
	KEY_SPACE,
	KEY_V,
	KEY_F,
	KEY_T,
	KEY_R,
	KEY_5,

	KEY_N = 0x31,
	KEY_B,
	KEY_H,
	KEY_G,
	KEY_Y,
	KEY_6,
	KEY_NOT_EXIST37,
	KEY_NOT_EXIST38,
	KEY_NOT_EXIST39,
	KEY_M,
	KEY_J,
	KEY_U,
	KEY_7,
	KEY_8,

	KEY_COMMA = 0x41,
	KEY_K,
	KEY_I,
	KEY_O,
	KEY_0,
	KEY_9,
	KEY_NOT_EXIST47,
	KEY_NOT_EXIST48,
	KEY_FULLSTOP,
	KEY_SLASH,
	KEY_L,
	KEY_SEMICOLON,
	KEY_P,
	KEY_MINUS,

	KEY_NOT_EXIST51 = 0x51,
	KEY_SINGLE_QUOTE,
	KEY_NOT_EXIST52,
	KEY_OPEN_BRAC,
	KEY_EQ,
	KEY_NOT_EXIST56,
	KEY_NOT_EXIST57,
	KEY_CAPS,
	KEY_R_SHIFT,
	KEY_ENTER,
	KEY_CLOSE_BRAC,
	KEY_NOT_EXIST5C,
	KEY_BACKSLASH,

	KEY_BACKSPACE = 0x66,
	KEY_KP_1  = 0x69,
	KEY_KP_4  = 0x6B,
	KEY_KP_7  = 0x6C,

	KEY_KP_0   = 0x70,
	KEY_KP_FULL_STOP,
	KEY_KP_2,
	KEY_KP_5,
	KEY_KP_6,
	KEY_KP_8,
	KEY_ESC,
	KEY_NUMLOCK,
	KEY_F11,
	KEY_KP_PLUS,
	KEY_KP_3,
	KEY_KP_MINUS,
	KEY_KP_MUL,
	KEY_KP_9,
	KEY_SCROLL,
};

enum EXTRA_KEYS {
	KEY_WWW_SEARCH   = 0x10,
	KEY_R_ALT        = 0x11,
	KEY_PRNT_SCRN2   = 0x12,
	KEY_R_CTRL       = 0x14,
	KEY_PREV_TRACK   = 0x4D,
	KEY_L_SUPER      = 0x1F,
	KEY_WWW_FAV      = 0x18,

	KEY_WWW_REFRESH  = 0x20,
	KEY_VOL_DOWN     = 0x21,
	KEY_MUTE         = 0x23,
	KEY_R_SUPER      = 0x27,
	KEY_WWW_STOP     = 0x28,
	KEY_CALC         = 0x2B,
	KEY_APPS         = 0x2F,

	KEY_WWW_FORWARD  = 0x30,
	KEY_VOL_UP       = 0x32,
	KEY_PLAY         = 0x34,
	KEY_POWER        = 0x37,
	KEY_WWW_BACK     = 0x38,
	KEY_WWW_HOME     = 0x3A,
	KEY_STOP         = 0x3B,
	KEY_SLEEP        = 0x3F,

	KEY_MY_COMP      = 0x40,
	KEY_EMAIL        = 0x48,
	KEY_KP_DIV       = 0x4A,
	KEY_NEXT_TRACK   = 0x4D,
	KEY_MEDIA_SELECT = 0x50,
	KEY_KP_ENTER     = 0x5A,
	KEY_WAKE         = 0x5E,

	KEY_END          = 0x69,
	KEY_LEFT_ARR     = 0x6B,
	KEY_HOME         = 0x6C,
	KEY_INSERT       = 0x70,
	KEY_DELETE       = 0x71,
	KEY_DOWN_ARR     = 0x72,
	KEY_RIGHT_ARR    = 0x74,
	KEY_UP_ARR       = 0x75,
	KEY_PAUSE        = 0x77,
	KEY_PG_DOWN      = 0x7A,
	KEY_PRNT_SCRN    = 0x7C,
	KEY_PG_UP        = 0x7D,
};

void kbd_disable_translation();

#endif /* ifndef ATKBD_H */
