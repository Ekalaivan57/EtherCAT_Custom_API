/****************=============================================================
 *
 * ERL Spectra EtherCAT Tutorial - Digital Input Example
 * Module Target: Beckhoff EL1409 / EL1008 / EL1004 (Digital Inputs)
 * API: ecat_api.h
 *
 * Educational Concepts Demonstrated:
 *  1. Initializing Master & Domain
 *  2. Explicit Slave Configuration (ecat_slave_config)
 *  3. Registering Digital Input PDO entries (ecat_pdo_reg)
 *  4. Reading digital inputs in real-time (ecat_rd_bit / ecat_rd_u8)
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
#define PRODUCT_EL1409      0x05813052

static bool running = true;
void signal_handler(int sig) { (void)sig; running = false; }

int main(void)
{
    signal(SIGINT,  signal_handler);
    signal(SIGTERM, signal_handler);

    printf("===============================================================\n");
    printf(" ERL Spectra EtherCAT Tutorial: Digital Input Reading\n");
    printf("===============================================================\n\n");

    /* 1. Request Master 0 & Create Domain */
    ecat_master_t master = ecat_req_master(0);
    ecat_domain_t domain = ecat_create_domain(master);
    if (!domain) return -1;

    /* 2. Configure Digital Input Slave Terminal (Position 1) */
    printf("[INFO] Configuring EL1409 Digital Input terminal at Position 1...\n");
    ecat_slave_t di_slave = ecat_slave_config(master, 0, 1, BECKHOFF_VENDOR_ID, PRODUCT_EL1409);
    if (!di_slave) {
        fprintf(stderr, "[ERROR] Failed to configure Digital Input slave at Position 1.\n");
        return -1;
    }

    /* 3. Register Digital Input PDO entries (0x6000:01 to 0x6000:04, 1-bit each) */
    printf("[INFO] Registering Digital Input PDO entries...\n");
    ecat_pdo_t pdo_di1 = ecat_pdo_reg(di_slave, 0x6000, 0x01, 1);
    ecat_pdo_t pdo_di2 = ecat_pdo_reg(di_slave, 0x6000, 0x02, 1);

    /* 4. Activate Master */
    ecat_activate(master);
    printf("\n>>> Digital Input Monitoring Active (Press Ctrl+C to exit) <<<\n\n");

    /* 5. Real-Time Cyclic Loop (1 kHz / 1 ms) */
    uint32_t cycle = 0;
    while (running) {
        ecat_recv(master);

        bool ch1 = ecat_rd_bit(pdo_di1);
        bool ch2 = ecat_rd_bit(pdo_di2);

        ecat_send(master);

        if (cycle % 200 == 0) {
            printf("[Cycle %6u] Digital Inputs: CH1=%s | CH2=%s\n",
                   cycle,
                   ch1 ? "HIGH (24V)" : "LOW (0V) ",
                   ch2 ? "HIGH (24V)" : "LOW (0V) ");
        }

        usleep(1000);
        cycle++;
    }

    /* 6. Cleanup */
    printf("\n[INFO] Releasing Master resources...\n");
    ecat_rel_master(master);
    return 0;
}
