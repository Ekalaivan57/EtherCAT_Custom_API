/****************=============================================================
 *
 * ERL Spectra EtherCAT Tutorial - Sensor Modules: EL5072 LVDT Interface
 * Module Target: Beckhoff EL5072 2-Channel LVDT / Inductive Sensor Interface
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
#define PRODUCT_EL5072      0x13d03052

#define LVDT_GAIN_SCALE             4.680e-6
#define LVDT_HOMING_OFFSET_DEFAULT  (-320810.5)

static bool running = true;
void signal_handler(int sig) { (void)sig; running = false; }

static int32_t g_lvdt_homing_zero = (int32_t)LVDT_HOMING_OFFSET_DEFAULT;

int main(void)
{
    signal(SIGINT,  signal_handler);
    signal(SIGTERM, signal_handler);

    printf("===============================================================\n");
    printf(" ERL Spectra EtherCAT Tutorial: EL5072 LVDT Sensor Module\n");
    printf("===============================================================\n\n");

    /* 1. Request Master 0 & Create Domain */
    ecat_master_t master = ecat_req_master(0);
    ecat_domain_t domain = ecat_create_domain(master);
    if (!domain) return -1;

    /* 2. Configure EL5072 LVDT Slave Terminal (Position 2) */
    printf("[INFO] Configuring EL5072 LVDT terminal at Position 2...\n");
    ecat_slave_t el5072 = ecat_slave_config(master, 0, 2, BECKHOFF_VENDOR_ID, PRODUCT_EL5072);
    if (!el5072) {
        fprintf(stderr, "[ERROR] Failed to configure EL5072 LVDT slave at Position 2.\n");
        return -1;
    }

    /* 3. SDO CONFIGURATION DEMONSTRATION */
    printf("[SDO] Uploading EL5072 Excitation Current SDO (Index 0x9000:19)...\n");
    uint32_t sdo_abort_code = 0;
    float current_mA = 0.0f;
    size_t result_size = 0;

    int sdo_ret = ecat_sdo_upload(master, 2, 0x9000, 0x19, &current_mA, sizeof(current_mA), &result_size, &sdo_abort_code);
    if (sdo_ret == 0) {
        printf(" -> SDO SUCCESS: EL5072 Excitation Current = %.3f mA\n", current_mA);
    }

    /* 4. PDO REGISTRATION */
    printf("[PDO] Registering EL5072 Output & Input PDO entries...\n");
    ecat_pdo_t pdo_cmd = ecat_pdo_reg(el5072, 0x7000, 0x01, 1);  // Set Position Cmd
    ecat_pdo_t pdo_val = ecat_pdo_reg(el5072, 0x7000, 0x11, 32); // Set Position Val
    ecat_pdo_t pdo_pos = ecat_pdo_reg(el5072, 0x6001, 0x01, 32); // 32-bit Position Ch1

    if (!pdo_pos) {
        fprintf(stderr, "[ERROR] Failed to register EL5072 Position PDO.\n");
        return -1;
    }

    /* 5. Activate Master */
    ecat_activate(master);
    printf("\n>>> EL5072 LVDT Monitoring Active (Press Ctrl+C to exit) <<<\n\n");

    /* 6. Real-Time Cyclic Loop (1 kHz / 1 ms) */
    uint32_t cycle = 0;
    while (running) {
        ecat_recv(master);

        int32_t raw_counts = ecat_rd_s32(pdo_pos);
        int32_t calibrated_counts = raw_counts - g_lvdt_homing_zero;
        float displacement_mm = (float)(calibrated_counts * LVDT_GAIN_SCALE);

        if (pdo_cmd) ecat_wr_bit(pdo_cmd, false);
        if (pdo_val) ecat_wr_s32(pdo_val, 0);

        ecat_send(master);

        if (cycle % 200 == 0) {
            printf("[Cycle %6u] LVDT Raw Counts: %10d | Zero Offset: %10d | Displacement: %7.3f mm\n",
                   cycle, raw_counts, g_lvdt_homing_zero, displacement_mm);
        }

        if (cycle == 500) {
            g_lvdt_homing_zero = raw_counts;
            printf("\n[CALIBRATION] *** LVDT Homing Zero Set to: %d counts ***\n\n", g_lvdt_homing_zero);
        }

        usleep(1000);
        cycle++;
    }

    /* 7. Cleanup */
    printf("\n[CLEANUP] Releasing Master resources...\n");
    ecat_rel_master(master);
    return 0;
}
