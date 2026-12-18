#include <memory>
#include "nobopacket.h"
#include "util.h"
#include "config.h"

//# Settings packet format
// - 0: Always 238?
// - 1: Always 100, 101 or 110?
// - 2: Always 0?
// - 3-6: Address 1 (always hub address?)
// - 7-10: Address 2
//     * receiver for settings?
//     * hop for mesh messages?
//     * source for status messages?
// - 11-14: Address 3 (final destination in case of meshing?)
// - 15: Always 0?
// - 16: Always 0?
// - 17: Always 254?
// - 18: Always 254?
// - 19: Hop count?
//     * 0 for message directly from hub
//     * 1 for message which has 1 more hop
//     * 2 for mesh message to final destination?
// - 20: Temperature mode
// - 21: Low temperature
// - 22: High temperature
// - 23: Always 255?
// - 24: Always 255?
// - 25: Always 0?
// - 26: Always 1?
// - 27-31: Always 0?
void create_setting_packet(uint8_t* data, uint32_t addr, int low, int high) {
    data[0] = 0b00000011;
    data[1] = 0b11110101;
    data[2] = (addr >> 24) & 0xFF;
    data[3] = (addr >> 16) & 0xFF;
    data[4] = (addr >> 8) & 0xFF;
    data[5] = (addr >> 0) & 0xFF;
    data[6] = 238;
    data[7] = 100;
    data[8] = 0;
    data[9] = (HUB >> 0) & 0xFF;
    data[10] = (HUB >> 8) & 0xFF;
    data[11] = (HUB >> 16) & 0xFF;
    data[12] = (HUB >> 24) & 0xFF;
    data[13] = (addr >> 0) & 0xFF;
    data[14] = (addr >> 8) & 0xFF;
    data[15] = (addr >> 16) & 0xFF;
    data[16] = (addr >> 24) & 0xFF;
    // Addr 3 is zero
    data[23] = 254;
    data[24] = 254;
    data[25] = 0; // Hop count.
    data[26] = 1; // Comfort.
    data[27] = 255 - low * 8;
    data[28] = 255 - high * 8;
    data[29] = 255;
    data[30] = 255;
    data[31] = 0;
    data[32] = 1;
    // 31-35 is zero
    uint16_t crc = crc16(data+2, LENGTH - 2);
    data[38] = (crc >> 8) & 0xFF;
    data[39] = (crc >> 0) & 0xFF;
}

boolean is_valid(uint8_t *data)
{
    uint16_t calculated = crc16(data, LENGTH - 2);
    uint16_t from_message = ((uint16_t)data[LENGTH - 2]) * 256 + (uint16_t)data[LENGTH - 1];
    return calculated == from_message;
}