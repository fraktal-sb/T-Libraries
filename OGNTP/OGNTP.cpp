#include <OGNTP.h>
#include <string.h>

bool manchesterDecode(const uint8_t *input,
                      size_t inputLen,
                      uint8_t *output)
{
    if (inputLen % 2 != 0) {
        return false;
    }

    const size_t outputLen = inputLen / 2;
    memset(output, 0, outputLen);

    size_t inBit = 0;

    for (size_t i = 0; i < outputLen; i++) {
        for (int bit = 7; bit >= 0; bit--) {
            bool first =
                (input[inBit / 8] >> (7 - (inBit % 8))) & 1;
            inBit++;

            bool second =
                (input[inBit / 8] >> (7 - (inBit % 8))) & 1;
            inBit++;

            if (first == second) {
                return false;
            }

            bool value = !first;

            if (value) {
                output[i] |= (uint8_t)(1U << bit);
            }
        }
    }

    return true;
}
