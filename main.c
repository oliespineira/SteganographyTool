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
#include "embedding.h"

int main(void) {
   
    printf("LSB STEGANOGRAPHY:\n");
   

    /* here we're using hardcoded input values for testing 
    input image = image into which message is embedded
    output image = stego image written to disk
    message = plaintext to hide
    key = XOR key for encryption/decryption
    */

    const char *input_image = "input.png";
    const char *output_image = "output.png";
    const char *message = "This is a secret message hidden in the image!";
    const char *key = "mysecretkey123";

    printf("Encoding\n");
    printf("Input image: %s\n", input_image);
    printf("Message: \"%s\"\n", message);
    printf("Key: %s\n\n", key);

    // Load image
    int width, height, channels;
    /*
        stbi_load:
        Loads image pixels as uint8_t array (row-major, tightly packed).
        The last argument (3) forces RGB output (3 channels).
    */
    uint8_t *image = stbi_load(input_image, &width, &height, &channels, 3);
    if (!image) {
        printf("Failed to load image: %s\n", input_image);
        printf("   Make sure the file exists and is a valid PNG/JPG\n");
        return 1;
    }
    channels = 3; // Force RGB and not different

    printf("The image was loaded: %dx%d with %d channels\n", width, height, channels);

    // Encrypt message
    uint8_t *encrypted = NULL;
    size_t enc_len = encrypt_message(message, key, &encrypted);
    if (enc_len == 0 || !encrypted) {
        printf("Encryption failed\n"); //here we handle error
        stbi_image_free(image);
        return 1;
    }
    printf("Encrypted message (%zu bytes)\n", enc_len);

    /* Check if we have enough space

    total_size = header (4 bytes) + encrypted message
    bits_needed = number of bits to embed into the LSB plane
    bits_available = #pixels * channels
    */
    size_t total_size = 4 + enc_len;
    int bits_needed = (int)(total_size * 8);
    int bits_available = width * height * channels;

    printf("Capacity: %d bits available, %d bits needed\n", 
           bits_available, bits_needed);

    if (bits_available < bits_needed) {
        printf("The image too small for the provided message. Need larger image\n");
        free(encrypted);
        stbi_image_free(image);
        return 1;
    }

    // Embed message (no mask in Stage 1)
    embed_message(image, width, height, channels, encrypted, enc_len);

    // Save encoded image
    if (!stbi_write_png(output_image, width, height, channels,
                        image, width * channels)) {
        printf("Failed to write output image\n");
        free(encrypted);
        stbi_image_free(image);
        return 1;
    }

    printf("Saved encoded image: %s\n\n", output_image);
    free(encrypted);
    stbi_image_free(image);


    // DECODING


    printf("DECODING:\n");
    printf("Input image: %s\n", output_image);
    printf("Key: %s\n\n", key);

    // Load generated stego image
    image = stbi_load(output_image, &width, &height, &channels, 3);
    if (!image) {
        printf("Failed to load encoded image: %s\n", output_image);
        return 1;
    }
    channels = 3;

    printf("Loaded encoded image: %dx%d\n", width, height);

    // Extract message 
    uint8_t *extracted_encrypted = NULL;
    size_t extracted_len = extract_message(image, width, height, channels,
                                           &extracted_encrypted);

    if (extracted_len == 0) {
        printf("Failed to extract message\n");
        stbi_image_free(image);
        return 1;
    }

    // Decrypt message
    char *decrypted = decrypt_message(extracted_encrypted, extracted_len, key);
    if (!decrypted) {
        printf("Decryption failed\n");
        free(extracted_encrypted);
        stbi_image_free(image);
        return 1;
    }

    printf("\nDECODED MESSAGE:\n");
    printf("   \"%s\"\n\n", decrypted);

    // Verify message matches
    if (strcmp(decrypted, message) == 0) {
        printf("Nice, the messages match\n");
    } else {
        printf("Recorcholis, Decoded message differs from original.\n");
    }

    // Cleanup
    free(extracted_encrypted);
    free(decrypted);
    stbi_image_free(image);

    printf("\n✓ Stage 1 complete.\n");
    return 0;
}