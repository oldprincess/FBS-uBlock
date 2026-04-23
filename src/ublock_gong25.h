#ifndef UBLOCK_GONG25_H
#define UBLOCK_GONG25_H

#include <cstddef>
#include <cstdint>

namespace ublock {
namespace gong25 {

constexpr const char* UBLOCK_ALGO_NAME = "gong25";

constexpr std::size_t UBLOCK128128_BLOCK_SIZE   = 16;
constexpr std::size_t UBLOCK128128_USER_KEY_LEN = 16;
constexpr std::size_t UBLOCK128128_PARALLEL_NUM = 16;

constexpr std::size_t UBLOCK128256_BLOCK_SIZE   = 16;
constexpr std::size_t UBLOCK128256_USER_KEY_LEN = 32;
constexpr std::size_t UBLOCK128256_PARALLEL_NUM = 16;

constexpr std::size_t UBLOCK256256_BLOCK_SIZE   = 32;
constexpr std::size_t UBLOCK256256_USER_KEY_LEN = 32;
constexpr std::size_t UBLOCK256256_PARALLEL_NUM = 8;

typedef struct uBlock128128RoundKey
{
    std::uint8_t round_key[17][16];
    std::uint8_t bs_round_key[17][8][32];
} uBlock128128RoundKey;

typedef struct uBlock128256RoundKey
{
    std::uint8_t round_key[25][16];
    std::uint8_t bs_round_key[25][8][32];
} uBlock128256RoundKey;

typedef struct uBlock256256RoundKey
{
    std::uint8_t round_key[25][32];
    std::uint8_t bs_round_key[25][8][32];
} uBlock256256RoundKey;

// ****************************************
// ********** uBlock 128/128 **************
// ****************************************

/**
 * @brief           uBlock128/128 key schedule (encryption)
 * @param round_key uBlock128/128 round key
 * @param user_key  16-byte secret key
 */
void ublock128128_enc_key_init(uBlock128128RoundKey* round_key,
                               const std::uint8_t    user_key[16]) noexcept;

/**
 * @brief           uBlock128/128 key schedule (decryption)
 * @param round_key uBlock128/128 round key
 * @param user_key  16-byte secret key
 */
void ublock128128_dec_key_init(uBlock128128RoundKey* round_key,
                               const std::uint8_t    user_key[16]) noexcept;

/**
 * @brief               uBlock128/128 block encryption
 * @param round_key     uBlock128/128 round key
 * @param ciphertext    16-byte output block
 * @param plaintext     16-byte input block
 */
void ublock128128_enc_block(const uBlock128128RoundKey* round_key,
                            std::uint8_t                ciphertext[16],
                            const std::uint8_t          plaintext[16]) noexcept;

/**
 * @brief               uBlock128/128 block decryption
 * @param round_key     uBlock128/128 round key
 * @param plaintext     16-byte output block
 * @param ciphertext    16-byte input block
 */
void ublock128128_dec_block(const uBlock128128RoundKey* round_key,
                            std::uint8_t                plaintext[16],
                            const std::uint8_t ciphertext[16]) noexcept;

/**
 * @brief               uBlock128/128 block encryption, crypt in ECB mode
 * @param round_key     uBlock128/128 round key
 * @param ciphertext    output blocks, length of 16 x block_num bytes
 * @param plaintext     input blocks, length of 16 x block_num bytes
 * @param block_num     block num
 */
void ublock128128_enc_blocks(const uBlock128128RoundKey* round_key,
                             std::uint8_t*               ciphertext,
                             const std::uint8_t*         plaintext,
                             std::size_t                 block_num) noexcept;

/**
 * @brief               uBlock128/128 block decryption, crypt in ECB mode
 * @param round_key     uBlock128/128 round key
 * @param plaintext     output blocks, length of 16 x block_num bytes
 * @param ciphertext    input blocks, length of 16 x block_num bytes
 * @param block_num     block num
 */
void ublock128128_dec_blocks(const uBlock128128RoundKey* round_key,
                             std::uint8_t*               plaintext,
                             const std::uint8_t*         ciphertext,
                             std::size_t                 block_num) noexcept;

// ****************************************
// ********** uBlock 128/256 **************
// ****************************************

/**
 * @brief           uBlock128/256 key schedule (encryption)
 * @param round_key uBlock128/256 round key
 * @param user_key  32-byte secret key
 */
void ublock128256_enc_key_init(uBlock128256RoundKey* round_key,
                               const std::uint8_t    user_key[32]) noexcept;

/**
 * @brief           uBlock128/256 key schedule (decryption)
 * @param round_key uBlock128/256 round key
 * @param user_key  32-byte secret key
 */
void ublock128256_dec_key_init(uBlock128256RoundKey* round_key,
                               const std::uint8_t    user_key[32]) noexcept;

/**
 * @brief               uBlock128/256 block encryption
 * @param round_key     uBlock128/256 round key
 * @param ciphertext    16-byte output block
 * @param plaintext     16-byte input block
 */
void ublock128256_enc_block(const uBlock128256RoundKey* round_key,
                            std::uint8_t                ciphertext[16],
                            const std::uint8_t          plaintext[16]) noexcept;

/**
 * @brief               uBlock128/256 block decryption
 * @param round_key     uBlock128/256 round key
 * @param plaintext     16-byte output block
 * @param ciphertext    16-byte input block
 */
void ublock128256_dec_block(const uBlock128256RoundKey* round_key,
                            std::uint8_t                plaintext[16],
                            const std::uint8_t ciphertext[16]) noexcept;

/**
 * @brief               uBlock128/256 block encryption, crypt in ECB mode
 * @param round_key     uBlock128/256 round key
 * @param ciphertext    output blocks, length of 16 x block_num bytes
 * @param plaintext     input blocks, length of 16 x block_num bytes
 * @param block_num     block num
 */
void ublock128256_enc_blocks(const uBlock128256RoundKey* round_key,
                             std::uint8_t*               ciphertext,
                             const std::uint8_t*         plaintext,
                             std::size_t                 block_num) noexcept;

/**
 * @brief               uBlock128/256 block decryption, crypt in ECB mode
 * @param round_key     uBlock128/256 round key
 * @param plaintext     output blocks, length of 16 x block_num bytes
 * @param ciphertext    input blocks, length of 16 x block_num bytes
 * @param block_num     block num
 */
void ublock128256_dec_blocks(const uBlock128256RoundKey* round_key,
                             std::uint8_t*               plaintext,
                             const std::uint8_t*         ciphertext,
                             std::size_t                 block_num) noexcept;

// ****************************************
// ********** uBlock 256/256 **************
// ****************************************

/**
 * @brief           uBlock256/256 key schedule (encryption)
 * @param round_key uBlock256/256 round key
 * @param user_key  32-byte secret key
 */
void ublock256256_enc_key_init(uBlock256256RoundKey* round_key,
                               const std::uint8_t    user_key[32]) noexcept;

/**
 * @brief           uBlock256/256 key schedule (decryption)
 * @param round_key uBlock256/256 round key
 * @param user_key  32-byte secret key
 */
void ublock256256_dec_key_init(uBlock256256RoundKey* round_key,
                               const std::uint8_t    user_key[32]) noexcept;

/**
 * @brief               uBlock256/256 block encryption
 * @param round_key     uBlock256/256 round key
 * @param ciphertext    32-byte output block
 * @param plaintext     32-byte input block
 */
void ublock256256_enc_block(const uBlock256256RoundKey* round_key,
                            std::uint8_t                ciphertext[32],
                            const std::uint8_t          plaintext[32]) noexcept;

/**
 * @brief               uBlock256/256 block decryption
 * @param round_key     uBlock256/256 round key
 * @param plaintext     32-byte output block
 * @param ciphertext    32-byte input block
 */
void ublock256256_dec_block(const uBlock256256RoundKey* round_key,
                            std::uint8_t                plaintext[32],
                            const std::uint8_t ciphertext[32]) noexcept;

/**
 * @brief               uBlock256/256 block encryption, crypt in ECB mode
 * @param round_key     uBlock256/256 round key
 * @param ciphertext    output blocks, length of 32 x block_num bytes
 * @param plaintext     input blocks, length of 32 x block_num bytes
 * @param block_num     block num
 */
void ublock256256_enc_blocks(const uBlock256256RoundKey* round_key,
                             std::uint8_t*               ciphertext,
                             const std::uint8_t*         plaintext,
                             std::size_t                 block_num) noexcept;

/**
 * @brief               uBlock256/256 block decryption, crypt in ECB mode
 * @param round_key     uBlock256/256 round key
 * @param plaintext     output blocks, length of 32 x block_num bytes
 * @param ciphertext    input blocks, length of 32 x block_num bytes
 * @param block_num     block num
 */
void ublock256256_dec_blocks(const uBlock256256RoundKey* round_key,
                             std::uint8_t*               plaintext,
                             const std::uint8_t*         ciphertext,
                             std::size_t                 block_num) noexcept;

}; // namespace gong25
}; // namespace ublock

#endif