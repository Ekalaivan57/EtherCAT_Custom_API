/****************=============================================================
 *
 * ERL Spectra EtherCAT Tutorial - Sensor Modules: EL5101 Incremental Encoder
 * Module Target: Beckhoff EL5101 1-Channel Incremental Encoder 5V
 * API: ecat_api.h
 *
 *=============================================================================*/

#include <stddef.h>
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>
#include <stdint.h>
#include <ecat_api.h>

#define BECKHOFF_VENDOR_ID  0x00000002
#define PRODUCT_EL5101      0x13ed3052

#define ENCODER_PPR 1024

static bool running = true;
void signal_handler(int sig) { (void)sig; running = false; }

int main(void)
{
    signal(SIGINT,  signal_handler);
    signal(SIGTERM, signal_handler);

    printf("===============================================================\n");
    printf(" ERL Spectra EtherCAT Tutorial: EL5101 Incremental Encoder\n");
    printf("===============================================================\n\n");

    /* 1. Request Master 0 & Create Domain */
    ecat_master_t master = ecat_req_master(0);
    ecat_domain_t domain = ecat_create_domain(master);
    if (!domain) return -1;

    /* 2. Configure EL5101 Encoder Slave Terminal (Position 1) */
    printf("[INFO] Configuring EL5101 Incremental Encoder terminal at Position 1...\n");
    ecat_slave_t el5101 = ecat_slave_config(master, 0, 1, BECKHOFF_VENDOR_ID, PRODUCT_EL5101);
    if (!el5101) {
        fprintf(stderr, "[ERROR] Failed to configure EL5101 Encoder slave at Position 1.\n");
        return -1;
    }

    /* 3. Register 16-bit Encoder Counter PDO Entry (0x6000:02, 16-bit Input) */
    printf("[INFO] Registering EL5101 16-bit Counter PDO entry...\n");
    ecat_pdo_t pdo_encoder = ecat_pdo_reg(el5101, 0x6000, 0x02, 16);
    if (!pdo_encoder) {
        fprintf(stderr, "[ERROR] Failed to register EL5101 Encoder PDO.\n");
        return -1;
    }

    /* 4. Activate Master */
    ecat_activate(master);
    printf("\n>>> EL5101 Encoder Monitoring Active (Press Ctrl+C to exit) <<<\n\n");

    /* 5. Real-Time Cyclic Loop (1 kHz / 1 ms) */
    uint32_t cycle = 0;
    while (running) {
        ecat_recv(master);

        uint16_t encoder_counts = ecat_rd_u16(pdo_encoder);
        float angle_deg = (float)(encoder_counts % ENCODER_PPR) * 360.0f / (float)ENCODER_PPR;

        ecat_send(master);

        if (cycle % 200 == 0) {
            printf("[Cycle %6u] Encoder Counter: %5u counts | Angle: %6.1f deg\n",
                   cycle, encoder_counts, angle_deg);
        }

        usleep(1000);
        cycle++;
    }

    /* 6. Cleanup */
    printf("\n[CLEANUP] Releasing Master resources...\n");
    ecat_rel_master(master);
    return 0;
}
