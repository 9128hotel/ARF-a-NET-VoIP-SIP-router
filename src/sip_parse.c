#include <ctype.h>
#include <stddef.h>
#include <string.h>
#include "main.h"
#include "sip_parse.h"

void set_slice(sip_slice *slice, const char *start, size_t len) {
    slice->ptr = start;
    slice->len = len;
    slice->present = true;
}

int parse_sip_packet(raw_packet* packet_in, sip_packet* packet_out) {
    if (!packet_in || !packet_out || !packet_in->data || packet_in->length == 0) {
        return -1; // if any of our inputs are not set, return -1
    };

    ///////////////////////////////////////////////////////////////////////////
    /// establish boundaries for different parts of the data
    // boundary between header and data in the body
    char* header_data_boundary = memmem(packet_in->data, packet_in->length, "\r\n\r\n", 4); // find the header-data boundary by searching for the first occurance of \r\n\r\n in packet_in->data
    if (!header_data_boundary) {
        return -2; // if there is no header-data boundary, return -2 (even if there is no data, there still needs to be a boundary as per RFC standard)
    }
    size_t header_len = header_data_boundary - (char*)packet_in->data; // get the length of the header by subtracting the pointer to the packet from the pointer to the header-data boundary

    // bondary between the first line and the rest of the header
    char* endof_start_line = memmem(packet_in->data, header_len + 2, "\r\n", 2); // get the end of the start line by finding the first occurance of \r\n between the start of the packet and the header-data boundary, accounting for the case where there are no headers beyond the first line, which leads to <first line>\r\n\r\n\r\n, by adding 2 to header_len in order to catch the first \r\n pair
    if (!endof_start_line) {
        return -3; // if it wasn't found, return -3 for malformed first line (will be reused)
    }
    size_t line_len = endof_start_line - (char*)packet_in->data;

    // initiate a cursor to begin parsing the data
    char* cursor = (char*)packet_in;
    char* token_end;

    ///////////////////////////////////////////////////////////////////////////
    /// parse the data
    // method
    token_end = memchr(cursor, ' ', line_len - (cursor - (char*)packet_in->data));
    if (!token_end) {
        return -3;
    }
    set_slice(&packet_out->method, cursor, token_end - cursor);
    cursor = token_end + 1;

    // request URI
    token_end = memchr(cursor, ' ', line_len - (cursor - (char*)packet_in->data));
    if (!token_end) {
        return -3;
    }
    set_slice(&packet_out->method, cursor, token_end - cursor);
    cursor = token_end + 1;


    return 0;
};
