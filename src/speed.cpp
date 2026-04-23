#include <chrono>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <vector>

#include "ublock_gong25.h"

using namespace ublock::gong25;

namespace {

constexpr std::size_t DATA_BYTES = 16384;

constexpr auto kBenchMinDuration = std::chrono::milliseconds(300);

static const std::uint8_t kKey128128[UBLOCK128128_USER_KEY_LEN] = {
    0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF,
    0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10,
};
static const std::uint8_t kKey256[UBLOCK128256_USER_KEY_LEN] = {
    0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF, 0xFE, 0xDC, 0xBA,
    0x98, 0x76, 0x54, 0x32, 0x10, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05,
    0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
};

static void fill_pattern(std::uint8_t *buf, std::size_t len) noexcept
{
    for (std::size_t i = 0; i < len; ++i)
    {
        buf[i] = static_cast<std::uint8_t>(i & 0xff);
    }
}

/** Binary megabits per second: 1 Mbps = 2^10 Kibit/s = 2^20 bit/s. */
static double megabits_per_sec(std::size_t bytes_per_iter,
                               std::size_t iters,
                               double      seconds)
{
    if (seconds <= 0.0)
    {
        return 0.0;
    }
    constexpr double kBinaryMbpsBits = 1024.0 * 1024.0; // 2^20 bit/s per Mbps
    const double     total_bits =
        static_cast<double>(bytes_per_iter) * static_cast<double>(iters) * 8.0;
    return (total_bits / seconds) / kBinaryMbpsBits;
}

} // namespace

int main()
{
    std::vector<std::uint8_t> pt(DATA_BYTES);
    std::vector<std::uint8_t> ct(DATA_BYTES);
    std::vector<std::uint8_t> out(DATA_BYTES);
    fill_pattern(pt.data(), DATA_BYTES);

    volatile std::uint8_t sink = 0;

    // ---------- uBlock-128/128 ----------
    {
        uBlock128128RoundKey rk;
        ublock128128_enc_key_init(&rk, kKey128128);
        ublock128128_enc_blocks(&rk, ct.data(), pt.data(),
                                DATA_BYTES / UBLOCK128128_BLOCK_SIZE);

        const auto  t0 = std::chrono::steady_clock::now();
        std::size_t n  = 0;
        while (std::chrono::steady_clock::now() - t0 < kBenchMinDuration)
        {
            ublock128128_enc_key_init(&rk, kKey128128);
            ublock128128_enc_blocks(&rk, out.data(), pt.data(),
                                    DATA_BYTES / UBLOCK128128_BLOCK_SIZE);
            ++n;
        }
        const auto   t1  = std::chrono::steady_clock::now();
        const double sec = std::chrono::duration<double>(t1 - t0).count();
        sink ^= out[0];
        std::cout << "uBlock-128/128  encrypt (key schedule + enc, "
                  << DATA_BYTES
                  << " B): " << megabits_per_sec(DATA_BYTES, n, sec)
                  << " Mbps\n";

        const auto t2 = std::chrono::steady_clock::now();
        n             = 0;
        while (std::chrono::steady_clock::now() - t2 < kBenchMinDuration)
        {
            ublock128128_dec_key_init(&rk, kKey128128);
            ublock128128_dec_blocks(&rk, out.data(), ct.data(),
                                    DATA_BYTES / UBLOCK128128_BLOCK_SIZE);
            ++n;
        }
        const auto   t3   = std::chrono::steady_clock::now();
        const double sec2 = std::chrono::duration<double>(t3 - t2).count();
        sink ^= out[0];
        std::cout << "uBlock-128/128  decrypt (key schedule + dec, "
                  << DATA_BYTES
                  << " B): " << megabits_per_sec(DATA_BYTES, n, sec2)
                  << " Mbps\n";
    }

    // ---------- uBlock-128/256 ----------
    {
        uBlock128256RoundKey rk;
        ublock128256_enc_key_init(&rk, kKey256);
        ublock128256_enc_blocks(&rk, ct.data(), pt.data(),
                                DATA_BYTES / UBLOCK128256_BLOCK_SIZE);

        const auto  t0 = std::chrono::steady_clock::now();
        std::size_t n  = 0;
        while (std::chrono::steady_clock::now() - t0 < kBenchMinDuration)
        {
            ublock128256_enc_key_init(&rk, kKey256);
            ublock128256_enc_blocks(&rk, out.data(), pt.data(),
                                    DATA_BYTES / UBLOCK128256_BLOCK_SIZE);
            ++n;
        }
        const auto   t1  = std::chrono::steady_clock::now();
        const double sec = std::chrono::duration<double>(t1 - t0).count();
        sink ^= out[0];
        std::cout << "uBlock-128/256  encrypt (key schedule + enc, "
                  << DATA_BYTES
                  << " B): " << megabits_per_sec(DATA_BYTES, n, sec)
                  << " Mbps\n";

        const auto t2 = std::chrono::steady_clock::now();
        n             = 0;
        while (std::chrono::steady_clock::now() - t2 < kBenchMinDuration)
        {
            ublock128256_dec_key_init(&rk, kKey256);
            ublock128256_dec_blocks(&rk, out.data(), ct.data(),
                                    DATA_BYTES / UBLOCK128256_BLOCK_SIZE);
            ++n;
        }
        const auto   t3   = std::chrono::steady_clock::now();
        const double sec2 = std::chrono::duration<double>(t3 - t2).count();
        sink ^= out[0];
        std::cout << "uBlock-128/256  decrypt (key schedule + dec, "
                  << DATA_BYTES
                  << " B): " << megabits_per_sec(DATA_BYTES, n, sec2)
                  << " Mbps\n";
    }

    // ---------- uBlock-256/256 ----------
    {
        uBlock256256RoundKey rk;
        ublock256256_enc_key_init(&rk, kKey256);
        ublock256256_enc_blocks(&rk, ct.data(), pt.data(),
                                DATA_BYTES / UBLOCK256256_BLOCK_SIZE);

        const auto  t0 = std::chrono::steady_clock::now();
        std::size_t n  = 0;
        while (std::chrono::steady_clock::now() - t0 < kBenchMinDuration)
        {
            ublock256256_enc_key_init(&rk, kKey256);
            ublock256256_enc_blocks(&rk, out.data(), pt.data(),
                                    DATA_BYTES / UBLOCK256256_BLOCK_SIZE);
            ++n;
        }
        const auto   t1  = std::chrono::steady_clock::now();
        const double sec = std::chrono::duration<double>(t1 - t0).count();
        sink ^= out[0];
        std::cout << "uBlock-256/256  encrypt (key schedule + enc, "
                  << DATA_BYTES
                  << " B): " << megabits_per_sec(DATA_BYTES, n, sec)
                  << " Mbps\n";

        const auto t2 = std::chrono::steady_clock::now();
        n             = 0;
        while (std::chrono::steady_clock::now() - t2 < kBenchMinDuration)
        {
            ublock256256_dec_key_init(&rk, kKey256);
            ublock256256_dec_blocks(&rk, out.data(), ct.data(),
                                    DATA_BYTES / UBLOCK256256_BLOCK_SIZE);
            ++n;
        }
        const auto   t3   = std::chrono::steady_clock::now();
        const double sec2 = std::chrono::duration<double>(t3 - t2).count();
        sink ^= out[0];
        std::cout << "uBlock-256/256  decrypt (key schedule + dec, "
                  << DATA_BYTES
                  << " B): " << megabits_per_sec(DATA_BYTES, n, sec2)
                  << " Mbps\n";
    }

    (void)sink;
    return 0;
}
