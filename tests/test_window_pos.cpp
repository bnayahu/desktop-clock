// Host-side unit tests for window_pos (no Windows dependencies).
#include "../src/window_pos.h"
#include <stdio.h>

static int g_failures = 0;
static int g_checks = 0;

#define CHECK(cond) do { \
    g_checks++; \
    if (!(cond)) { \
        g_failures++; \
        printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
    } \
} while (0)

int main() {
    // Single 1920x1080 screen at the origin.
    const ScreenBounds screen = { 0, 0, 1920, 1080 };

    // Fully on screen.
    CHECK(IsPositionRestorable(100, 100, 279, 179, screen));
    CHECK(IsPositionRestorable(0, 0, 279, 179, screen));

    // Dragged a pixel above the top edge (registry WindowY = 0xffffffff).
    CHECK(IsPositionRestorable(83, -1, 279, 179, screen));

    // Partially off any edge, but at least 50px still visible.
    CHECK(IsPositionRestorable(-200, 100, 279, 179, screen));
    CHECK(IsPositionRestorable(1870, 100, 279, 179, screen));
    CHECK(IsPositionRestorable(100, -129, 279, 179, screen));
    CHECK(IsPositionRestorable(100, 1030, 279, 179, screen));

    // Less than 50px visible: reject.
    CHECK(!IsPositionRestorable(-230, 100, 279, 179, screen));
    CHECK(!IsPositionRestorable(1871, 100, 279, 179, screen));
    CHECK(!IsPositionRestorable(100, -130, 279, 179, screen));
    CHECK(!IsPositionRestorable(100, 1031, 279, 179, screen));

    // Entirely off screen.
    CHECK(!IsPositionRestorable(5000, 100, 279, 179, screen));
    CHECK(!IsPositionRestorable(100, -5000, 279, 179, screen));

    // Secondary monitor to the left of / above the primary: the virtual
    // screen has negative origin, and positions there must be kept.
    const ScreenBounds dual = { -1920, -200, 1920, 1080 };
    CHECK(IsPositionRestorable(-1500, -100, 279, 179, dual));
    CHECK(!IsPositionRestorable(-1500, -100, 279, 179, screen));

    // Secondary monitor to the right of the primary.
    const ScreenBounds wide = { 0, 0, 3840, 1080 };
    CHECK(IsPositionRestorable(2500, 300, 279, 179, wide));

    printf("%d checks, %d failures\n", g_checks, g_failures);
    return g_failures == 0 ? 0 : 1;
}
