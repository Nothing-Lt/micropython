#include <stdint.h>
#include <io.h>

#define LARGER_NAND_PAGE

#define NAND_SECTOR_SIZE_LP 2048
#define NAND_BLOCK_MASK_LP  (NAND_SECTOR_SIZE_LP - 1)

#define BUSY    1

#define TACLS   0
#define TWRPH0  3
#define TWRPH1  0

#define NFCONF  0x0
#define NFCONT  0x4
#define NFCMD   0x8
#define NFADDR  0xC
#define NFDATA  0x10
#define NFSTAT  0x20

#define S3C2440_NAND    (0x4e000000)

void _boot_nand_init(void);
void _boot_nand_read(uint8_t *buf, uint32_t start_addr, int size);

static void _boot_nand_reset(void);
static void _boot_nand_wait_idle(void);
static void _boot_nand_select_chip(void);
static void _boot_nand_deselect_chip(void);
static void _boot_nand_write_cmd(uint8_t cmd);

static void __attribute__((section("._boot"))) _boot_nand_wait_idle(void)
{
    int i;
    while(!(read8(S3C2440_NAND + NFSTAT) & BUSY))
        for(i=0; i<10; i++);
}

static void __attribute__((section("._boot"))) _boot_nand_select_chip(void)
{
    int i;
    uint8_t val;

    val = read8(S3C2440_NAND + NFCONT);
    val &= ~(1<<1);
    write8(val, S3C2440_NAND + NFCONT);
    for(i=0; i<10; i++);
}

static void __attribute__((section("._boot"))) _boot_nand_deselect_chip(void)
{
    uint8_t val;

    val = read8(S3C2440_NAND + NFCONT);
    val |= (1<<1);
    write8(val, S3C2440_NAND + NFCONT);
}

static void __attribute__((section("._boot"))) _boot_nand_write_cmd(uint8_t cmd)
{
    write8(cmd, S3C2440_NAND + NFCMD);
}

static void __attribute__((section("._boot"))) _boot_nand_write_addr_lp(uint32_t addr)
{
    int i;
    int col, page;

    col = addr & NAND_BLOCK_MASK_LP;
    page = addr / NAND_SECTOR_SIZE_LP;

    /* Column Address A0~A7 */
    write8(col & 0xff, S3C2440_NAND + NFADDR);
    for(i=0; i<10; i++);
    /* Column Address A8~A11 */
    write8((col >> 8) & 0x0f, S3C2440_NAND + NFADDR);
    for(i=0; i<10; i++);
    /* Row Address A12~A19 */
    write8(page & 0xff, S3C2440_NAND + NFADDR);
    for(i=0; i<10; i++);
    /* Row Address A20~A27 */
    write8((page >> 8) & 0xff, S3C2440_NAND + NFADDR);
    for(i=0; i<10; i++);
    /* Row Address A28~A29 */
    write8((page >> 16) & 0x03, S3C2440_NAND + NFADDR);
    for(i=0; i<10; i++);
}

static uint8_t __attribute__((section("._boot"))) _boot_nand_read_data(void)
{
    return read8(S3C2440_NAND + NFDATA);
}

static void _boot_nand_reset(void)
{
    _boot_nand_select_chip();
    _boot_nand_write_cmd(0xff);
    _boot_nand_wait_idle();
    _boot_nand_deselect_chip();
}

void __attribute__((section("._boot"))) _boot_nand_init(void)
{
    write32((TACLS<<12)|(TWRPH0<<8)|(TWRPH1<<4), S3C2440_NAND + NFCONF);
    write32((1<<4)|(1<<1)|(1<<0), S3C2440_NAND + NFCONT);
    
    _boot_nand_reset();
}


void __attribute__((section("._boot"))) _boot_nand_read(uint8_t *buf, uint32_t start_addr, int size)
{
    int i, j;

    if ((start_addr & NAND_BLOCK_MASK_LP) || (size & NAND_BLOCK_MASK_LP))
        return;

    _boot_nand_select_chip();

    for(i=start_addr; i < (start_addr + size);) {
        _boot_nand_write_cmd(0);
        _boot_nand_write_addr_lp(i);
        _boot_nand_write_cmd(0x30);
        _boot_nand_wait_idle();

        for(j=0; j < NAND_SECTOR_SIZE_LP; j++, i++) {
            *buf = _boot_nand_read_data();
            buf++;
        }
    }

    _boot_nand_deselect_chip();

    return ;
}

