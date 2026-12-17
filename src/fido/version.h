/*
 * This file is part of the Pico FIDO distribution (https://github.com/polhenarejos/pico-fido).
 * Copyright (c) 2022 Pol Henarejos.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published by
 * the Free Software Foundation, version 3.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef PICO_ALL_FIDO_VERSION_H
#define PICO_ALL_FIDO_VERSION_H

#if defined(PICO_ALL_VERSION_MAJOR) && defined(PICO_ALL_VERSION_MINOR)
#define PICO_FIDO_VERSION ((PICO_ALL_VERSION_MAJOR << 8) | PICO_ALL_VERSION_MINOR)
#else
// Standalone host tests do not configure the firmware project.
#define PICO_FIDO_VERSION 0x0804
#endif

#define PICO_FIDO_VERSION_MAJOR ((PICO_FIDO_VERSION >> 8) & 0xff)
#define PICO_FIDO_VERSION_MINOR (PICO_FIDO_VERSION & 0xff)

#endif
