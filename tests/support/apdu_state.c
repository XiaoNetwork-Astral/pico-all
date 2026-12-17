// SPDX-License-Identifier: AGPL-3.0-only
// Host test definition of the APDU state object. The real definition lives in apdu.c,
// which drags in the USB transport; app_registry.c only needs the object to exist.
#include "apdu.h"

struct apdu apdu;
