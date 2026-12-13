/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stdint.h>
#include <stdlib.h>

/*
 * libcamera_dirty.so carries an old ncnn whose fastMalloc() reserves no
 * slack past the end of a Mat, while its NEON convolution kernels load up
 * to 16 bytes beyond the last row. With Scudo the end of a large allocation
 * borders a guard page, so the lens dirty detection crashes the camera
 * provider. Upstream ncnn fixed this by padding every allocation with
 * NCNN_MALLOC_OVERREAD, do the same for the malloc() calls of this library,
 * which are renamed to pmallc() as it must keep the length of "malloc".
 */
#define NCNN_MALLOC_OVERREAD 64

extern "C" void* pmallc(size_t size) {
    if (size > SIZE_MAX - NCNN_MALLOC_OVERREAD) {
        return nullptr;
    }

    return malloc(size + NCNN_MALLOC_OVERREAD);
}
