// SPDX-License-Identifier: AGPL-3.0-only
// Host test stub for the core-0 flash journal worker. flash.c calls low_flash_task()
// while waiting for a commit; the host tests keep flash in a plain memory buffer,
// so there is no journal to drain.
void low_flash_task(void) {}
// Core-1 flash setup is a no-op on the host; usb.c calls it when it starts core-1 work.
void low_flash_init_core1(void) {}
