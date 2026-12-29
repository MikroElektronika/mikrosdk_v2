/* Supplement to the mikroSDK Renesas linker scripts. EDMAC cannot access
 * secure SRAM. Reserve the last 32 KiB for its descriptors and frame buffers.
 * Program the matching SRAM S/NS boundary with the device partition tool.
 * This fragment does not change the device's nonvolatile IDAU configuration.
 */
SECTIONS
{
    .net_renesas_dma (ORIGIN(RAM) + LENGTH(RAM) - 0x8000) (NOLOAD) :
    {
        __net_renesas_dma_start = .;
        KEEP(*(.net_renesas_dma))
        __net_renesas_dma_end = .;
    } > RAM
    ASSERT(__ddsc_RAM_END <= __net_renesas_dma_start,
           "Application RAM overlaps the non-secure Ethernet DMA region")
    ASSERT(SIZEOF(.net_renesas_dma) <= 0x8000,
           "Ethernet DMA buffers exceed the reserved 32 KiB region")
}
INSERT AFTER .ram.flat_nsc;
