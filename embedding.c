#include "embedding.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/*This code basically hides an encrypted message in the least significant bits of an image. It takes an image buffer that is treated as raw pixels, then takes an encrypted message, prepares the payload and embeds the paylad bit-by-bit into the LSB of every image and byte sequentially.*/
void embed_message(uint8_t *image, //this is the image buffer 
                   //these represent image dimensions
                   int width, 
                   int height,
                   int channels,
                   const uint8_t *encrypted, //this is the message we will embed
                   size_t enc_len) { //the length of the message in bytes
    // Prepare data: length (4 bytes big-endian) + encrypted message
    size_t total_size = 4 + enc_len;
    uint8_t *full_data = (uint8_t *)malloc(total_size);
    if (!full_data) {
        printf("Memory allocation failed in embed_message\n");
        return;
    }

    // Store length as 4-byte big-endian header
    full_data[0] = (uint8_t)((enc_len >> 24) & 0xFF);
    full_data[1] = (uint8_t)((enc_len >> 16) & 0xFF);
    full_data[2] = (uint8_t)((enc_len >> 8) & 0xFF);
    full_data[3] = (uint8_t)(enc_len & 0xFF);
    memcpy(full_data + 4, encrypted, enc_len);

    //here we convert the payload into a bitstream
    int total_bits = (int)(total_size * 8);
    int bit_index = 0;

    printf("Embedding %d bits into image...\n", total_bits);

    //1. Embed bits into ALL pixels
    for (int y = 0; y < height && bit_index < total_bits; y++) {
        for (int x = 0; x < width && bit_index < total_bits; x++) {
            int pixel_idx = y * width + x;

            //this is done for each channel (RGBA)
            for (int c = 0; c < channels && bit_index < total_bits; c++) {
                int img_idx = pixel_idx * channels + c;

                // Get the bit to embed. this is done by extracting it from the payload byte
                int byte_idx = bit_index / 8;
                int bit_pos = 7 - (bit_index % 8);
                int bit = (full_data[byte_idx] >> bit_pos) & 1;

                // Clear LSB and set to our bit
                image[img_idx] = (uint8_t)((image[img_idx] & 0xFE) | bit);

                bit_index++;
            }
        }
    }

    printf("Embedded %d bits\n", bit_index);
    free(full_data);  //dynamic memory allocation freeing space.
}
//this function reverses the embedding process
size_t extract_message(uint8_t *image,
                       int width,
                       int height,
                       int channels,
                       uint8_t **encrypted_out) {
    // 1: Read 4-byte length header. We want to do exactly what we did before.
    uint8_t header[4];
    int header_bits = 0;
    int bits_in_byte = 0;
    int byte_idx = 0;
    uint8_t current_byte = 0;

    //  Read from pixels as before
    for (int y = 0; y < height && header_bits < 32; y++) {
        for (int x = 0; x < width && header_bits < 32; x++) {
            int pixel_idx = y * width + x;

            for (int c = 0; c < channels && header_bits < 32; c++) {
                int img_idx = pixel_idx * channels + c; 
                int bit = image[img_idx] & 1;

                current_byte = (uint8_t)((current_byte << 1) | bit);//shift current_byte left and append bit
                bits_in_byte++;
                header_bits++;

                if (bits_in_byte == 8) {// when 8 is reached reconstruct the header byte
                    header[byte_idx++] = current_byte;
                    current_byte = 0;
                    bits_in_byte = 0;
                }
            }
        }
    }

    // Decode the message.
    size_t msg_len = ((size_t)header[0] << 24) |
                     ((size_t)header[1] << 16) |
                     ((size_t)header[2] << 8) |
                     (size_t)header[3];

    printf("Extracting %zu encrypted bytes...\n", msg_len);

    *encrypted_out = (uint8_t *)malloc(msg_len);
    if (!*encrypted_out) {
        printf(" Memory allocation failed in extract_message\n");
        return 0;
    }

    // reset counters
    size_t bits_needed = msg_len * 8;
    size_t bits_collected = 0;
    size_t bits_seen = 0; // including header bits

    bits_in_byte = 0;
    byte_idx = 0;
    current_byte = 0;

    // iterate(again)
    for (int y = 0; y < height && bits_collected < bits_needed; y++) {
        for (int x = 0; x < width && bits_collected < bits_needed; x++) {
            int pixel_idx = y * width + x;

            for (int c = 0; c < channels && bits_collected < bits_needed; c++) {
                int img_idx = pixel_idx * channels + c;
                int bit = image[img_idx] & 1;

                // Skip header bits
                if (bits_seen < 32) {
                    bits_seen++;
                    continue;
                }

                current_byte = (uint8_t)((current_byte << 1) | bit); //here we colelct payload bits.
                bits_in_byte++;
                bits_collected++;
                bits_seen++;

                if (bits_in_byte == 8) {                               //store each full byte
                    (*encrypted_out)[byte_idx++] = current_byte;
                    current_byte = 0;
                    bits_in_byte = 0;
                }
            }
        }
    }

    printf("Extracted %zu encrypted bytes\n", msg_len);
    return msg_len;
}