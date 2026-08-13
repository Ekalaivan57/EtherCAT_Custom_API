/****************=============================================================
 *
 * ERL Spectra EtherCAT Tutorial - Analog Output Example
 * Module Target: Beckhoff EL4008 / EL4134 (Analog Outputs 0-10V)
 * API: ecat_api.h
 *
 * Educational Concepts Demonstrated:
 *  1. Converting Voltage (0.0V to 10.0V) to DAC 16-bit raw counts
 *  2. Changing output voltage on specific channels in real-time
 *  3. Writing to Analog Output PDOs using ecat_wr_u16
 *
 *=============================================================================*/

#include <stddef.h>
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include <ecat_api.h>

#define BECKHOFF_VENDOR_ID  0x00000002
#define PRODUCT_EL4008      0x0fa83052

static bool running = true;
void signal_handler(int sig) { (void)sig; running = false; }

/****************=============================================================
 * VOLTAGE CONVERSION HELPER
 * Converts 0.0V to 10.0V -> 0 to 32767 raw DAC integer counts
 *  0.0 V  ->      0 raw
 *  2.5 V  ->   8191 raw
 *  5.0 V  ->  16383 raw
 *  7.5 V  ->  24575 raw
 * 10.0 V  ->  32767 raw
 * ==========================================================================*/
static inline uint16_t volts_to_dac_raw(double volts) {
    if (volts > 10.0) volts = 10.0;
    if (volts < 0.0)  volts = 0.0;
    return (uint16_t)(volts * 3276.7);
}

int main(void)
{
    signal(SIGINT,  signal_handler);
    signal(SIGTERM, signal_handler);

    printf("===============================================================\n");
    printf(" ERL Spectra EtherCAT Tutorial: Analog Output Control (0-10V)\n");
    printf("===============================================================\n\n");

    /* 1. Request Master 0 & Create Domain */
    ecat_master_t master = ecat_req_master(0);
    ecat_domain_t domain = ecat_create_domain(master);
    if (!domain) return -1;

    /* 2. Configure EL4008 Analog Output Slave Terminal (Position 3) */
    printf("[INFO] Configuring EL4008 Analog Output terminal at Position 3...\n");
    ecat_slave_t ao_slave = ecat_slave_config(master, 0, 3, BECKHOFF_VENDOR_ID, PRODUCT_EL4008);
    if (!ao_slave) {
        fprintf(stderr, "[ERROR] Failed to configure Analog Output slave at Position 3.\n");
        return -1;
    }

    /* 3. Register 8 Analog Output Channels (0x7000:01 to 0x7070:01, 16-bit each) */
    printf("[INFO] Registering 8 Analog Output PDO entries...\n");
    ecat_pdo_t pdo_ao[8];
    for (int ch = 0; ch < 8; ch++) {
        uint16_t index = 0x7000 + (ch * 0x10);
        pdo_ao[ch] = ecat_pdo_reg(ao_slave, index, 0x01, 16);
    }

    /* 4. Activate Master */
    ecat_activate(master);
    printf("\n>>> Analog Output Active (Press Ctrl+C to exit) <<<\n\n");

    /* 5. Real-Time Cyclic Loop (1 kHz / 1 ms) */
    uint32_t cycle = 0;

    /* USER CAN DEFINE TARGET VOLTAGES HERE (0.0V to 10.0V) */
    double target_voltage_ch1 = 2.5;  // 2.5 Volts on CH1
    double target_voltage_ch2 = 5.0;  // 5.0 Volts on CH2
    double target_voltage_ch3 = 7.5;  // 7.5 Volts on CH3
    double target_voltage_ch4 = 10.0; // 10.0 Volts on CH4

    while (running) {
        // Step A: Receive Ethernet frames
        ecat_recv(master);

        // Step B: Set / Change Output Voltage on Channels 1 to 4 using ecat_wr_u16
        if (pdo_ao[0]) ecat_wr_u16(pdo_ao[0], volts_to_dac_raw(target_voltage_ch1)); // Set CH1 Voltage
        if (pdo_ao[1]) ecat_wr_u16(pdo_ao[1], volts_to_dac_raw(target_voltage_ch2)); // Set CH2 Voltage
        if (pdo_ao[2]) ecat_wr_u16(pdo_ao[2], volts_to_dac_raw(target_voltage_ch3)); // Set CH3 Voltage
        if (pdo_ao[3]) ecat_wr_u16(pdo_ao[3], volts_to_dac_raw(target_voltage_ch4)); // Set CH4 Voltage

        // Step C: Send Ethernet frames
        ecat_send(master);

        // Print Status every 200 ms
        if (cycle % 200 == 0) {
            printf("[Cycle %6u] CH1 = %.2f V | CH2 = %.2f V | CH3 = %.2f V | CH4 = %.2f V\n",
                   cycle, target_voltage_ch1, target_voltage_ch2, target_voltage_ch3, target_voltage_ch4);
        }

        usleep(1000);
        cycle++;
    }

    /* 6. Safe Cleanup (Zero out all output channels) */
    printf("\n[CLEANUP] Zeroing all analog output channels...\n");
    ecat_recv(master);
    for (int ch = 0; ch < 8; ch++) {
        if (pdo_ao[ch]) ecat_wr_u16(pdo_ao[ch], 0);
    }
    ecat_send(master);
    usleep(2000);

    ecat_rel_master(master);
    return 0;
}
