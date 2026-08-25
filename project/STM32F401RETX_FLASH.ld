/* Linker script pentru STM32F401RET6 (512KB Flash, 96KB RAM) */

ENTRY(Reset_Handler)

/* Vârful stivei (sfârșitul RAM-ului) */
_estack = ORIGIN(RAM) + LENGTH(RAM);

/* Dimensiuni minime rezervate pentru Heap și Stack */
_Min_Heap_Size = 0x200;      /* 512 B */
_Min_Stack_Size = 0x400;     /* 1 KB */

/* Maparea regiunilor de memorie fizică */
MEMORY
{
  RAM   (xrw)  : ORIGIN = 0x20000000, LENGTH = 96K
  FLASH (rx)   : ORIGIN = 0x08000000, LENGTH = 512K
}

SECTIONS
{
  /* 1. Tabela de vectori de întreruperi (Plasată obligatoriu la adresa 0x08000000) */
  .isr_vector :
  {
    . = ALIGN(4);
    KEEP(*(.isr_vector))
    . = ALIGN(4);
  } >FLASH

  /* 2. Codul executabil al aplicației */
  .text :
  {
    . = ALIGN(4);
    *(.text)           
    *(.text*)          
    *(.glue_7)         
    *(.glue_7t)        
    *(.eh_frame)

    KEEP (*(.init))
    KEEP (*(.fini))

    . = ALIGN(4);
    _etext = .;        /* Adresa de sfârșit a codului în Flash */
  } >FLASH

  /* 3. Date constante (Read-Only) */
  .rodata :
  {
    . = ALIGN(4);
    *(.rodata)         
    *(.rodata*)        
    . = ALIGN(4);
  } >FLASH

  /* Simbol folosit de startup_stm32f401retx.s pentru a copia .data din FLASH în RAM */
  _sidata = LOADADDR(.data);

  /* 4. Date inițializate (Stocate în FLASH, copiate și rulate din RAM) */
  .data :
  {
    . = ALIGN(4);
    _sdata = .;        /* Începutul secțiunii .data în RAM */
    *(.data)           
    *(.data*)          

    . = ALIGN(4);
    _edata = .;        /* Sfârșitul secțiunii .data în RAM */
  } >RAM AT> FLASH

  /* 5. Date neinițializate (BSS - inițializate automat cu 0 în RAM la startup) */
  .bss :
  {
    . = ALIGN(4);
    _sbss = .;         /* Începutul secțiunii .bss */
    __bss_start__ = _sbss;
    *(.bss)
    *(.bss*)
    *(COMMON)

    . = ALIGN(4);
    _ebss = .;         /* Sfârșitul secțiunii .bss */
    __bss_end__ = _ebss;
  } >RAM

  /* 6. Verificare spațiu rămas disponibil pentru Heap și Stivă */
  ._user_heap_stack :
  {
    . = ALIGN(8);
    PROVIDE ( end = . );
    PROVIDE ( _end = . );
    . = . + _Min_Heap_Size;
    . = . + _Min_Stack_Size;
    . = ALIGN(8);
  } >RAM

  /* Eliminare secțiuni nefolosite ale bibliotecilor standard C */
  /DISCARD/ :
  {
    libc.a ( * )
    libm.a ( * )
    libgcc.a ( * )
  }

  .ARM.attributes 0 : { *(.ARM.attributes) }
}