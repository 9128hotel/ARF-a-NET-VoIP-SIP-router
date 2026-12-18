#ifndef SIP_PARSE_H
#define SIP_PARSE_H

#include "main.h"

typedef enum {
    SIP_REGISTER,
    SIP_INVITE,
    SIP_ACK,
    SIP_CANCEL,
    SIP_OPTIONS,
    SIP_BYE,
    SIP_OTHER,
} sip_method;

typedef struct {
    const char *ptr;
    size_t len;
    bool present;
} sip_slice;

typedef struct {
    sip_slice method;
    sip_slice request_uri;
    sip_slice version;
    sip_slice via;
    sip_slice max_forwards;
    sip_slice from;
    sip_slice to;
    sip_slice call_id;
    sip_slice cseq;
    sip_slice contact;
    sip_slice content_type;
    unsigned char *body;
    size_t body_len;
} sip_packet;

void set_slice(sip_slice *slice, const char *start, size_t len);
int parse_sip_packet(raw_packet* packet_in, sip_packet* packet_out);
#endif
