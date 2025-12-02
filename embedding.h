#ifndef EMBEDDING_H
#define EMBEDDING_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

// Embed encrypted message into image using LSB steganography
// Only embeds into pixels marked by the mask
void embed_message(uint8_t *image,
                   int width,
                   int height,
                   int channels,
                   const uint8_t *encrypted,
                   size_t enc_len,
                   const bool *mask);

// Extract encrypted message from image
// Only extracts from pixels marked by the mask
// Returns length of extracted data, allocates *encrypted_out
size_t extract_message(uint8_t *image,
                       int width,
                       int height,
                       int channels,
                       const bool *mask,
                       uint8_t **encrypted_out);

#endif 