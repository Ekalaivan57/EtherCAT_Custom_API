/****************=============================================================
 *
 * ERL Spectra EtherCAT Custom Library Interface (ecat_api.h)
 * Company: ERL Spectra
 * API Prefix: ecat_
 *
 * Easy-to-read, concise C API wrapper for IgH EtherCAT Master.
 *
 *=============================================================================*/

#ifndef ECAT_API_H
#define ECAT_API_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/****************=============================================================
 * OPAQUE HANDLES & TYPES
 * ==========================================================================*/

/** @brief Opaque handle representing an EtherCAT Master instance. */
typedef struct ecat_master* ecat_master_t;

/** @brief Opaque handle representing a Process Data Domain. */
typedef struct ecat_domain* ecat_domain_t;

/** @brief Opaque handle representing a configured EtherCAT Slave terminal. */
typedef struct ecat_slave* ecat_slave_t;

/** @brief Opaque handle representing a registered Process Data Object (PDO). */
typedef struct ecat_pdo* ecat_pdo_t;

/** @brief Opaque handle representing an Asynchronous SDO Request. */
typedef struct ecat_sdo_req* ecat_sdo_req_t;

/** @brief Asynchronous CoE SDO Request Execution States. */
typedef enum {
    ECAT_SDO_IDLE = 0,
    ECAT_SDO_BUSY,
    ECAT_SDO_SUCCESS,
    ECAT_SDO_ERROR
} ecat_sdo_state_t;

/** @brief EtherCAT Slave Application Layer (AL) States. */
typedef enum {
    ECAT_SLAVE_STATE_UNKNOWN = 0,
    ECAT_SLAVE_STATE_INIT    = 1,
    ECAT_SLAVE_STATE_PREOP   = 2,
    ECAT_SLAVE_STATE_BOOT    = 3,
    ECAT_SLAVE_STATE_SAFEOP  = 4,
    ECAT_SLAVE_STATE_OP      = 8
} ecat_slave_state_t;

/** @brief Master Bus Status Information. */
typedef struct {
    uint32_t slaves_responding;
    bool     link_up;
    uint32_t al_states;
} ecat_master_state_t;

/** @brief Process Data Domain Working Counter State. */
typedef struct {
    uint32_t working_counter;
    uint32_t wc_state;
    bool     redundancy_active;
} ecat_domain_state_t;


/****************=============================================================
 * 1. MASTER LIFECYCLE & CORE APIS
 * ==========================================================================*/

unsigned int  ecat_version_magic(void);
ecat_master_t ecat_req_master(uint32_t master_index);
void          ecat_rel_master(ecat_master_t master);
int           ecat_reset_master(ecat_master_t master);


/****************=============================================================
 * 2. DOMAIN MANAGEMENT APIS
 * ==========================================================================*/

ecat_domain_t ecat_create_domain(ecat_master_t master);
size_t        ecat_domain_size(ecat_domain_t domain);
void          ecat_domain_state(ecat_domain_t domain, ecat_domain_state_t *state);


/****************=============================================================
 * 3. MASTER REAL-TIME & SYNCHRONIZATION APIS
 * ==========================================================================*/

int  ecat_activate(ecat_master_t master);
void ecat_deactivate(ecat_master_t master);
void ecat_recv(ecat_master_t master);
void ecat_send(ecat_master_t master);
void ecat_get_state(ecat_master_t master, ecat_master_state_t *state);

void ecat_app_time(ecat_master_t master, uint64_t time_ns);
void ecat_sync_ref_clock(ecat_master_t master);
void ecat_sync_slave_clocks(ecat_master_t master);


/****************=============================================================
 * 4. SLAVE CONFIGURATION & PDO REGISTRATION APIS
 * ==========================================================================*/

/**
 * @brief Configure a specific slave terminal at a bus position.
 * @param master Master handle.
 * @param alias Slave alias (usually 0).
 * @param position Ring position index of slave (0, 1, 2...).
 * @param vendor_id Vendor ID (e.g. 0x00000002 for Beckhoff).
 * @param product_code Product Code (e.g. 0x07d43052 for EL2004).
 * @return ecat_slave_t handle or NULL on failure.
 */
ecat_slave_t ecat_slave_config(ecat_master_t master, uint16_t alias, uint16_t position, uint32_t vendor_id, uint32_t product_code);

int  ecat_slave_config_dc(ecat_slave_t slave, uint16_t assign_activate, uint32_t sync0_cycle, int32_t sync0_shift, uint32_t sync1_cycle, int32_t sync1_shift);
int  ecat_slave_config_watchdog(ecat_slave_t slave, uint16_t watchdog_divider, uint16_t watchdog_intervals);

ecat_pdo_t         ecat_pdo_reg(ecat_slave_t slave, uint16_t index, uint8_t subindex, uint8_t bit_length);
ecat_slave_state_t ecat_slave_get_state(ecat_slave_t slave);


/****************=============================================================
 * 5. PROCESS DATA READ & WRITE ACCESSORS (`ecat_rd_` and `ecat_wr_`)
 * ==========================================================================*/

uint8_t  ecat_rd_u8(ecat_pdo_t pdo);
uint16_t ecat_rd_u16(ecat_pdo_t pdo);
uint32_t ecat_rd_u32(ecat_pdo_t pdo);
int8_t   ecat_rd_s8(ecat_pdo_t pdo);
int16_t  ecat_rd_s16(ecat_pdo_t pdo);
int32_t  ecat_rd_s32(ecat_pdo_t pdo);
bool     ecat_rd_bit(ecat_pdo_t pdo);

void ecat_wr_u8(ecat_pdo_t pdo, uint8_t value);
void ecat_wr_u16(ecat_pdo_t pdo, uint16_t value);
void ecat_wr_u32(ecat_pdo_t pdo, uint32_t value);
void ecat_wr_s8(ecat_pdo_t pdo, int8_t value);
void ecat_wr_s16(ecat_pdo_t pdo, int16_t value);
void ecat_wr_s32(ecat_pdo_t pdo, int32_t value);
void ecat_wr_bit(ecat_pdo_t pdo, bool value);


/****************=============================================================
 * 6. CoE SDO PARAMETER SERVICES
 * ==========================================================================*/

ecat_sdo_req_t   ecat_sdo_create(ecat_slave_t slave, uint16_t index, uint8_t subindex, size_t max_size);
int              ecat_sdo_wr_async(ecat_sdo_req_t sdo, const void *data, size_t size);
int              ecat_sdo_rd_async(ecat_sdo_req_t sdo);
ecat_sdo_state_t ecat_sdo_get_state(ecat_sdo_req_t sdo);
int              ecat_sdo_get_data(ecat_sdo_req_t sdo, void *out_data, size_t *out_size);

int ecat_sdo_download(ecat_master_t master, uint16_t slave_pos, uint16_t index, uint8_t subindex, const void *data, size_t size, uint32_t *abort_code);
int ecat_sdo_upload(ecat_master_t master, uint16_t slave_pos, uint16_t index, uint8_t subindex, void *target_buf, size_t target_size, size_t *result_size, uint32_t *abort_code);
int ecat_sdo_wr_blocking(ecat_slave_t slave, uint16_t index, uint8_t subindex, const void *data, size_t size, uint32_t timeout_ms);

#ifdef __cplusplus
}
#endif

#endif /* ECAT_API_H */
