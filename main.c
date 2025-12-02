//external libraries taken from the internet

#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image.h"
#include "stb_image_write.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "encryption.h"
#include "image_analysis.h"
#include "embedding.h"

int main(void) {

    printf("║LSB STEGANOGRAPHY:\n");


    // Hardcoded test values
    const char *input_image = "input.png";
    const char *output_image = "output_stage2.png";
    const char *message = "This is a secret message hidden only in low-contrast regions!";
    const char *key = "mysecretkey123";

    printf("ENCODING:\n");
    printf("Input image: %s\n", input_image);
    printf("Message: \"%s\"\n", message);
    printf("Key: %s\n\n", key);

    // Load image
    int width, height, channels;
    uint8_t *image = stbi_load(input_image, &width, &height, &channels, 3);
    if (!image) {
        printf("Failed to load image: %s\n", input_image);
        printf("   Make sure the file exists and is a valid PNG/JPG\n");
        return 1;
    }
    channels = 3;

    printf("✓ Loaded image: %dx%d with %d channels\n", width, height, channels);

    // Encrypt message
    uint8_t *encrypted = NULL;
    size_t enc_len = encrypt_message(message, key, &encrypted);
    if (enc_len == 0 || !encrypted) {
        printf("Encryption failed\n");
        stbi_image_free(image);
        return 1;
    }
    printf("✓ Encrypted message (%zu bytes)\n\n", enc_len);

    // Find low-contrast regions
    printf("Analyzing image for low-contrast regions...\n");
    bool *mask = find_low_contrast_regions(image, width, height, channels);
    if (!mask) {
        printf("Image analysis failed\n");
        free(encrypted);
        stbi_image_free(image);
        return 1;
    }
    printf("✓ Image analysis complete\n\n");

    // Count available bits in masked regions
    int mask_pixels = 0;
    for (int i = 0; i < width * height; i++) {
        if (mask[i]) mask_pixels++;
    }

    size_t total_size = 4 + enc_len;
    int bits_needed = (int)(total_size * 8);
    int bits_available = mask_pixels * 3; // 3 channels

    printf("Embedding capacity check:\n");
    printf("  Available: %d bits (in %d pixels)\n", bits_available, mask_pixels);
    printf("  Needed:    %d bits\n", bits_needed);

    if (bits_available < bits_needed) {
        printf("Not enough low-contrast regions! Need larger image or shorter message\n");
        free(encrypted);
        free(mask);
        stbi_image_free(image);
        return 1;
    }
    printf("Sufficient capacity (%.1f%% used)\n\n", 
           (100.0f * bits_needed) / bits_available);

    // Embed message
    embed_message(image, width, height, channels, encrypted, enc_len, mask);

    // Save encoded image
    if (!stbi_write_png(output_image, width, height, channels,
                        image, width * channels)) {
        printf("Failed to write output image\n");
        free(encrypted);
        free(mask);
        stbi_image_free(image);
        return 1;
    }

    printf("✓ Saved encoded image: %s\n\n", output_image);
    free(encrypted);
    free(mask);
    stbi_image_free(image);


    // DECODING


    printf("DECODING:\n");
    printf("Input image: %s\n", output_image);
    printf("Key: %s\n\n", key);

    // Load stego image
    image = stbi_load(output_image, &width, &height, &channels, 3);
    if (!image) {
        printf("Failed to load encoded image: %s\n", output_image);
        return 1;
    }
    channels = 3;

    printf("✓ Loaded encoded image: %dx%d\n", width, height);

    // Recompute mask from stego image
    // (LSB changes don't significantly affect low-contrast detection)
    printf("Recomputing low-contrast mask...\n");
    mask = find_low_contrast_regions(image, width, height, channels);
    if (!mask) {
        printf("Failed to recompute mask\n");
        stbi_image_free(image);
        return 1;
    }
    printf("Mask recomputed\n\n");

    // Extract message
    uint8_t *extracted_encrypted = NULL;
    size_t extracted_len = extract_message(image, width, height, channels,
                                           mask, &extracted_encrypted);

    if (extracted_len == 0) {
        printf(" Failed to extract message\n");
        free(mask);
        stbi_image_free(image);
        return 1;
    }

    // Decrypt message
    char *decrypted = decrypt_message(extracted_encrypted, extracted_len, key);
    if (!decrypted) {
        printf("Decryption failed\n");
        free(extracted_encrypted);
        free(mask);
        stbi_image_free(image);
        return 1;
    }

    printf("\nDECODED MESSAGE:\n");
    printf("   \"%s\"\n\n", decrypted);

    // Verify message matches
    if (strcmp(decrypted, message) == 0) {
        printf(" Messages match \n");
    } else {
        printf("WARNING: Decoded message differs from original\n");
    }

    // Cleanup
    free(extracted_encrypted);
    free(decrypted);
    free(mask);
    stbi_image_free(image);

    printf("\n✓ Stage 2 complete.\n");
    printf("Next step: Stage 3 will add multithreading and interactive UI\n");
    return 0;
}