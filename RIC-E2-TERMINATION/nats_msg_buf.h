/*
 * nats_msg_buf.h
 *
 * Drop-in replacement for <rmr/rmr.h> and <rmr/RIC_message_types.h>.
 * Provides:
 *   - NatsMsgBuf struct  (mirrors rmr_mbuf_t fields used in sctpThread)
 *   - Inline helpers     (rmr_bytes2meid, rmr_bytes2xact, etc.)
 *   - RIC message type constants
 *   - RMR error constants (kept for translateRmrErrorMessages compatibility)
 *   - NATS connection type (via <nats/nats.h>)
 */

#pragma once

#include <cstring>
#include <cstdint>
#include <nats/nats.h>

/* ── sizing constants ─────────────────────────────────────────────────── */
#define RMR_MAX_MEID   256
#define RMR_MAX_XA_LEN  32
#define RMRFL_NONE       0

/* ── NatsMsgBuf: mirrors rmr_mbuf_t fields used in sctpThread.cpp ────── */
struct NatsMsgBuf {
    unsigned char  payload[8192] {};   /* RECEIVE_XAPP_BUFFER_SIZE */
    int            len     = 0;
    int            mtype   = 0;
    int            state   = 0;        /* 0 = ok, for compat checks */
    int            sub_id  = 0;
    /* metadata carried in NATS headers */
    unsigned char  _meid[RMR_MAX_MEID]   {};
    unsigned char  _xaction[RMR_MAX_XA_LEN] {};
};

/* Keep the old name as a typedef so existing code compiles unchanged. */
typedef NatsMsgBuf rmr_mbuf_t;

/* ── inline helpers replacing rmr_* metadata functions ───────────────── */

static inline void rmr_bytes2meid(NatsMsgBuf *msg,
                                   const unsigned char *src, int len) {
    if (!msg || !src) return;
    int n = (len < RMR_MAX_MEID - 1) ? len : RMR_MAX_MEID - 1;
    memcpy(msg->_meid, src, n);
    msg->_meid[n] = '\0';
}

static inline unsigned char *rmr_get_meid(NatsMsgBuf *msg,
                                            unsigned char *buf) {
    if (buf && msg) memcpy(buf, msg->_meid, RMR_MAX_MEID);
    return buf;
}

static inline void rmr_bytes2xact(NatsMsgBuf *msg,
                                   const unsigned char *src, int len) {
    if (!msg || !src) return;
    int n = (len < RMR_MAX_XA_LEN - 1) ? len : RMR_MAX_XA_LEN - 1;
    memcpy(msg->_xaction, src, n);
    msg->_xaction[n] = '\0';
}

static inline void rmr_bytes2payload(NatsMsgBuf *msg,
                                      const unsigned char *src, int len) {
    if (!msg || !src || len <= 0) return;
    int n = (len < (int)sizeof(msg->payload)) ? len : (int)sizeof(msg->payload);
    memcpy(msg->payload, src, n);
    msg->len = n;
}

/* ── RMR error constants (translateRmrErrorMessages compatibility) ────── */
#define RMR_OK              0
#define RMR_ERR_BADARG      1
#define RMR_ERR_NOENDPT     2
#define RMR_ERR_EMPTY       3
#define RMR_ERR_NOHDR       4
#define RMR_ERR_SENDFAILED  5
#define RMR_ERR_CALLFAILED  6
#define RMR_ERR_NOWHOPEN    7
#define RMR_ERR_WHID        8
#define RMR_ERR_OVERFLOW    9
#define RMR_ERR_RETRY       10
#define RMR_ERR_RCVFAILED   11
#define RMR_ERR_TIMEOUT     12
#define RMR_ERR_UNSET       13
#define RMR_ERR_TRUNC       14
#define RMR_ERR_INITFAILED  15
#define RMR_ERR_NOTSUPP     16

/* ── RIC / E2 message type constants (from rmr/RIC_message_types.h) ───── */
#define RIC_E2_SETUP_REQ                  12010
#define RIC_E2_SETUP_RESP                 12011
#define RIC_E2_SETUP_FAILURE              12012
#define RIC_ERROR_INDICATION              12013
#define RIC_SUB_REQ                       12020
#define RIC_SUB_RESP                      12021
#define RIC_SUB_FAILURE                   12022
#define RIC_SUB_DEL_REQ                   12030
#define RIC_SUB_DEL_RESP                  12031
#define RIC_SUB_DEL_REQUIRED              12032
#define RIC_INDICATION                    12040
#define RIC_CONTROL_REQ                   12041
#define RIC_CONTROL_ACK                   12042
#define RIC_CONTROL_FAILURE               12043
#define RIC_SERVICE_UPDATE                12050
#define RIC_SERVICE_UPDATE_ACK            12051
#define RIC_SERVICE_UPDATE_FAILURE        12052
#define RIC_SERVICE_QUERY                 12060
#define RIC_E2NODE_CONFIG_UPDATE          12061
#define RIC_E2NODE_CONFIG_UPDATE_ACK      12062
#define RIC_E2NODE_CONFIG_UPDATE_FAILURE  12063
#define RIC_E2_RESET_REQ                  12070
#define RIC_E2_RESET_RESP                 12071
#define RIC_E2_RESET                      12072
#define RIC_E2_RIC_ERROR_INDICATION       12080
#define RIC_E2_RAN_ERROR_INDICATION       12081
#define RIC_HEALTH_CHECK_REQ              100
#define RIC_HEALTH_CHECK_RESP             101
#define E2_TERM_INIT                      1100
#define E2_TERM_KEEP_ALIVE_REQ            1101
#define E2_TERM_KEEP_ALIVE_RESP           1102
#define RIC_SCTP_CLEAR_ALL                10000
#ifndef RIC_SCTP_CONNECTION_FAILURE
#define RIC_SCTP_CONNECTION_FAILURE       10080
#endif
