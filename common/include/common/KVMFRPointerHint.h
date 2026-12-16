/**
 * Looking Glass
 * Copyright © 2017-2026 The Looking Glass Authors
 * https://looking-glass.io
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the Free
 * Software Foundation; either version 2 of the License, or (at your option)
 * any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program; if not, write to the Free Software Foundation, Inc., 59
 * Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

#pragma once

#include <LGProtocol/KVMFRInput.h>

/*
 * Optional version 4 input status. The base LGProtocol layout is unchanged.
 * Version 3 recipients still receive zero-filled reserved fields.
 */
#define KVMFR_FEATURE_POINTER_HINT 32U

#define KVMFR_INPUT_POINTER_HINT_VERSION       4
#define KVMFR_INPUT_POINTER_HINT_MAX_AGE_MS  500
#define KVMFR_INPUT_POINTER_HINT_SUBSCRIBE  0x504d474cU

typedef enum KVMFRInputPointerMode
{
  KVMFR_INPUT_POINTER_UNKNOWN,
  KVMFR_INPUT_POINTER_VISIBLE,
  KVMFR_INPUT_POINTER_HIDDEN,
}
KVMFRInputPointerMode;

typedef struct KVMFRInputPointerSubscription
{
  uint32_t type;
  uint32_t version;
}
KVMFRInputPointerSubscription;

enum
{
  KVMFR_INPUT_POINTER_EPISODE,
  KVMFR_INPUT_POINTER_SAMPLE,
  KVMFR_INPUT_POINTER_AGE_MS,
  KVMFR_INPUT_POINTER_WORD_COUNT,
};

#if defined(__cplusplus)
#define LG_POINTER_ASSERT static_assert
#else
#define LG_POINTER_ASSERT _Static_assert
#endif

LG_POINTER_ASSERT(sizeof(KVMFRInputPointerSubscription) == 8,
  "KVMFRInputPointerSubscription size changed");
LG_POINTER_ASSERT(offsetof(KVMFRInputStatus, statusReserved) == 45,
  "KVMFRInputStatus pointer mode offset changed");
LG_POINTER_ASSERT(offsetof(KVMFRInputStatus, streamReserved) == 48,
  "KVMFRInputStatus pointer metadata offset changed");
LG_POINTER_ASSERT(sizeof(KVMFRInputStatus) == 448,
  "The pointer hint must fit the legacy input status layout");
#undef LG_POINTER_ASSERT
