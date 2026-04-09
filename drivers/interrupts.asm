[bits 32]

global isr_default_handler
isr_default_handler:
    iret

global irq0_handler
extern timer_callback
irq0_handler:
    pushad
    call timer_callback
    popad
    iret

global irq1_handler
extern keyboard_callback
irq1_handler:
    pushad
    call keyboard_callback
    popad
    iret
