#ifndef EMBEDDING_H
#define EMBEDDING_H

#include <stdint.h>
#include <stddef.h>

// Embed encrypted message into image using LSB steganography
// Stage 1: Embeds into ALL pixels
void embed_message(uint8_t *image,
                   int width,
                   int height,
                   int channels,
                   const uint8_t *encrypted,
                   size_t enc_len);

// Extract encrypted message from image
// Extracts from ALL pixels 
// Returns length of extracted data, allocates *encrypted_out
size_t extract_message(uint8_t *image,
                       int width,
                       int height,
                       int channels,
                       uint8_t **encrypted_out);

#endif