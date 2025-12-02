#ifndef ENCRYPTION_H
#define ENCRYPTION_H

#include <stdint.h>
#include <stddef.h>

// Encrypt a message using XOR cipher
// Returns length of encrypted data, allocates *encrypted_out
size_t encrypt_message(const char *message,
                       const char *key,
                       uint8_t **encrypted_out);

// Decrypt a message using XOR cipher
// Returns allocated plaintext string (null-terminated)
char *decrypt_message(const uint8_t *encrypted,
                      size_t enc_len,
                      const char *key);

#endif // ENCRYPTION_H