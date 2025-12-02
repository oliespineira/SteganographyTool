#include "image_analysis.h"

#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdio.h>

#define BLOCK_SIZE 8

// Calculate median of a small array (simple bubble sort for 8x8 blocks)
static float calculate_small_median(float *arr, int size) {
    // Create a copy to avoid modifying original
    float *temp = (float *)malloc(size * sizeof(float));
    if (!temp) return 0.0f;
    memcpy(temp, arr, size * sizeof(float));
    
    // Bubble sort
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (temp[j] > temp[j + 1]) {
                float swap = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = swap;
            }
        }
    }
    
    float median = temp[size / 2];
    free(temp);
    return median;
}

// Calculate global median using histogram (0-255)
static float calculate_global_median(const uint8_t *gray, int width, int height) {
    unsigned long hist[256] = {0};
    unsigned long total = (unsigned long)width * (unsigned long)height;

    // Build histogram
    for (int i = 0; i < width * height; i++) {
        hist[gray[i]]++;
    }

    // Find median value
    unsigned long mid = total / 2;
    unsigned long cum = 0;
    for (int v = 0; v < 256; v++) {
        cum += hist[v];
        if (cum >= mid) {
            return (float)v;
        }
    }
    return 0.0f;
}

// Calculate standard deviation
static float calculate_std(float *arr, int size, float mean) {
    float sum = 0.0f;
    for (int i = 0; i < size; i++) {
        float d = arr[i] - mean;
        sum += d * d;
    }
    return sqrtf(sum / (float)size);
}

// Main function: analyze image and find low-contrast regions
bool *find_low_contrast_regions(uint8_t *image,
                                int width,
                                int height,
                                int channels) {
    // Convert to grayscale
    uint8_t *gray = (uint8_t *)malloc((size_t)width * (size_t)height);
    if (!gray) {
        return NULL;
    }
    
    for (int i = 0; i < width * height; i++) {
        if (channels == 3) {
            gray[i] = (uint8_t)((image[i * 3] + image[i * 3 + 1] + image[i * 3 + 2]) / 3);
        } else {
            gray[i] = image[i];
        }
    }

    // Calculate global median
    float global_median = calculate_global_median(gray, width, height);
    printf("Global median: %.2f\n", global_median);

    // Create mask (all false initially)
    bool *mask = (bool *)calloc((size_t)width * (size_t)height, sizeof(bool));
    if (!mask) {
        free(gray);
        return NULL;
    }

    // Analyze image in 8x8 blocks
    int blocks_marked = 0;
    for (int y = 0; y < height - BLOCK_SIZE; y += BLOCK_SIZE) {
        for (int x = 0; x < width - BLOCK_SIZE; x += BLOCK_SIZE) {
            // Extract block
            float block[BLOCK_SIZE * BLOCK_SIZE];
            int idx = 0;

            for (int by = 0; by < BLOCK_SIZE; by++) {
                for (int bx = 0; bx < BLOCK_SIZE; bx++) {
                    int py = y + by;
                    int px = x + bx;
                    block[idx++] = (float)gray[py * width + px];
                }
            }

            // Calculate block statistics
            float sum = 0.0f;
            for (int i = 0; i < BLOCK_SIZE * BLOCK_SIZE; i++) {
                sum += block[i];
            }
            float mean = sum / (float)(BLOCK_SIZE * BLOCK_SIZE);

            float local_median = calculate_small_median(block, BLOCK_SIZE * BLOCK_SIZE);
            float local_std = calculate_std(block, BLOCK_SIZE * BLOCK_SIZE, mean);

            // Check if this is a low-contrast region
            // Criteria: median close to global median AND low standard deviation
            if (fabsf(local_median - global_median) < 50.0f &&
                local_std < 20.0f && local_std > 5.0f) {
                // Mark all pixels in this block
                for (int by = 0; by < BLOCK_SIZE; by++) {
                    for (int bx = 0; bx < BLOCK_SIZE; bx++) {
                        int py = y + by;
                        int px = x + bx;
                        mask[py * width + px] = true;
                    }
                }
                blocks_marked++;
            }
        }
    }

    printf("Marked %d low-contrast blocks\n", blocks_marked);
    
    // Count total marked pixels
    int marked_pixels = 0;
    for (int i = 0; i < width * height; i++) {
        if (mask[i]) marked_pixels++;
    }
    printf("Total marked pixels: %d (%.2f%% of image)\n", 
           marked_pixels, (100.0f * marked_pixels) / (width * height));

    free(gray);
    return mask;
}