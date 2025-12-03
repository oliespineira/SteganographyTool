#ifndef IMAGE_ANALYSIS_H
#define IMAGE_ANALYSIS_H

#include <stdint.h>
#include <stdbool.h>

/*Analyses the  image and returns a boolean mask indicating low contrast regions
 Returns a dynamically allocated mask array (width * height)
 Caller must free() the returned mask*/
bool *find_low_contrast_regions(uint8_t *image,
                                int width,
                                int height,
                                int channels);

#endif // 