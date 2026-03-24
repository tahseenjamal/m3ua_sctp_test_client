#include <arpa/inet.h>
#include <netinet/sctp.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>

/* =========================================
 * M3UA Header
 * ========================================= */
typedef struct {
    uint8_t version;
    uint8_t reserved;
    uint8_t msg_class;
    uint8_t msg_type;
    uint32_t length;
} __attribute__((packed)) m3ua_hdr_t;

/* =========================================
 * Send with PPID=3 (CORRECT)
 * ========================================= */
int sctp_send_m3ua(int sock, uint8_t *buf, int len) {
    struct msghdr msg = {0};
    struct iovec iov;

    char cmsgbuf[CMSG_SPACE(sizeof(struct sctp_sndrcvinfo))];
    memset(cmsgbuf, 0, sizeof(cmsgbuf));

    iov.iov_base = buf;
    iov.iov_len = len;

    msg.msg_iov = &iov;
    msg.msg_iovlen = 1;

    msg.msg_control = cmsgbuf;
    msg.msg_controllen = sizeof(cmsgbuf);

    struct cmsghdr *cmsg = CMSG_FIRSTHDR(&msg);
    cmsg->cmsg_level = IPPROTO_SCTP;
    cmsg->cmsg_type = SCTP_SNDRCV;
    cmsg->cmsg_len = CMSG_LEN(sizeof(struct sctp_sndrcvinfo));

    struct sctp_sndrcvinfo *sinfo =
        (struct sctp_sndrcvinfo *)CMSG_DATA(cmsg);

    memset(sinfo, 0, sizeof(*sinfo));
    sinfo->sinfo_stream = 0;
    sinfo->sinfo_ppid = htonl(3);  // 🔥 CRITICAL

    msg.msg_controllen = cmsg->cmsg_len;

    return sendmsg(sock, &msg, 0);
}

/* =========================================
 * Build + Send DATA (ONLY THIS FOR ROUTER)
 * ========================================= */
void send_data(int sock) {

    uint8_t sccp[] = {
        0x09, 0x00,
        0x03, 0x0B, 0x11,

        // CALLED
        0x12, 0x04, 0x03, 0x11, 0x22, 0x33,

        // CALLING
        0x12, 0x04, 0x03, 0x44, 0x55, 0x66,

        // TCAP
        0x07,
        0x62, 0x05,
        0x48, 0x03, 0x01, 0x02, 0x03
    };

    uint8_t buf[512];
    memset(buf, 0, sizeof(buf));

    m3ua_hdr_t *h = (m3ua_hdr_t *)buf;

    h->version = 1;
    h->msg_class = 1;  // TRANSFER
    h->msg_type = 1;   // DATA

    uint8_t *p = buf + sizeof(m3ua_hdr_t);

    /* Routing Context */
    *(uint16_t *)(p) = htons(0x0006);
    *(uint16_t *)(p + 2) = htons(8);
    *(uint32_t *)(p + 4) = htonl(1);
    p += 8;

    /* Protocol Data */
    int pd_len = 12 + sizeof(sccp);

    *(uint16_t *)(p) = htons(0x0210);
    *(uint16_t *)(p + 2) = htons(pd_len + 4);

    uint8_t *pd = p + 4;

    *(uint32_t *)(pd + 0) = htonl(1);
    *(uint32_t *)(pd + 4) = htonl(2);

    pd[8] = 3;
    pd[9] = 2;
    pd[10] = 0;
    pd[11] = 0;

    memcpy(pd + 12, sccp, sizeof(sccp));

    p += 4 + pd_len;

    int total = p - buf;
    h->length = htonl(total);

    sctp_send_m3ua(sock, buf, total);

    printf("Sent M3UA DATA\n");
}

/* =========================================
 * MAIN (ROUTER MODE)
 * ========================================= */
int main() {

    int sock = socket(AF_INET, SOCK_STREAM, IPPROTO_SCTP);

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(2906);              // ✅ ROUTER PORT
    inet_pton(AF_INET, "192.168.1.66", &addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect");
        return 1;
    }

    printf("Connected to TCAP router\n");

    sleep(1);

    for (int i = 0; i < 5; i++) {
        send_data(sock);
        sleep(1);
    }

    while (1) sleep(10);
}
