#include "encryption.h"

#include <string.h>
#include <stdlib.h>

/*The following method takes a string and a key and encrypts it.
 * It uses a buffer
 * XORs each byte of the message with a repeating key
 * Returns the number of encrypted bytes (the same as message length)
 * Writes the encrypted buffer into *encrypted_out
 */

size_t encrypt_message(const char *message,
                       const char *key,
                       uint8_t **encrypted_out) {
    // Message length (including no null terminator)
    size_t msg_len = strlen(message);
    size_t key_len = strlen(key);
    
    // If there's no key: use fallback key
    if (key_len == 0) {
        key = "default-key";
        key_len = strlen(key);
    }
    
    // Allocating the output buffer
    *encrypted_out = (uint8_t *)malloc(msg_len);
    if (!*encrypted_out) {
        return 0; // allocation failed
    }

    /*XOR each message byte with one byte from the key.
     * Key cycles: key[i % key_len]
     */
    for (size_t i = 0; i < msg_len; i++) {
        uint8_t k = (uint8_t)key[i % key_len]; // Repeating key byte
        (*encrypted_out)[i] = ((const uint8_t *)message)[i] ^ k; // XOR with plaintext
    }

    return msg_len;
}

/*Now this method takes encrypted bytes, takes the length and key, allocates a plaintext buffer
 * then it XORs the encrypted bytes with the same repeating key and returns a string ending in null
 * Same as encryption but in reverse
 */
char *decrypt_message(const uint8_t *encrypted,
                      size_t enc_len,
                      const char *key) {
    size_t key_len = strlen(key);

    if (key_len == 0) {
        key = "default-key";
        key_len = strlen(key);
    }

    // Output buffer
    char *plaintext = (char *)malloc(enc_len + 1); // Adding one to terminate in null
    if (!plaintext) {
        return NULL; // allocation failed
    }
    
    /*
     * XOR reverses XOR:
     * plaintext = encrypted[i] XOR key[i % key_len]
     */
    for (size_t i = 0; i < enc_len; i++) {
        uint8_t k = (uint8_t)key[i % key_len];
        plaintext[i] = (char)(encrypted[i] ^ k);
    }
    plaintext[enc_len] = '\0';

    return plaintext;
}