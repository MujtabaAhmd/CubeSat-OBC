#ifndef PACKET_CONFIG_H
#define PACKET_CONFIG_H

/* Packet identifiers */

#define PACKET_ID_HOUSEKEEPING     (0x01U)
#define PACKET_ID_ADCS             (0x02U)
#define PACKET_ID_PAYLOAD          (0x03U)
#define PACKET_ID_EVENT_LOG        (0x04U)

/* Packet size limits in bytes */

#define PACKET_MAX_PAYLOAD_SIZE    (256U)
#define PACKET_HEADER_SIZE         (8U)
#define PACKET_CRC_SIZE            (4U)

#endif /* PACKET_CONFIG_H */