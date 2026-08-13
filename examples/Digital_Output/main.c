/****************=============================================================
 *
 * ERL Spectra EtherCAT Tutorial - Digital Output Control Example
 * Reference: Hydrive Firmware Variable Handling (digi_out)
 * Target Hardware: Beckhoff EL2004 / EL2008 (Digital Outputs 24V)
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
#define PRODUCT_EL2004      0x07d43052

static bool running = true;
void signal_handler(int sig) { (void)sig; running = false; }

int main(void)
{
    signal(SIGINT,  signal_handler);
    signal(SIGTERM, signal_handler);

    printf("===============================================================\n");
    printf(" ERL Spectra Hydrive Tutorial: Digital Output Control\n");
    printf("===============================================================\n\n");

    /* 1. Request Master 0 & Create Domain */
    ecat_master_t master = ecat_req_master(0);
    ecat_domain_t domain = ecat_create_domain(master);
    if (!domain) return -1;

    /* 2. Configure Digital Output Slave Terminal (Position 4) */
    printf("[INFO] Configuring EL2004 Digital Output terminal at Position 4...\n");
    ecat_slave_t do_slave = ecat_slave_config(master, 0, 4, BECKHOFF_VENDOR_ID, PRODUCT_EL2004);
    if (!do_slave) {
        fprintf(stderr, "[ERROR] Failed to configure Digital Output slave at Position 4.\n");
        return -1;
    }

    /* 3. Register Digital Output PDO Channels */
    printf("[INFO] Registering Digital Output PDO entries...\n");
    ecat_pdo_t pdo_do1 = ecat_pdo_reg(do_slave, 0x7000, 0x01, 1);
    ecat_pdo_t pdo_do2 = ecat_pdo_reg(do_slave, 0x7010, 0x01, 1);
    ecat_pdo_t pdo_do3 = ecat_pdo_reg(do_slave, 0x7020, 0x01, 1);
    ecat_pdo_t pdo_do4 = ecat_pdo_reg(do_slave, 0x7030, 0x01, 1);

    /* 4. Activate Master */
    ecat_activate(master);
    printf("\n>>> Digital Output Control Active (Press Ctrl+C to exit) <<<\n\n");

    /* 5. Real-Time Cyclic Loop (1 kHz / 1 ms) */
    uint32_t cycle = 0;
    uint8_t digi_out = 0;

    while (running) {
        ecat_recv(master);

        if (cycle % 1000 == 0) {
            uint32_t step = (cycle / 1000) % 4;
            switch (step) {
                case 0: digi_out = 1;  printf("[Step 1] Motor ON (Bit 0 = 1)\n"); break;
                case 1: digi_out = 3;  printf("[Step 2] Motor + Pressure ON (Bit 0 & 1 = 3)\n"); break;
                case 2: digi_out = 35; printf("[Step 3] Motor + Pressure + Fault (Bit 0,1,5 = 35)\n"); break;
                case 3: digi_out = 0;  printf("[Step 4] All OFF (digi_out = 0)\n"); break;
            }
        }

        ecat_wr_bit(pdo_do1, (digi_out & 1)  ? true : false);
        ecat_wr_bit(pdo_do2, (digi_out & 2)  ? true : false);
        ecat_wr_bit(pdo_do3, (digi_out & 4)  ? true : false);
        ecat_wr_bit(pdo_do4, (digi_out & 32) ? true : false);

        ecat_send(master);
        usleep(1000);
        cycle++;
    }

    /* 6. Safe Cleanup */
    printf("\n[CLEANUP] Turning OFF all digital outputs...\n");
    ecat_recv(master);
    ecat_wr_bit(pdo_do1, false);
    ecat_wr_bit(pdo_do2, false);
    ecat_wr_bit(pdo_do3, false);
    ecat_wr_bit(pdo_do4, false);
    ecat_send(master);
    usleep(2000);

    ecat_rel_master(master);
    return 0;
}
