/*
 * Сopyright 2026 Kamertone (Concept)
 * Copyright 2026 Alvillynl (Implementation)
 * 
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 * 
 *     http://www.apache.org/licenses/LICENSE-2.0
 * 
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
*/

#include <stdint.h>
#include "memory.h"
#include "prng.h"

static uint8_t* image_buffer = 0;

void _start(void) {}

void init_buffer(uint32_t width, uint32_t height) {
    heap_init();

    uint64_t bytes = (uint64_t)width * height * 4;
    if (bytes > UINT32_MAX) {
        image_buffer = 0;
        return;
    }

    image_buffer = (uint8_t*)heap_alloc((uint32_t)bytes);
}

static inline void draw_pixel(
    uint8_t* buf, uint32_t w, uint32_t h,
    int x, int y,
    uint8_t r, uint8_t g, uint8_t b
) {
    if ((unsigned)x >= w || (unsigned)y >= h) return;

    uint32_t i = ((uint32_t)y * w + (uint32_t)x) * 4;

    buf[i]     = r;
    buf[i + 1] = g;
    buf[i + 2] = b;
    buf[i + 3] = 255;
}

static inline void draw_pixel_blend(
    uint8_t* buf, uint32_t w, uint32_t h,
    int x, int y,
    uint8_t r, uint8_t g, uint8_t b, uint8_t a
) {
    if ((unsigned)x >= w || (unsigned)y >= h) return;

    uint32_t i = ((uint32_t)y * w + (uint32_t)x) * 4;

    buf[i]     = (buf[i]     * (255 - a) + r * a) / 255;
    buf[i + 1] = (buf[i + 1] * (255 - a) + g * a) / 255;
    buf[i + 2] = (buf[i + 2] * (255 - a) + b * a) / 255;
}

static void draw_circle(
    uint8_t* buf, uint32_t w, uint32_t h,
    int cx, int cy, int radius,
    uint8_t r, uint8_t g, uint8_t b
) {
    int rr = radius * radius;

    for (int dy = -radius; dy <= radius; dy++) {
        for (int dx = -radius; dx <= radius; dx++) {
            if (dx * dx + dy * dy <= rr) {
                draw_pixel(buf, w, h, cx + dx, cy + dy, r, g, b);
            }
        }
    }
}

static void draw_vline(
    uint8_t* buf, uint32_t w, uint32_t h,
    int cx, int y, int length, int thickness,
    uint8_t r, uint8_t g, uint8_t b
) {
    if (thickness < 1) thickness = 1;

    for (int dy = 0; dy < length; dy++) {
        for (int dx = -thickness / 2; dx <= thickness / 2; dx++) {
            draw_pixel(buf, w, h, cx + dx, y + dy, r, g, b);
        }
    }
}

static void draw_slanted_limb(
    uint8_t* buf, uint32_t w, uint32_t h,
    int cx, int y, int length, int thickness,
    int side, int tilt,
    uint8_t r, uint8_t g, uint8_t b
) {
    if (length <= 0) return;

    for (int dy = 0; dy < length; dy++) {
        int offset = side * tilt * dy / length;

        draw_vline(
            buf, w, h,
            cx + offset, y + dy, 1, thickness,
            r, g, b
        );
    }
}

static void draw_shadow(
    uint8_t* buf, uint32_t w, uint32_t h,
    int cx, int cy, int size
) {
    int rx = size / 2;
    int ry = size / 14;

    if (rx < 3) rx = 3;
    if (ry < 1) ry = 1;

    for (int dy = -ry; dy <= ry; dy++) {
        for (int dx = -rx; dx <= rx; dx++) {
            int nx = dx * 100 / rx;
            int ny = dy * 100 / ry;

            if (nx * nx + ny * ny <= 10000) {
                draw_pixel_blend(
                    buf, w, h,
                    cx + dx, cy + dy,
                    0, 0, 0, 55
                );
            }
        }
    }
}

static void draw_person(
    uint8_t* buf, uint32_t w, uint32_t h,
    int cx, int feet_y, int size,
    uint8_t r, uint8_t g, uint8_t b
) {
    if (size <= 0) return;

    uint8_t dr = r * 68 / 100;
    uint8_t dg = g * 68 / 100;
    uint8_t db = b * 68 / 100;

    if (size < 10) {
        int radius = size / 2;
        if (radius < 1) radius = 1;

        draw_circle(
            buf, w, h,
            cx, feet_y - size + radius,
            radius, r, g, b
        );

        draw_vline(
            buf, w, h,
            cx, feet_y - size + radius * 2,
            size - radius * 2, radius,
            r, g, b
        );

        return;
    }

    int head_r = size / 14;
    if (head_r < 2) head_r = 2;

    int neck_h = size / 22;
    if (neck_h < 2) neck_h = 2;

    int torso_h = size * 34 / 100;
    if (torso_h < 4) torso_h = 4;

    int shoulder_w = size * 34 / 100;
    int waist_w = size * 23 / 100;

    if (shoulder_w < 4) shoulder_w = 4;
    if (waist_w < 3) waist_w = 3;

    int arm_w = size / 15;
    if (arm_w < 2) arm_w = 2;

    int arm_h = torso_h + size / 10;
    int arm_tilt = size / 18;

    int leg_w = size / 13;
    if (leg_w < 2) leg_w = 2;

    int leg_gap = size / 12;
    if (leg_gap < 2) leg_gap = 2;

    int head_y = feet_y - size + head_r;
    int neck_y = head_y + head_r;
    int shoulder_y = neck_y + neck_h - 1;
    int hip_y = shoulder_y + torso_h;

    draw_circle(
        buf, w, h,
        cx, head_y, head_r,
        r, g, b
    );

    draw_vline(
        buf, w, h,
        cx, neck_y, neck_h + 1,
        shoulder_w / 7,
        r, g, b
    );

    int arm_offset = shoulder_w / 2 - arm_w / 2;

    draw_slanted_limb(
        buf, w, h,
        cx - arm_offset,
        shoulder_y + 2,
        arm_h, arm_w,
        -1, arm_tilt,
        dr, dg, db
    );

    draw_slanted_limb(
        buf, w, h,
        cx + arm_offset,
        shoulder_y + 2,
        arm_h, arm_w,
        +1, arm_tilt,
        dr, dg, db
    );

    for (int dy = 0; dy < torso_h; dy++) {
        int cw = shoulder_w -
            (shoulder_w - waist_w) * dy / torso_h;

        for (int dx = -cw / 2; dx <= cw / 2; dx++) {
            draw_pixel(
                buf, w, h,
                cx + dx, shoulder_y + dy,
                r, g, b
            );
        }
    }

    int leg_length = feet_y - hip_y;
    int leg_offset = leg_gap / 2 + leg_w / 2;

    draw_vline(
        buf, w, h,
        cx - leg_offset, hip_y,
        leg_length, leg_w,
        dr, dg, db
    );

    draw_vline(
        buf, w, h,
        cx + leg_offset, hip_y,
        leg_length, leg_w,
        dr, dg, db
    );
}

static uint8_t random_color(PRNG* rng, int base, int variation) {
    int value = base +
        (int)prng_range(rng, variation * 2 + 1) - variation;

    if (value < 0) value = 0;
    if (value > 255) value = 255;

    return (uint8_t)value;
}

void generate_people(
    uint32_t width, uint32_t height,
    uint32_t count, uint32_t seed,
    uint32_t person_size
) {
    if (!image_buffer || !width || !height ||
        !count || !person_size) return;

    uint32_t pixels = width * height;

    for (uint32_t i = 0; i < pixels; i++) {
        uint32_t p = i * 4;

        image_buffer[p]     = 15;
        image_buffer[p + 1] = 15;
        image_buffer[p + 2] = 20;
        image_buffer[p + 3] = 255;
    }

    PRNG rng;
    prng_seed(&rng, seed);

    const int base_r = 180;
    const int base_g = 30;
    const int base_b = 50;

    int center_x = width / 2;
    int center_y = height / 2;

    int jitter = person_size / 5;
    if (jitter < 1) jitter = 1;

    int spacing = person_size + jitter * 2 + 2;

    uint32_t grid_n = 1;

    while ((uint64_t)grid_n * grid_n < count) {
        grid_n++;
    }

    int half = grid_n / 2;

    int margin = person_size / 2 + 40;

    if (margin > (int)width / 2)
        margin = width / 2;

    if (margin > (int)height / 2)
        margin = height / 2;

    for (uint32_t i = 0; i < count; i++) {
        int row = i / grid_n;
        int col = i % grid_n;

        int x = center_x +
            (col - half) * spacing +
            (int)prng_range(&rng, jitter * 2 + 1) - jitter;

        int y = center_y +
            (row - half) * spacing +
            (int)prng_range(&rng, jitter * 2 + 1) - jitter;

        if (x < margin) x = margin;
        if (x > (int)width - margin)
            x = width - margin;

        if (y < margin) y = margin;
        if (y > (int)height - margin)
            y = height - margin;

        int feet_y = y + person_size / 2;

        uint8_t r = random_color(&rng, base_r, 12);
        uint8_t g = random_color(&rng, base_g, 6);
        uint8_t b = random_color(&rng, base_b, 6);

        draw_shadow(
            image_buffer, width, height,
            x, feet_y + 2, person_size
        );

        draw_person(
            image_buffer, width, height,
            x, feet_y, person_size,
            r, g, b
        );
    }
}

uint8_t* get_buffer(void) {
    return image_buffer;
}
