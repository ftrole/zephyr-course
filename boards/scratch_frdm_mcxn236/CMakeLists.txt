#
# Copyright 2024 NXP
#
# SPDX-License-Identifier: Apache-2.0
#

zephyr_library()
zephyr_library_sources(scratch_board_init.c)
zephyr_library_sources(${ZEPHYR_BASE}/boards/nxp/frdm_mcxn236/board.c)
