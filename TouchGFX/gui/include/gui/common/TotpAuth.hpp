#ifndef TOTPAUTH_HPP
#define TOTPAUTH_HPP

#include <stdint.h>
#include <stddef.h>
#include <string.h>

class TotpAuth
{
public:
    // Verifies a 6-digit TOTP code against a Base32 secret (default +/- 30s drift window)
    static inline bool verifyBase32(const char* base32Secret,
                                    uint64_t unixTimeUtc,
                                    uint32_t userCode,
                                    uint32_t timeStepSec = 30,
                                    int windowSteps = 1)
    {
        uint8_t rawKey[32];
        size_t keyLen = decodeBase32(base32Secret, rawKey, sizeof(rawKey));
        if (keyLen == 0) return false;
        return verifyCode(rawKey, keyLen, unixTimeUtc, userCode, timeStepSec, windowSteps);
    }

    static inline bool verifyCode(const uint8_t* secret, size_t secretLen,
                                  uint64_t unixTimeUtc, uint32_t userCode,
                                  uint32_t timeStepSec = 30, int windowSteps = 1)
    {
        if (!secret || secretLen == 0 || timeStepSec == 0 || userCode > 999999UL)
            return false;

        uint64_t baseCounter = unixTimeUtc / timeStepSec;
        for (int delta = -windowSteps; delta <= windowSteps; ++delta)
        {
            if (delta < 0 && baseCounter < static_cast<uint64_t>(-delta))
                continue;
            uint64_t testCounter = static_cast<uint64_t>(static_cast<int64_t>(baseCounter) + delta);
            if (generateCode(secret, secretLen, testCounter) == userCode)
                return true;
        }
        return false;
    }

    static inline uint32_t generateCode(const uint8_t* secret, size_t secretLen,
                                        uint64_t timeCounter)
    {
        uint8_t msg[8];
        for (int i = 7; i >= 0; --i)
        {
            msg[i] = static_cast<uint8_t>(timeCounter & 0xFFU);
            timeCounter >>= 8;
        }

        uint8_t hash[20];
        hmacSha1(secret, secretLen, msg, 8, hash);

        uint8_t offset = hash[19] & 0x0FU;
        uint32_t binCode = ((static_cast<uint32_t>(hash[offset]     & 0x7FU) << 24) |
                            (static_cast<uint32_t>(hash[offset + 1] & 0xFFU) << 16) |
                            (static_cast<uint32_t>(hash[offset + 2] & 0xFFU) << 8)  |
                            (static_cast<uint32_t>(hash[offset + 3] & 0xFFU)));
        return binCode % 1000000UL;
    }

    static inline size_t decodeBase32(const char* base32, uint8_t* outBuf, size_t outMaxLen)
    {
        uint32_t buffer = 0;
        int bitsLeft = 0;
        size_t outLen = 0;

        for (size_t i = 0; base32[i] != '\0'; ++i)
        {
            char ch = base32[i];
            if (ch == ' ' || ch == '-' || ch == '=') continue;
            int val = -1;
            if (ch >= 'A' && ch <= 'Z')      val = ch - 'A';
            else if (ch >= 'a' && ch <= 'z') val = ch - 'a';
            else if (ch >= '2' && ch <= '7') val = 26 + (ch - '2');
            else return 0;

            buffer = (buffer << 5) | static_cast<uint32_t>(val);
            bitsLeft += 5;
            if (bitsLeft >= 8)
            {
                if (outLen >= outMaxLen) return 0;
                bitsLeft -= 8;
                outBuf[outLen++] = static_cast<uint8_t>((buffer >> bitsLeft) & 0xFFU);
            }
        }
        return outLen;
    }

private:
    static inline uint32_t rol32(uint32_t v, uint32_t bits)
    {
        return (v << bits) | (v >> (32U - bits));
    }

    static inline void sha1Transform(uint32_t state[5], const uint8_t block[64])
    {
        uint32_t w[80];
        for (int i = 0; i < 16; ++i)
        {
            w[i] = (static_cast<uint32_t>(block[i * 4 + 0]) << 24) |
                   (static_cast<uint32_t>(block[i * 4 + 1]) << 16) |
                   (static_cast<uint32_t>(block[i * 4 + 2]) << 8)  |
                   (static_cast<uint32_t>(block[i * 4 + 3]));
        }
        for (int i = 16; i < 80; ++i)
        {
            w[i] = rol32(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        }

        uint32_t a = state[0], b = state[1], c = state[2], d = state[3], e = state[4];
        for (int i = 0; i < 80; ++i)
        {
            uint32_t f, k;
            if (i < 20)      { f = (b & c) | ((~b) & d);        k = 0x5A827999UL; }
            else if (i < 40) { f = b ^ c ^ d;                   k = 0x6ED9EBA1UL; }
            else if (i < 60) { f = (b & c) | (b & d) | (c & d); k = 0x8F1BBCDCUL; }
            else             { f = b ^ c ^ d;                   k = 0xCA62C1D6UL; }

            uint32_t temp = rol32(a, 5) + f + e + k + w[i];
            e = d; d = c; c = rol32(b, 30); b = a; a = temp;
        }

        state[0] += a; state[1] += b; state[2] += c; state[3] += d; state[4] += e;
    }

    static inline void sha1(const uint8_t* data, size_t len, uint8_t digest[20])
    {
        uint32_t state[5] = { 0x67452301UL, 0xEFCDAB89UL, 0x98BADCFEUL, 0x10325476UL, 0xC3D2E1F0UL };
        size_t offset = 0;
        while (len - offset >= 64)
        {
            sha1Transform(state, data + offset);
            offset += 64;
        }

        uint8_t pad[128];
        memset(pad, 0, sizeof(pad));
        size_t rem = len - offset;
        if (rem > 0) memcpy(pad, data + offset, rem);
        pad[rem] = 0x80;

        size_t padLen = (rem < 56) ? 64 : 128;
        uint64_t bitLen = static_cast<uint64_t>(len) * 8ULL;
        for (int i = 0; i < 8; ++i)
        {
            pad[padLen - 1 - i] = static_cast<uint8_t>((bitLen >> (i * 8)) & 0xFFU);
        }

        sha1Transform(state, pad);
        if (padLen == 128) sha1Transform(state, pad + 64);

        for (int i = 0; i < 5; ++i)
        {
            digest[i * 4 + 0] = static_cast<uint8_t>((state[i] >> 24) & 0xFFU);
            digest[i * 4 + 1] = static_cast<uint8_t>((state[i] >> 16) & 0xFFU);
            digest[i * 4 + 2] = static_cast<uint8_t>((state[i] >> 8)  & 0xFFU);
            digest[i * 4 + 3] = static_cast<uint8_t>((state[i])       & 0xFFU);
        }
    }

    static inline void hmacSha1(const uint8_t* key, size_t keyLen,
                                const uint8_t* msg, size_t msgLen, uint8_t digest[20])
    {
        uint8_t kBlock[64];
        memset(kBlock, 0, sizeof(kBlock));
        if (keyLen > 64) sha1(key, keyLen, kBlock);
        else             memcpy(kBlock, key, keyLen);

        uint8_t innerBuf[64 + 64];
        uint8_t outerBuf[64 + 20];
        for (int i = 0; i < 64; ++i)
        {
            innerBuf[i] = kBlock[i] ^ 0x36U;
            outerBuf[i] = kBlock[i] ^ 0x5CU;
        }
        memcpy(innerBuf + 64, msg, msgLen);
        sha1(innerBuf, 64 + msgLen, outerBuf + 64);
        sha1(outerBuf, 64 + 20, digest);
    }
};

#endif // TOTPAUTH_HPP