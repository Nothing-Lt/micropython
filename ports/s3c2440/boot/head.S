
.extern     main
.section    ._boot
.global     _start, jump_to
_start:
    b   reset

handle_undef:
    b   handle_undef 
 
handle_swi:
    b   handle_swi

handle_prefetch_abort:
    b   handle_prefetch_abort

handle_data_abort:
    b   handle_data_abort

handle_not_used:
    b   handle_not_used
    b   handle_irq

handle_fiq:
    b   .

reset:
    ldr sp, =4096
    bl  _boot_disable_watch_dog
    bl  _boot_clock_init
    bl  _boot_mem_setup
    bl  _boot_nand_init

    bl  _boot_copy_code_2_sdram
    
    bl  _boot_clean_bss

    msr cpsr_c, #0xd2
    ldr sp, =0x33ff0000

    msr cpsr_c, #0xdf
    ldr sp, =0x34000000

    ldr lr, =ret_initirq
    ldr pc, =_boot_initirq

ret_initirq:
    msr cpsr_c, #0x5f
    ldr pc, =main

halt_loop:
    b   halt_loop

handle_irq:
    sub lr, lr, #4
    stmdb   sp!,    { r0-r12,lr }
    
    ldr lr, =int_return
    ldr pc, =irq_handle

int_return:
    ldmia   sp!,    { r0-r12,pc }^
