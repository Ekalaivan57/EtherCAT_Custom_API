/****************=============================================================
 *
 * ERL Spectra EtherCAT Tutorial - Analog Input Example
 * Module Target: Beckhoff EL3008 / EL3602 (Analog Inputs +/-10V / 0-10V)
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
#define PRODUCT_EL3008      0x0bc03052

static bool running = true;
void signal_handler(int sig) { (void)sig; running = false; }

static inline float raw_to_volts(int16_t raw) {
    return (float)raw * 10.0f / 32767.0f;
}

int main(void)
{
    signal(SIGINT,  signal_handler);
    signal(SIGTERM, signal_handler);

    printf("===============================================================\n");
    printf(" ERL Spectra EtherCAT Tutorial: Analog Input Measurement\n");
    printf("===============================================================\n\n");

    /* 1. Request Master 0 & Create Domain */
    ecat_master_t master = ecat_req_master(0);
    ecat_domain_t domain = ecat_create_domain(master);
    if (!domain) return -1;

    /* 2. Configure Analog Input Slave Terminal (Position 1) */
    printf("[INFO] Configuring EL3008 Analog Input terminal at Position 1...\n");
    ecat_slave_t ai_slave = ecat_slave_config(master, 0, 1, BECKHOFF_VENDOR_ID, PRODUCT_EL3008);
    if (!ai_slave) {
        fprintf(stderr, "[ERROR] Failed to configure Analog Input slave at Position 1.\n");
        return -1;
    }

    /* 3. Register Analog Input Channels */
    printf("[INFO] Registering Analog Input PDO entries...\n");
    ecat_pdo_t pdo_ai1 = ecat_pdo_reg(ai_slave, 0x6000, 0x11, 16);
    ecat_pdo_t pdo_ai2 = ecat_pdo_reg(ai_slave, 0x6010, 0x11, 16);

    /* 4. Activate Master */
    ecat_activate(master);
    printf("\n>>> Analog Input Monitoring Active (Press Ctrl+C to exit) <<<\n\n");

    /* 5. Real-Time Cyclic Loop (1 kHz / 1 ms) */
    uint32_t cycle = 0;
    while (running) {
        ecat_recv(master);

        int16_t raw1 = ecat_rd_s16(pdo_ai1);
        int16_t raw2 = ecat_rd_s16(pdo_ai2);

        ecat_send(master);

        if (cycle % 200 == 0) {
            printf("[Cycle %6u] Analog Inputs: CH1=%6.3f V (%6d raw) | CH2=%6.3f V (%6d raw)\n",
                   cycle, raw_to_volts(raw1), raw1, raw_to_volts(raw2), raw2);
        }

        usleep(1000);
        cycle++;
    }

    /* 6. Cleanup */
    printf("\n[INFO] Releasing Master resources...\n");
    ecat_rel_master(master);
    return 0;
}
