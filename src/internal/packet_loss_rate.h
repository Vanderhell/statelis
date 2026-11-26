#ifndef STATELIS_INTERNAL_PACKET_LOSS_RATE_H
#define STATELIS_INTERNAL_PACKET_LOSS_RATE_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
/* Compute round-nearest-even((lost_packets * 2^fractional_bits) / sent_packets).
 * Requires sent_packets > 0, lost_packets <= sent_packets, fractional_bits <= 31,
 * and non-null rate_q. Failure leaves *rate_q unchanged. */
static inline bool statelis_internal_packet_loss_rate_q(uint32_t lost_packets, uint32_t sent_packets,
                                                         unsigned fractional_bits, uint32_t *rate_q)
{
    uint64_t scaled, quotient, remainder;
    if (rate_q == NULL || sent_packets == 0u || lost_packets > sent_packets ||
        fractional_bits > 31u) return false;
    scaled = (uint64_t)lost_packets << fractional_bits;
    quotient = scaled / sent_packets;
    remainder = scaled % sent_packets;
    if (remainder > (uint64_t)sent_packets - remainder ||
        (remainder == (uint64_t)sent_packets - remainder && (quotient & 1u) != 0u)) ++quotient;
    *rate_q = (uint32_t)quotient;
    return true;
}

#endif
